#include "qvwelcomedialog.h"
#include "ui_qvwelcomedialog.h"

#include "qvapplication.h"
#include "cuqtheme.h"

#include <QSettings>

QVWelcomeDialog::QVWelcomeDialog(QWidget *parent) : QDialog(parent), ui(new Ui::QVWelcomeDialog)
{
    ui->setupUi(this);
    setStyleSheet(QStringLiteral(
            "QDialog#QVWelcomeDialog { background: #060606; }"
            "QLabel { background: transparent; color: #f4f2ea; }"
            "QLabel#subtitleLabel { color: #ffb066; }"
            "QLabel#infoLabel { color: #b5afa5; }"
            "QCheckBox { color: #9a9489; spacing: 8px; }"));
    setFixedSize(600, 460);
    ui->logoLabel->setText(QStringLiteral("cuq."));
    ui->logoLabel->setFont(CuqTheme::pixelFont(46));
    ui->subtitleLabel->setFont(CuqTheme::pixelFont(14));
    ui->infoLabel->setFont(CuqTheme::cleanFont(12));
    ui->infoLabel->setText(tr(
            "<p>the image is the interface.</p>"
            "<ul>"
            "<li>Drop an image anywhere, or press Ctrl+O to open one.</li>"
            "<li>Scroll to zoom, then drag to pan around the frame.</li>"
            "<li>Use the arrow keys to move through a folder.</li>"
            "<li>Right click for the full menu and every shortcut.</li>"
            "<li>Press F11 for a quiet fullscreen view, and Esc to return.</li>"
            "</ul>"));
    ui->updateCheckBox->setText(tr("Tell me when a new release is available"));

    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags() & (~Qt::WindowContextHelpButtonHint | Qt::CustomizeWindowHint));

    // Application modal on mac, window modal everywhere else
#ifdef Q_OS_MACOS
    setWindowModality(Qt::ApplicationModal);
#else
    setWindowModality(Qt::WindowModal);
#endif

    // add fonts
    qvApp->ensureFontLoaded(":/fonts/Lato-Light.ttf");
    qvApp->ensureFontLoaded(":/fonts/Lato-Regular.ttf");

    int modifier = 0;
    // set main title font
#ifdef Q_OS_MACOS
    const QFont font1 = QFont("Lato", 72, QFont::Light);
    modifier = 4;
#else
    QFont font1 = QFont("Lato", 54, QFont::Light);
#endif
    ui->logoLabel->setFont(font1);

    // set subtitle font & text
    QFont font2 = QFont("Lato", 14 + modifier);
    font2.setStyleName("Regular");
    const QString subtitleText =
            tr("Thank you for downloading qView.<br>Here's a few tips to get you started:");
    ui->subtitleLabel->setFont(font2);
    ui->subtitleLabel->setText(subtitleText);

    // set info font & text
    QFont font3 = QFont("Lato", 12 + modifier);
    font3.setStyleName("Regular");
    const QString updateText = tr("<ul><li>Right click to access the main menu</li><li>Drag the "
                                  "image to reposition it</li><li>Scroll to zoom in and "
                                  "out</li><li>Use arrow keys to switch files</li></ul>");
    ui->infoLabel->setFont(font3);
    ui->infoLabel->setText(updateText);

    ui->infoLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    ui->infoLabel->setOpenExternalLinks(true);

#ifdef QV_DISABLE_ONLINE_VERSION_CHECK
    ui->updateCheckBox->hide();
#else
    ui->updateCheckBox->setChecked(qvApp->getSettingsManager().getBool("updatenotifications"));
    connect(ui->updateCheckBox, &QCheckBox::stateChanged, qvApp, [](int state) {
        QSettings settings;
        settings.beginGroup("options");
        settings.setValue("updatenotifications", state > 0);
        qvApp->getSettingsManager().loadSettings();
    });
#endif // QV_DISABLE_ONLINE_VERSION_CHECK
}

QVWelcomeDialog::~QVWelcomeDialog()
{
    delete ui;
}
