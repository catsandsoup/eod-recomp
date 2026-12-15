#include <QApplication>
#include <QColor>
#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QThread>
#include <QVBoxLayout>
#include <QWidget>

#include <array>

namespace {

class NavigationPanel final : public QWidget {
public:
    explicit NavigationPanel(QWidget *parent) : QWidget(parent) {
        setAccessibleName(tr("Navigation Checks"));
        auto *layout = new QVBoxLayout(this);

        auto *route = addCard(layout, tr("Navigation Checks"));
        line_ = addText(route);
        result_ = addText(route);
        focus = new QPushButton(tr("Frame Issue Waypoint"), route->parentWidget());
        focus->hide();
        route->addWidget(focus);

        auto *markers = addCard(layout, tr("Authored Race Markers"));
        auto *grid = new QGridLayout;
        grid->setHorizontalSpacing(10);
        grid->setVerticalSpacing(4);
        const std::array labels{tr("Starting positions"), tr("Checkpoints"), tr("Finish markers")};
        for (int i = 0; i < static_cast<int>(labels.size()); ++i) {
            auto *name = new QLabel(labels[i], markers->parentWidget());
            counts_[i] = new QLabel(QStringLiteral("—"), markers->parentWidget());
            counts_[i]->setTextInteractionFlags(Qt::TextSelectableByMouse);
            grid->addWidget(name, i, 0, Qt::AlignTop);
            grid->addWidget(counts_[i], i, 1, Qt::AlignTop);
        }
        markers->addLayout(grid);
        addText(markers)->setText(tr("Add Start Grid or Practice start markers to define custom starting "
                                    "positions. Checkpoint and Finish markers are stored with the map."));
        layout->addStretch(1);
    }

    void updateChecks(const char *line, const char *result, const char *color,
                      const std::array<int, 3> &counts, bool canFocus) {
        line_->setText(QString::fromUtf8(line));
        result_->setText(QString::fromUtf8(result));
        const QColor statusColor(QString::fromUtf8(color));
        result_->setStyleSheet(statusColor.isValid() ? QStringLiteral("color: %1;").arg(statusColor.name())
                                                    : QString());
        for (std::size_t i = 0; i < counts.size(); ++i)
            counts_[i]->setText(counts[i] < 0 ? QStringLiteral("—") : QString::number(counts[i]));
        focus->setVisible(canFocus);
    }

    QPushButton *focus;

private:
    static QVBoxLayout *addCard(QVBoxLayout *outer, const QString &title) {
        auto *card = new QFrame(outer->parentWidget());
        card->setProperty("card", true);
        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(10, 9, 10, 9);
        layout->setSpacing(6);
        auto *label = new QLabel(title, card);
        label->setProperty("sectionTitle", true);
        layout->addWidget(label);
        outer->addWidget(card);
        return layout;
    }

    static QLabel *addText(QVBoxLayout *layout) {
        auto *label = new QLabel(layout->parentWidget());
        label->setTextFormat(Qt::PlainText);
        label->setWordWrap(true);
        layout->addWidget(label);
        return label;
    }

    QLabel *line_;
    QLabel *result_;
    std::array<QLabel *, 3> counts_{};
};

}  // namespace

// These entry points run on the Qt GUI thread. The supplied parent owns the panel.
extern "C" Q_DECL_EXPORT QWidget *eod_create_navigation_panel(QWidget *parent) noexcept {
    const auto *app = qobject_cast<QApplication *>(QApplication::instance());
    if (!app || !parent || QThread::currentThread() != app->thread() || parent->thread() != app->thread())
        return nullptr;
    try {
        return new NavigationPanel(parent);
    } catch (...) {
        return nullptr;
    }
}

extern "C" Q_DECL_EXPORT QPushButton *eod_navigation_focus_button(QWidget *panel) noexcept {
    auto *navigation = dynamic_cast<NavigationPanel *>(panel);
    return navigation ? navigation->focus : nullptr;
}

extern "C" Q_DECL_EXPORT void eod_update_navigation_panel(QWidget *panel, const char *line, const char *result,
                                                        const char *color, int starts, int checkpoints,
                                                        int finishes, int can_focus) noexcept {
    auto *navigation = dynamic_cast<NavigationPanel *>(panel);
    if (!navigation || QThread::currentThread() != navigation->thread())
        return;
    navigation->updateChecks(line, result, color, {starts, checkpoints, finishes}, can_focus != 0);
}
