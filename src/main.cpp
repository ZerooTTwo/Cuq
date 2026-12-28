#include "mainwindow.h"
#include "qvapplication.h"
#include "qvwin32functions.h"
#include "cuqtheme.h"

#include <QCommandLineParser>
#include <QIcon>
#include <QSettings>
#include <QThreadPool>
#include <QTimer>

int main(int argc, char *argv[])
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QCoreApplication::setOrganizationName("Cuq");
    QCoreApplication::setApplicationName("Cuq");
    QCoreApplication::setApplicationVersion(QString::number(VERSION));
    QVApplication app(argc, argv);
    CuqTheme::install(&app);
    app.setWindowIcon(QIcon(QStringLiteral(":/images/cuq.png")));

    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addPositionalArgument(QObject::tr("file"), QObject::tr("The file to open."));
#if defined Q_OS_WIN && WIN32_LOADED && QT_VERSION < QT_VERSION_CHECK(6, 7, 2)
    // Workaround for unicode characters getting mangled in certain cases. To support unicode
    // arguments on Windows, QCoreApplication normally ignores argv and gets them from the Windows
    // API instead. But this only happens if it thinks argv hasn't been modified prior to being
    // passed into QCoreApplication's constructor. Certain characters like U+2033 (double prime) get
    // converted differently in argv versus the value Qt is comparing with (__argv). This makes Qt
    // incorrectly think the data was changed, and it skips fetching unicode arguments from the API.
    // https://bugreports.qt.io/browse/QTBUG-125380
    parser.process(QVWin32Functions::getCommandLineArgs());
#else
    parser.process(app);
#endif

    auto *window = QVApplication::newWindow();
    if (!parser.positionalArguments().isEmpty())
        QVApplication::openFile(window, parser.positionalArguments().constFirst(), true);

    // Deterministic entry point for the visual regression captures in docs/. This is dormant
    // during normal use and only selects a dialog that a user could also open from the UI.
    const QString captureDialog = qEnvironmentVariable("CUQ_CAPTURE_DIALOG");
    if (captureDialog == QStringLiteral("settings") || captureDialog == QStringLiteral("about")) {
        QTimer::singleShot(180, window, [captureDialog, window]() {
            if (captureDialog == QStringLiteral("settings")) {
                if (qEnvironmentVariableIsSet("CUQ_CAPTURE_TAB")) {
                    QSettings settings;
                    settings.setValue("optionstab", qEnvironmentVariableIntValue("CUQ_CAPTURE_TAB"));
                }
                qvApp->openOptionsDialog(window);
            } else {
                qvApp->openAboutDialog(window);
            }
        });
    }

    const int ret = QApplication::exec();
    // Background tasks create QPixmaps; they must finish while the application object still exists.
    QThreadPool::globalInstance()->waitForDone();
    return ret;
}
