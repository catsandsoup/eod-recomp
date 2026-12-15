#include "asset_preview.h"

#include "cooker/retail_formats.h"

#include <QApplication>
#include <QComboBox>
#include <QFutureWatcher>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QMatrix4x4>
#include <QPainter>
#include <QPalette>
#include <QPushButton>
#include <QThread>
#include <QVBoxLayout>
#include <QVector3D>
#include <QtConcurrentRun>

#include <algorithm>
#include <array>
#include <cmath>
#include <exception>
#include <optional>
#include <utility>
#include <vector>

namespace {

struct Triangle {
    std::array<QVector3D, 3> points;
};

struct MeshPreview {
    QString label;
    std::vector<Triangle> triangles;
};

struct Preview {
    QString description;
    QImage image;
    std::vector<MeshPreview> meshes;
};

struct Selection {
    std::filesystem::path archivePath;
    std::string memberName;
    std::string fourcc;
};

constexpr size_t MaxPreviewTriangles = 720;
constexpr int MaxPreviewImageSide = 1600;
constexpr int MaxTextureSide = 8192;

QImage copyPreviewImage(const std::uint8_t *rgba, int width, int height) {
    const QImage source(rgba, width, height, static_cast<qsizetype>(width) * 4, QImage::Format_RGBA8888);
    if (width > MaxPreviewImageSide || height > MaxPreviewImageSide) {
        return source.scaled(MaxPreviewImageSide, MaxPreviewImageSide, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    return source.copy();
}

MeshPreview sampleMesh(const eod::cooker::DecodedModel &model, QString label) {
    size_t triangleCount = 0;
    for (const auto &part : model.parts) {
        triangleCount += part.indices.size() / 3;
    }
    const size_t stride = std::max(size_t{1}, (triangleCount + MaxPreviewTriangles - 1) / MaxPreviewTriangles);
    MeshPreview preview{std::move(label), {}};
    preview.triangles.reserve(std::min(triangleCount, MaxPreviewTriangles));

    size_t firstTriangle = 0;
    for (const auto &part : model.parts) {
        const size_t partTriangles = part.indices.size() / 3;
        for (size_t i = (stride - firstTriangle % stride) % stride; i < partTriangles; i += stride) {
            Triangle triangle;
            bool valid = true;
            for (size_t corner = 0; corner < triangle.points.size(); ++corner) {
                const size_t index = part.indices[i * 3 + corner];
                if (index >= part.vertices.size()) {
                    valid = false;
                    break;
                }
                const auto &pos = part.vertices[index].pos;
                if (!std::isfinite(pos[0]) || !std::isfinite(pos[1]) || !std::isfinite(pos[2])) {
                    valid = false;
                    break;
                }
                triangle.points[corner] = {pos[0], pos[1], pos[2]};
            }
            if (valid) {
                preview.triangles.push_back(triangle);
            }
        }
        firstTriangle += partTriangles;
    }
    return preview;
}

Preview decodePreview(const Selection &selection) {
    eod::cooker::Archive archive;
    std::string error;
    if (!archive.open(selection.archivePath, error)) {
        return {QObject::tr("Could not open archive: %1").arg(QString::fromStdString(error)), {}, {}};
    }
    const auto *entry = archive.find(selection.memberName);
    if (!entry) {
        return {QObject::tr("Asset member is missing from its archive."), {}, {}};
    }
    const auto *bytes = archive.member_ptr(*entry);
    const auto kind = QString::fromStdString(entry->fourcc.empty() ? selection.fourcc : entry->fourcc).trimmed();
    const auto name = QString::fromStdString(entry->name);

    if (kind == QLatin1String("TEX") || name.endsWith(QLatin1String(".tm0"), Qt::CaseInsensitive)) {
        eod::cooker::DecodedTexture texture;
        if (!eod::cooker::decode_texture(bytes, entry->size, texture, error)) {
            return {QObject::tr("Texture could not be decoded: %1").arg(QString::fromStdString(error)), {}, {}};
        }
        return {QObject::tr("%1 × %2 pixels  ·  %3-bit  ·  %4 mip levels")
                    .arg(texture.width).arg(texture.height).arg(texture.bits_per_pixel).arg(texture.levels),
                copyPreviewImage(texture.rgba.data(), static_cast<int>(texture.width), static_cast<int>(texture.height)), {}};
    }

    if (kind == QLatin1String("MODL")) {
        eod::cooker::DecodedModel model;
        if (!eod::cooker::decode_model_file(bytes, entry->size, model, error)) {
            return {QObject::tr("Model could not be decoded: %1").arg(QString::fromStdString(error)), {}, {}};
        }
        Preview preview{QObject::tr("%1 parts  ·  %2 triangles  ·  %3 markers")
                            .arg(model.parts.size()).arg(model.tri_count).arg(model.markers.size()), {}, {}};
        preview.meshes.push_back(sampleMesh(model, name));
        return preview;
    }

    if (kind == QLatin1String("GRAF")) {
        eod::cooker::DecodedScene graf;
        if (!eod::cooker::parse_scene_graph(bytes, entry->size, graf, error)) {
            return {QObject::tr("Scene graph could not be decoded: %1").arg(QString::fromStdString(error)), {}, {}};
        }
        Preview preview{QObject::tr("Scene graph  ·  %1 models  ·  %2 leaf references  ·  %3 texture references")
                            .arg(graf.unique_models.size()).arg(graf.leaves.size()).arg(graf.mlist_textures.size()), {}, {}};
        preview.meshes.reserve(graf.unique_models.size());
        for (const auto &model : graf.unique_models) {
            auto label = QObject::tr("%1 at 0x%2  ·  %3 triangles")
                .arg(QString::fromStdString(model.subtype_name), QString::number(model.model_offset, 16))
                .arg(model.tri_count);
            preview.meshes.push_back(sampleMesh(model, std::move(label)));
        }
        return preview;
    }

    return {QObject::tr("%1 v%2  ·  %3 bytes  ·  Preview unavailable for this format")
                .arg(kind).arg(entry->version).arg(entry->size), {}, {}};
}

class PreviewCanvas final : public QWidget {
public:
    explicit PreviewCanvas(QWidget *parent) : QWidget(parent) {
        setAccessibleName(tr("Asset preview canvas"));
        setMinimumHeight(148);
        auto previewPalette = palette();
        previewPalette.setColor(QPalette::Base, QColor(17, 24, 24));
        previewPalette.setColor(QPalette::AlternateBase, QColor(53, 64, 65));
        previewPalette.setColor(QPalette::Mid, QColor(74, 87, 87));
        previewPalette.setColor(QPalette::Text, QColor(227, 232, 227));
        previewPalette.setColor(QPalette::Highlight, QColor(157, 215, 189));
        setPalette(previewPalette);
    }

    void display(const QImage &image, const MeshPreview *mesh) {
        image_ = image;
        mesh_ = mesh;
        resetAngle();
    }

    void rotate(float degrees) {
        yaw_ = std::remainder(yaw_ + degrees, 360.f);
        update();
    }

    void resetAngle() {
        yaw_ = 38.f;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.fillRect(rect(), palette().base());
        painter.setPen(palette().mid().color());
        painter.drawRect(rect().adjusted(0, 0, -1, -1));
        const QRectF area = rect().adjusted(10, 10, -10, -10);
        if (area.isEmpty()) {
            return;
        }
        if (!image_.isNull()) {
            paintTexture(painter, area);
        } else if (mesh_ && !mesh_->triangles.empty()) {
            paintMesh(painter, area);
        } else if (mesh_) {
            painter.setPen(palette().text().color());
            painter.drawText(area, Qt::AlignCenter, tr("No renderable triangles"));
        }
    }

private:
    void paintTexture(QPainter &painter, const QRectF &area) const {
        const auto size = QSizeF(image_.size()).scaled(area.size(), Qt::KeepAspectRatio);
        QRectF target(QPointF{}, size);
        target.moveCenter(area.center());
        painter.setClipRect(target);
        constexpr int tile = 10;
        for (int y = 0; y < target.height(); y += tile) {
            for (int x = 0; x < target.width(); x += tile) {
                const auto role = (x / tile + y / tile) % 2 == 0 ? QPalette::AlternateBase : QPalette::Mid;
                painter.fillRect(QRectF(target.left() + x, target.top() + y, tile, tile), palette().brush(role));
            }
        }
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        painter.drawImage(target, image_);
    }

    void paintMesh(QPainter &painter, const QRectF &area) const {
        struct Face {
            std::array<QPointF, 3> points;
            float depth = 0.f;
            float shade = 0.f;
        };
        QMatrix4x4 camera;
        camera.rotate(24.f, 1.f, 0.f, 0.f);
        camera.rotate(yaw_, 0.f, 1.f, 0.f);
        std::vector<Face> faces;
        faces.reserve(mesh_->triangles.size());
        QRectF bounds;
        for (const auto &triangle : mesh_->triangles) {
            Face face;
            std::array<QVector3D, 3> points;
            for (size_t i = 0; i < points.size(); ++i) {
                points[i] = camera.map(triangle.points[i]);
                face.points[i] = {points[i].x(), -points[i].y()};
                const QRectF pointArea(face.points[i], QSizeF(0.01, 0.01));
                bounds = faces.empty() && i == 0 ? pointArea : bounds.united(pointArea);
                face.depth += points[i].z();
            }
            const auto normal = QVector3D::normal(points[1] - points[0], points[2] - points[0]);
            face.shade = std::abs(QVector3D::dotProduct(normal, QVector3D(-0.25f, 0.55f, 0.8f)));
            faces.push_back(face);
        }
        if (bounds.isEmpty()) {
            return;
        }
        std::sort(faces.begin(), faces.end(), [](const Face &left, const Face &right) { return left.depth < right.depth; });
        const auto scale = std::min(area.width() / bounds.width(), area.height() / bounds.height()) * 0.92;
        painter.setRenderHint(QPainter::Antialiasing);
        const QColor accent = palette().highlight().color();
        for (const auto &face : faces) {
            QPolygonF polygon;
            for (const auto &point : face.points) {
                polygon << area.center() + (point - bounds.center()) * scale;
            }
            painter.setPen(QPen(accent.darker(185), 0.7));
            painter.setBrush(accent.lighter(85 + static_cast<int>(face.shade * 55)));
            painter.drawPolygon(polygon);
        }
    }

    QImage image_;
    const MeshPreview *mesh_ = nullptr;
    float yaw_ = 38.f;
};

} // namespace

struct AssetPreview::Impl {
    explicit Impl(AssetPreview *owner)
        : description(new QLabel(owner)), canvas(new PreviewCanvas(owner)), models(new QComboBox(owner)),
          left(new QPushButton(tr("Rotate left"), owner)), right(new QPushButton(tr("Rotate right"), owner)),
          reset(new QPushButton(tr("Reset view"), owner)) {
        owner->setAccessibleName(tr("Asset preview"));
        description->setTextFormat(Qt::PlainText);
        description->setWordWrap(true);
        models->setAccessibleName(tr("Scene model"));
        models->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        models->setMinimumContentsLength(15);

        auto *layout = new QVBoxLayout(owner);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(description);
        layout->addWidget(models);
        layout->addWidget(canvas, 1);
        auto *controls = new QHBoxLayout;
        for (auto *button : {left, right, reset}) {
            controls->addWidget(button);
        }
        controls->addStretch();
        layout->addLayout(controls);

        QObject::connect(left, &QPushButton::clicked, owner, [this] { canvas->rotate(-20.f); });
        QObject::connect(right, &QPushButton::clicked, owner, [this] { canvas->rotate(20.f); });
        QObject::connect(reset, &QPushButton::clicked, owner, [this] { canvas->resetAngle(); });
        QObject::connect(models, &QComboBox::currentIndexChanged, owner, [this](int index) { showModel(index); });
        QObject::connect(&watcher, &QFutureWatcher<Preview>::finished, owner, [this] {
            loading = false;
            if (runningGeneration == generation) {
                setPreview(watcher.future().takeResult());
            }
            startPending();
        });
        setPreview({tr("Choose an asset to preview it."), {}, {}});
    }

    void request(Selection selection) {
        ++generation;
        pending.reset();
        if (selection.memberName.empty()) {
            setPreview({tr("Choose an asset to preview it."), {}, {}});
            return;
        }
        pending = std::move(selection);
        setPreview({tr("Loading asset preview…"), {}, {}});
        startPending();
    }

    void showTexture(const std::uint8_t *rgba, int width, int height, int mipLevels) {
        ++generation;
        pending.reset();
        if (!rgba) {
            setPreview({tr("Choose an asset to preview it."), {}, {}});
            return;
        }
        if (width <= 0 || height <= 0 || width > MaxTextureSide || height > MaxTextureSide) {
            setPreview({tr("Texture dimensions are outside the preview range."), {}, {}});
            return;
        }
        auto image = copyPreviewImage(rgba, width, height);
        if (image.isNull()) {
            setPreview({tr("Could not allocate the texture preview."), {}, {}});
            return;
        }
        const auto description = mipLevels > 0
            ? tr("%1 × %2 pixels  ·  %3 mip levels").arg(width).arg(height).arg(mipLevels)
            : tr("%1 × %2 pixels").arg(width).arg(height);
        setPreview({description, std::move(image), {}});
    }

    void startPending() {
        if (loading || !pending) {
            return;
        }
        loading = true;
        runningGeneration = generation;
        watcher.setFuture(QtConcurrent::run([request = std::move(*pending)] {
            try {
                return decodePreview(request);
            } catch (const std::exception &error) {
                return Preview{QObject::tr("Asset preview failed: %1").arg(QString::fromUtf8(error.what())), {}, {}};
            }
        }));
        pending.reset();
    }

    void setPreview(Preview newPreview) {
        canvas->display({}, nullptr);
        preview = std::move(newPreview);
        description->setText(preview.description);
        models->clear();
        for (const auto &mesh : preview.meshes) {
            models->addItem(mesh.label);
        }
        models->setVisible(preview.meshes.size() > 1);
        showModel(models->currentIndex());
    }

    void showModel(int index) {
        const auto *mesh = index >= 0 && static_cast<size_t>(index) < preview.meshes.size()
            ? &preview.meshes[static_cast<size_t>(index)] : nullptr;
        canvas->display(preview.image, mesh);
        for (auto *button : {left, right, reset}) {
            button->setVisible(mesh && !mesh->triangles.empty());
        }
    }

    QLabel *description;
    PreviewCanvas *canvas;
    QComboBox *models;
    QPushButton *left;
    QPushButton *right;
    QPushButton *reset;
    Preview preview;
    std::optional<Selection> pending;
    uint64_t generation = 0;
    uint64_t runningGeneration = 0;
    bool loading = false;
    QFutureWatcher<Preview> watcher;
};

AssetPreview::AssetPreview(QWidget *parent)
    : QWidget(parent), impl_(std::make_unique<Impl>(this)) {}

AssetPreview::~AssetPreview() = default;

void AssetPreview::setAsset(std::filesystem::path archivePath, std::string memberName, std::string fourcc) {
    impl_->request({std::move(archivePath), std::move(memberName), std::move(fourcc)});
}

void AssetPreview::setTexture(const std::uint8_t *rgba, int width, int height, int mipLevels) {
    impl_->showTexture(rgba, width, height, mipLevels);
}

extern "C" QWidget *eod_create_asset_preview(QWidget *parent) noexcept {
    const auto *app = qobject_cast<QApplication *>(QApplication::instance());
    if (!app || QThread::currentThread() != app->thread() || (parent && parent->thread() != app->thread())) {
        return nullptr;
    }
    try {
        return new AssetPreview(parent);
    } catch (...) {
        return nullptr;
    }
}

extern "C" void eod_preview_texture(QWidget *preview, const std::uint8_t *rgba,
                                    int width, int height, int mipLevels) noexcept {
    auto *assetPreview = dynamic_cast<AssetPreview *>(preview);
    if (!assetPreview || QThread::currentThread() != assetPreview->thread()) {
        return;
    }
    try {
        assetPreview->setTexture(rgba, width, height, mipLevels);
    } catch (...) {
        // Native exceptions must not cross the C ABI.
    }
}

extern "C" void eod_preview_asset(QWidget *preview, const char *archivePath,
                                  const char *memberName, const char *fourcc) noexcept {
    auto *assetPreview = dynamic_cast<AssetPreview *>(preview);
    if (!assetPreview || QThread::currentThread() != assetPreview->thread()) {
        return;
    }
    try {
        assetPreview->setAsset(archivePath ? std::filesystem::u8path(archivePath) : std::filesystem::path{},
                               memberName ? memberName : "", fourcc ? fourcc : "");
    } catch (...) {
        // Native exceptions must not cross the C ABI.
    }
}
