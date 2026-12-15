#include <QApplication>
#include <QButtonGroup>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QThread>

extern "C" Q_DECL_EXPORT void *eod_create_track_mode_bar(
    void *parent, const char *const *mode_names, int mode_count, int active_mode) {
    auto *app = QApplication::instance();
    if (!parent || !app || QThread::currentThread() != app->thread() ||
        !mode_names || active_mode < 0 || active_mode >= mode_count)
        return nullptr;

    auto *bar = new QFrame(static_cast<QWidget *>(parent));
    auto *layout = new QHBoxLayout(bar);
    layout->setContentsMargins(8, 4, 8, 4);
    layout->setSpacing(4);

    auto *group = new QButtonGroup(bar);
    group->setObjectName(QStringLiteral("trackModeGroup"));
    group->setExclusive(true);
    for (int index = 0; index < mode_count; ++index) {
        auto *button = new QPushButton(QString::fromUtf8(mode_names[index]), bar);
        button->setCheckable(true);
        group->addButton(button, index);
        button->setChecked(index == active_mode);
        layout->addWidget(button);
    }

    layout->addStretch(1);
    auto *drive = new QPushButton(QStringLiteral("Drive"), bar);
    drive->setObjectName(QStringLiteral("trackDriveButton"));
    drive->hide();
    layout->addWidget(drive);

    auto *check_route = new QPushButton(QStringLiteral("Check Route"), bar);
    check_route->setObjectName(QStringLiteral("trackCheckRouteButton"));
    check_route->hide();
    layout->addWidget(check_route);

    auto *dirty_badge = new QLabel(bar);
    dirty_badge->setObjectName(QStringLiteral("TrackDirtyBadge"));
    layout->addWidget(dirty_badge);
    return bar;
}
