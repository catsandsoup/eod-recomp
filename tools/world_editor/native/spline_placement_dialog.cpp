#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QPushButton>
#include <QSpinBox>
#include <QThread>

namespace {

struct PlacementOption {
    const char *label;
    double spacing;
    double offset;
    int count;
    int counted;
};

class SplinePlacementDialog final : public QDialog {
public:
    SplinePlacementDialog(QWidget *parent, const PlacementOption *options, int optionCount,
                          int activeIndex, bool canPlace)
        : QDialog(parent), canPlace_(canPlace) {
        setObjectName(QStringLiteral("nativeSplinePlacementDialog"));
        setWindowTitle(tr("Spline Placement"));
        auto *form = new QFormLayout(this);

        placement_ = new QComboBox(this);
        placement_->setObjectName(QStringLiteral("splinePlacement"));
        placement_->addItem(tr("New Placement"));
        for (int i = 0; i < optionCount; ++i) {
            const auto &option = options[i];
            placement_->addItem(QString::fromUtf8(option.label),
                                QVariantList{option.spacing, option.offset, option.count, option.counted});
        }
        placement_->setCurrentIndex(activeIndex);
        form->addRow(tr("Placement"), placement_);

        distribution_ = new QComboBox(this);
        distribution_->setObjectName(QStringLiteral("splineDistribution"));
        distribution_->addItems({tr("Fixed distance"), tr("Specified amount")});
        form->addRow(tr("Distribution"), distribution_);

        spacing_ = new QDoubleSpinBox(this);
        spacing_->setObjectName(QStringLiteral("splineSpacing"));
        spacing_->setRange(0.25, 1000);
        spacing_->setSuffix(tr(" m"));
        form->addRow(tr("Spacing"), spacing_);

        count_ = new QSpinBox(this);
        count_->setObjectName(QStringLiteral("splineCount"));
        count_->setRange(1, 512);
        form->addRow(tr("Object count"), count_);

        offset_ = new QDoubleSpinBox(this);
        offset_->setObjectName(QStringLiteral("splineOffset"));
        offset_->setRange(-100, 100);
        offset_->setSuffix(tr(" m"));
        offset_->setToolTip(tr("Positive values offset to the right."));
        form->addRow(tr("Side offset"), offset_);

        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        apply_ = buttons->button(QDialogButtonBox::Ok);
        remove_ = buttons->addButton(tr("Remove"), QDialogButtonBox::DestructiveRole);
        remove_->setObjectName(QStringLiteral("splineRemove"));
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        connect(remove_, &QPushButton::clicked, this, [this] { done(Remove); });
        form->addRow(buttons);

        connect(placement_, &QComboBox::currentIndexChanged, this, [this] { refreshPlacement(); });
        connect(distribution_, &QComboBox::currentIndexChanged, this, [this](int index) {
            spacing_->setEnabled(index == 0);
            count_->setEnabled(index == 1);
        });
        refreshPlacement();
    }

private:
    enum { Remove = 2 };

    void refreshPlacement() {
        const auto option = placement_->currentData().toList();
        const bool existing = !option.isEmpty();
        const bool counted = existing && option[3].toBool();
        distribution_->setCurrentIndex(counted ? 1 : 0);
        spacing_->setValue(existing ? option[0].toDouble() : 10.0);
        offset_->setValue(existing ? option[1].toDouble() : 0.0);
        count_->setValue(counted ? option[2].toInt() : 20);
        apply_->setText(existing ? tr("Update") : tr("Place"));
        apply_->setEnabled(existing || canPlace_);
        remove_->setVisible(existing);
        spacing_->setEnabled(!counted);
        count_->setEnabled(counted);
    }

    bool canPlace_;
    QComboBox *placement_;
    QComboBox *distribution_;
    QDoubleSpinBox *spacing_;
    QSpinBox *count_;
    QDoubleSpinBox *offset_;
    QPushButton *apply_;
    QPushButton *remove_;
};

} // namespace

extern "C" Q_DECL_EXPORT void *eod_create_spline_placement_dialog(
    void *parent, const PlacementOption *options, int optionCount, int activeIndex, int canPlace) {
    auto *app = QApplication::instance();
    if (!parent || !app || QThread::currentThread() != app->thread() ||
        optionCount < 0 || (optionCount && !options) || activeIndex < 0 || activeIndex > optionCount)
        return nullptr;
    return new SplinePlacementDialog(static_cast<QWidget *>(parent), options, optionCount,
                                     activeIndex, canPlace != 0);
}
