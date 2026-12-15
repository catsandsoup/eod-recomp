#include <QAction>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QSignalBlocker>
#include <QSizePolicy>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <array>

namespace {

class ObjectTransformEditor final : public QWidget {
public:
    explicit ObjectTransformEditor(QWidget *parent) : QWidget(parent), commit_(this) {
        setObjectName(QStringLiteral("nativeObjectTransformEditor"));
        auto *layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(6);

        addRow(layout, tr("Position (m)"), {tr("X"), tr("Y"), tr("Z")}, 0, 4, 0.5, -100000.0, 100000.0);
        addRow(layout, tr("Rotation (H / P / R deg)"), {tr("H"), tr("P"), tr("R")}, 3, 2, 5.0, -360.0, 360.0);
        addRow(layout, tr("Scale"), {tr("X"), tr("Y"), tr("Z")}, 6, 4, 0.1, 0.05, 200.0);

        commit_.setObjectName(QStringLiteral("transformCommit"));
        debounce_.setSingleShot(true);
        debounce_.setInterval(150);
        connect(&debounce_, &QTimer::timeout, this, &ObjectTransformEditor::flush);
        for (auto *spin : axes_) {
            connect(spin, &QDoubleSpinBox::valueChanged, this, [this] { debounce_.start(); });
            connect(spin, &QDoubleSpinBox::editingFinished, this, &ObjectTransformEditor::flush);
        }
        committed_ = values();
    }

    void setValues(const double *values) {
        debounce_.stop();
        for (std::size_t axis = 0; axis < axes_.size(); ++axis) {
            const QSignalBlocker block(axes_[axis]);
            axes_[axis]->setValue(values[axis]);
        }
        committed_ = this->values();
    }

    void flush() {
        debounce_.stop();
        // Interpret all rows before handing back control. The edit can
        // synchronously refresh this inspector through the undo stack.
        for (auto *spin : axes_) {
            const QSignalBlocker block(spin);
            spin->interpretText();
        }
        const auto current = values();
        if (current != committed_) {
            committed_ = current;
            commit_.trigger();
        }
    }

private:
    void addRow(QVBoxLayout *layout, const QString &title, const std::array<QString, 3> &labels,
                int offset, int decimals, double step, double minimum, double maximum) {
        auto *caption = new QLabel(title, this);
        caption->setStyleSheet(QStringLiteral("color: #9aa1b2; font-size: 8.5pt; background: transparent;"));
        layout->addWidget(caption);

        auto *row = new QHBoxLayout;
        row->setContentsMargins(0, 0, 0, 0);
        row->setSpacing(4);
        for (int axis = 0; axis < static_cast<int>(labels.size()); ++axis)
            row->addWidget(makeAxis(title, labels[axis], axis, offset + axis, decimals, step, minimum, maximum), 1);
        layout->addLayout(row);
    }

    QWidget *makeAxis(const QString &title, const QString &label, int axis, int index, int decimals,
                      double step, double minimum, double maximum) {
        auto *field = new QWidget(this);
        field->setMinimumWidth(0);
        auto *layout = new QHBoxLayout(field);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);

        static constexpr std::array colors{"#d94a4a", "#43b564", "#3b82f6"};
        auto *badge = new QLabel(label, field);
        badge->setFixedSize(16, 26);
        badge->setAlignment(Qt::AlignCenter);
        badge->setStyleSheet(QStringLiteral(
            "background-color: %1; color: #ffffff; font-weight: 700; font-size: 8pt; "
            "border-top-left-radius: 4px; border-bottom-left-radius: 4px; border: 1px solid %1;")
                                 .arg(QString::fromLatin1(colors[axis])));

        auto *spin = new QDoubleSpinBox(field);
        spin->setObjectName(QStringLiteral("transformAxis%1").arg(index));
        spin->setAccessibleName(tr("%1 %2").arg(title, label));
        spin->setDecimals(decimals);
        spin->setSingleStep(step);
        spin->setRange(minimum, maximum);
        spin->setMinimumWidth(0);
        spin->setFixedHeight(26);
        spin->setButtonSymbols(QDoubleSpinBox::NoButtons);
        spin->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
        spin->setStyleSheet(QStringLiteral(
            "QDoubleSpinBox { background-color: #15161a; color: #e6e9f0; border: 1px solid #32353e; "
            "border-top-left-radius: 0px; border-bottom-left-radius: 0px; "
            "border-top-right-radius: 4px; border-bottom-right-radius: 4px; "
            "padding: 1px 4px; font-size: 8.5pt; }"
            "QDoubleSpinBox:focus { border-color: #2d7ff9; }"));
        layout->addWidget(badge);
        layout->addWidget(spin, 1);
        axes_[index] = spin;
        return field;
    }

    std::array<double, 9> values() const {
        std::array<double, 9> result{};
        for (std::size_t axis = 0; axis < axes_.size(); ++axis)
            result[axis] = axes_[axis]->value();
        return result;
    }

    std::array<QDoubleSpinBox *, 9> axes_{};
    std::array<double, 9> committed_{};
    QAction commit_;
    QTimer debounce_;
};

} // namespace

extern "C" Q_DECL_EXPORT QWidget *eod_create_object_transform_editor(QWidget *parent) {
    return new ObjectTransformEditor(parent);
}

extern "C" Q_DECL_EXPORT void eod_set_object_transform(QWidget *editor, const double *values) {
    static_cast<ObjectTransformEditor *>(editor)->setValues(values);
}

extern "C" Q_DECL_EXPORT void eod_flush_object_transform(QWidget *editor) {
    static_cast<ObjectTransformEditor *>(editor)->flush();
}
