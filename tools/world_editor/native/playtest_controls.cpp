#include <QApplication>
#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLayout>
#include <QList>
#include <QPushButton>
#include <QThread>
#include <QVBoxLayout>

namespace {

class PlaybackControlLayout final : public QLayout {
public:
    PlaybackControlLayout() {
        setContentsMargins(0, 0, 0, 0);
        setSpacing(6);
    }

    ~PlaybackControlLayout() override {
        while (auto *item = takeAt(0))
            delete item;
    }

    void addItem(QLayoutItem *item) override { items_.append(item); }
    int count() const override { return int(items_.size()); }
    QLayoutItem *itemAt(int index) const override { return items_.value(index); }
    QLayoutItem *takeAt(int index) override {
        return index >= 0 && index < count() ? items_.takeAt(index) : nullptr;
    }

    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int width) const override {
        return arrange(QRect(0, 0, qMax(1, width), 0), false);
    }

    QSize minimumSize() const override {
        QSize size(0, 0);
        for (auto *item : items_) {
            if (!item->isEmpty())
                size = size.expandedTo(item->minimumSize());
        }
        return size;
    }

    QSize sizeHint() const override { return minimumSize(); }

    void setGeometry(const QRect &rect) override {
        QLayout::setGeometry(rect);
        arrange(rect, true);
    }

private:
    int arrange(const QRect &rect, bool apply) const {
        int x = 0;
        int y = 0;
        int rowHeight = 0;
        for (auto *item : items_) {
            if (item->isEmpty())
                continue;
            const auto hint = item->sizeHint().expandedTo(item->minimumSize());
            const int width = qMin(hint.width(), rect.width());
            if (x && x + width > rect.width()) {
                x = 0;
                y += rowHeight + spacing();
                rowHeight = 0;
            }
            if (apply)
                item->setGeometry(QRect(rect.x() + x, rect.y() + y, width, hint.height()));
            x += width + spacing();
            rowHeight = qMax(rowHeight, hint.height());
        }
        return y + rowHeight;
    }

    QList<QLayoutItem *> items_;
};

class PlaytestControls final : public QFrame {
public:
    explicit PlaytestControls(QWidget *parent) : QFrame(parent) {
        setObjectName(QStringLiteral("nativePlaytestControls"));
        setStyleSheet(QStringLiteral("QFrame { background: #142219; border-bottom: 1px solid #2b6e44; }"));

        auto *layout = new QVBoxLayout(this);
        layout->setContentsMargins(10, 5, 10, 5);
        layout->setSpacing(6);
        auto *statusRow = new QHBoxLayout;
        layout->addLayout(statusRow);

        auto *state = new QLabel(tr("Ready"), this);
        state->setObjectName(QStringLiteral("lbl_state"));
        state->setStyleSheet(QStringLiteral("color: #2ecc71; font-weight: 700; font-size: 9pt; background: transparent;"));
        statusRow->addWidget(state);

        auto *detail = new QLabel(this);
        detail->setObjectName(QStringLiteral("lbl_detail"));
        detail->setWordWrap(true);
        detail->setStyleSheet(QStringLiteral("color: #9aa1b2; font-size: 8.2pt; background: transparent;"));
        statusRow->addWidget(detail, 1);

        controls_ = new PlaybackControlLayout;
        layout->addLayout(controls_);

        auto *stop = button("btn_stop", tr("Stop"), tr("Stop playtest (Shift+Esc)"));
        stop->setProperty("danger", true);
        button("btn_restart", tr("Restart"));
        button("btn_reset_car", tr("Reset Car"), tr("Reset the player car"));
        button("btn_live_pause", tr("Pause"), tr("Pause or resume the simulation"), true);
        button("btn_live_step", tr("Step"), tr("Advance one tick while paused"));
        combo("cmb_live_speed", tr("Simulation speed"));
        combo("cmb_aspect_ratio", tr("Game view aspect ratio"));
        combo("cmb_camera_view", tr("Race camera view"));
        button("btn_free_cam", tr("Free Camera"), tr("Toggle the free camera"), true);
        button("btn_ai_drive", tr("AI Driver"), tr("Let AI drive the player car along the racing line"), true);
        combo("cmb_arcade", tr("Arcade mode"))->setMinimumWidth(128);
        button("btn_focus_game", tr("Focus Game"), tr("Give keyboard and controller focus to the game"));
        button("btn_popout", tr("Pop Out"));
    }

private:
    QPushButton *button(const char *name, const QString &caption, const QString &hint = {}, bool checkable = false) {
        auto *control = new QPushButton(caption, this);
        control->setObjectName(QString::fromLatin1(name));
        control->setToolTip(hint);
        control->setCheckable(checkable);
        controls_->addWidget(control);
        return control;
    }

    QComboBox *combo(const char *name, const QString &hint) {
        auto *control = new QComboBox(this);
        control->setObjectName(QString::fromLatin1(name));
        control->setToolTip(hint);
        controls_->addWidget(control);
        return control;
    }

    PlaybackControlLayout *controls_;
};

} // namespace

extern "C" Q_DECL_EXPORT void *eod_create_playtest_controls(void *parent) {
    auto *app = QApplication::instance();
    if (!parent || !app || QThread::currentThread() != app->thread())
        return nullptr;
    return new PlaytestControls(static_cast<QWidget *>(parent));
}
