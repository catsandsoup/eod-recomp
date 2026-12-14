#include <QWidget>

#ifdef Q_OS_UNIX
#include <QFile>
#include <QHideEvent>
#include <QImage>
#include <QPainter>
#include <QShowEvent>
#include <QTimer>
#include <QVariant>
#include <QtEndian>

#include <cstring>
#include <sys/file.h>

namespace {

constexpr qint64 kHeaderBytes = 32;
constexpr quint32 kMaxWidth = 1280;
constexpr quint32 kMaxHeight = 720;
constexpr qint64 kStreamBytes = kHeaderBytes + 4 * qint64(kMaxWidth) * kMaxHeight;

class PlaytestSurface final : public QWidget {
public:
    PlaytestSurface(QWidget *parent, const QString &streamPath)
        : QWidget(parent), file_(streamPath) {
        setObjectName(QStringLiteral("playtestSurface"));
        setFocusPolicy(Qt::StrongFocus);
        setMouseTracking(true);
        setAttribute(Qt::WA_OpaquePaintEvent);
        setProperty("frameSequence", quint64{0});
        timer_.setInterval(16);
        timer_.setTimerType(Qt::PreciseTimer);
        connect(&timer_, &QTimer::timeout, this, [this] { poll(); });
    }

protected:
    void showEvent(QShowEvent *event) override {
        QWidget::showEvent(event);
        poll();
        timer_.start();
    }

    void hideEvent(QHideEvent *event) override {
        timer_.stop();
        QWidget::hideEvent(event);
    }

    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.fillRect(rect(), palette().window());
        if (frame_.isNull())
            return;
        const QSize targetSize = frame_.size().scaled(size(), Qt::KeepAspectRatio);
        const QRect target(QPoint((width() - targetSize.width()) / 2,
                                  (height() - targetSize.height()) / 2),
                           targetSize);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        painter.drawImage(target, frame_);
    }

private:
    void poll() {
        if (!file_.isOpen() && !file_.open(QIODevice::ReadOnly | QIODevice::Unbuffered))
            return;
        if (::flock(file_.handle(), LOCK_SH | LOCK_NB) != 0)
            return;
        const quint64 sequence = readLockedFrame();
        ::flock(file_.handle(), LOCK_UN);
        if (sequence == 0)
            return;
        frame_.swap(staging_);
        sequence_ = sequence;
        setProperty("frameSequence", sequence_);
        update();
    }

    quint64 readLockedFrame() {
        if (file_.size() != kStreamBytes || !file_.seek(0))
            return 0;
        char header[kHeaderBytes];
        if (file_.read(header, sizeof(header)) != sizeof(header) ||
            std::memcmp(header, "EODF", 4) != 0 ||
            qFromLittleEndian<quint32>(header + 4) != 1 ||
            qFromLittleEndian<quint32>(header + 8) != kHeaderBytes)
            return 0;

        const auto width = qFromLittleEndian<quint32>(header + 12);
        const auto height = qFromLittleEndian<quint32>(header + 16);
        const auto stride = qFromLittleEndian<quint32>(header + 20);
        const auto sequence = qFromLittleEndian<quint64>(header + 24);
        if (sequence <= sequence_ || width == 0 || width > kMaxWidth ||
            height == 0 || height > kMaxHeight || stride != width * 4)
            return 0;

        const QSize frameSize{int(width), int(height)};
        if (staging_.size() != frameSize)
            staging_ = QImage(frameSize, QImage::Format_RGBX8888);
        const qint64 payloadBytes = qint64(stride) * height;
        if (staging_.isNull() || file_.read(reinterpret_cast<char *>(staging_.bits()),
                                            payloadBytes) != payloadBytes)
            return 0;
        return sequence;
    }

    QFile file_;
    QTimer timer_;
    QImage frame_;
    QImage staging_;
    quint64 sequence_ = 0;
};

} // namespace
#endif

extern "C" Q_DECL_EXPORT void *eod_create_playtest_surface(void *parent, const char *framePath) {
#ifdef Q_OS_UNIX
    if (!framePath || !*framePath)
        return nullptr;
    return new PlaytestSurface(static_cast<QWidget *>(parent), QString::fromUtf8(framePath));
#else
    Q_UNUSED(parent)
    Q_UNUSED(framePath)
    return nullptr;
#endif
}
