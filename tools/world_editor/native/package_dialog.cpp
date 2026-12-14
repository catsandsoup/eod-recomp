#include <QApplication>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFileInfo>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QStringList>
#include <QThread>
#include <QVBoxLayout>

namespace {

class PackageDialog final : public QDialog {
public:
    PackageDialog(QWidget *parent, const QString &name, const QString &gameDir)
        : QDialog(parent), gameDir_(gameDir) {
        setWindowTitle(tr("Package Mod as .eodmod"));
        setMinimumWidth(420);

        auto *layout = new QVBoxLayout(this);
        form_ = new QFormLayout;
        layout->addLayout(form_);

        QString id = name.toLower();
        id.replace(QRegularExpression(QStringLiteral("[^a-z0-9]+")), QStringLiteral("-"));
        if (id.startsWith(QLatin1Char('-')))
            id.remove(0, 1);
        if (id.endsWith(QLatin1Char('-')))
            id.chop(1);
        id_ = addField(tr("Mod ID"), "packageId", id.isEmpty() ? QStringLiteral("world-mod") : id.left(64));
        name_ = addField(tr("Display name"), "packageName", name);
        version_ = addField(tr("Version"), "packageVersion", QStringLiteral("1.0.0"));

        filename_ = new QLabel(this);
        filename_->setObjectName(QStringLiteral("packageFilename"));
        filename_->setTextFormat(Qt::PlainText);
        filename_->setTextInteractionFlags(Qt::TextSelectableByMouse);
        filename_->setWordWrap(true);
        form_->addRow(tr("Suggested filename"), filename_);

        errors_ = new QLabel(this);
        errors_->setObjectName(QStringLiteral("packageErrors"));
        errors_->setTextFormat(Qt::PlainText);
        errors_->setWordWrap(true);
        layout->addWidget(errors_);

        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Cancel, this);
        build_ = buttons->addButton(tr("Build .eodmod Package"), QDialogButtonBox::AcceptRole);
        build_->setObjectName(QStringLiteral("packageBuild"));
        build_->setDefault(true);
        connect(buttons, &QDialogButtonBox::accepted, this, &PackageDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        layout->addWidget(buttons);

        for (auto *field : {id_, name_, version_})
            connect(field, &QLineEdit::textChanged, this, [this] { refresh(); });
        refresh();
    }

    void accept() override {
        if (refresh())
            QDialog::accept();
    }

private:
    QLineEdit *addField(const QString &label, const char *name, const QString &value) {
        auto *field = new QLineEdit(value, this);
        field->setObjectName(QString::fromLatin1(name));
        form_->addRow(label, field);
        return field;
    }

    bool refresh() {
        static const QRegularExpression idPattern(QStringLiteral(R"(\A[a-z0-9][a-z0-9._-]{0,63}\z)"));
        static const QRegularExpression versionPattern(
            QStringLiteral(R"(\A(0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)(?:-([0-9A-Za-z-]+(?:\.[0-9A-Za-z-]+)*))?(?:\+[0-9A-Za-z.-]+)?\z)"),
            QRegularExpression::UseUnicodePropertiesOption);

        const auto id = id_->text().trimmed();
        const auto version = version_->text().trimmed();
        const bool validId = idPattern.match(id).hasMatch();
        const bool validVersion = versionPattern.match(version).hasMatch();
        QStringList errors;
        if (!validId)
            errors.append(tr("Use 1 to 64 lowercase letters, numbers, dots, underscores, or hyphens for the ID. Start with a letter or number."));
        if (name_->text().trimmed().isEmpty())
            errors.append(tr("Enter a display name."));
        if (!validVersion)
            errors.append(tr("Enter a semantic version, such as 1.0.0."));
        if (!gameDir_.isNull()) {
            const QDir root(gameDir_);
            if (!QFileInfo(root.filePath(QStringLiteral("DATA"))).isDir() ||
                !QFileInfo(root.filePath(QStringLiteral("SLUS_209.10"))).isFile())
                errors.append(tr("Game data is missing. Select the extracted game folder in the editor and try again."));
        }

        filename_->setText(validId && validVersion ? QStringLiteral("%1-%2.eodmod").arg(id, version)
                                                  : QString());
        form_->setRowVisible(filename_, validId && validVersion);
        errors_->setText(errors.join(QLatin1Char('\n')));
        errors_->setVisible(!errors.isEmpty());
        build_->setEnabled(errors.isEmpty());
        return errors.isEmpty();
    }

    QString gameDir_;
    QFormLayout *form_;
    QLineEdit *id_;
    QLineEdit *name_;
    QLineEdit *version_;
    QLabel *filename_;
    QLabel *errors_;
    QPushButton *build_;
};

} // namespace

extern "C" Q_DECL_EXPORT void *eod_create_package_dialog(void *parent, const char *name, const char *gameDir) {
    auto *app = QApplication::instance();
    if (!parent || !app || QThread::currentThread() != app->thread())
        return nullptr;
    return new PackageDialog(static_cast<QWidget *>(parent), QString::fromUtf8(name),
                             gameDir ? QString::fromUtf8(gameDir) : QString());
}
