#include "mainwindow.h"
#include "qvapplication.h"
#include "qvwin32functions.h"
#include "cuqtheme.h"
#include "cuqfileassociation.h"

#include <QCommandLineParser>
#include <QCryptographicHash>
#include <QDir>
#include <QFileInfo>
#include <QIcon>
#include <QLocalServer>
#include <QLocalSocket>
#include <QSettings>
#include <QSharedPointer>
#include <QThreadPool>
#include <QTimer>

#include <cstdio>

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
    QCommandLineOption registerAssociation(
            QStringLiteral("register-image-app"),
            QStringLiteral("Register Cuq as a per-user Windows image viewer, then exit."));
    QCommandLineOption unregisterAssociation(
            QStringLiteral("unregister-image-app"),
            QStringLiteral("Remove Cuq's Windows image-viewer registration, then exit."));
    parser.addOption(registerAssociation);
    parser.addOption(unregisterAssociation);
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

    if (parser.isSet(registerAssociation) || parser.isSet(unregisterAssociation)) {
        const bool registering = parser.isSet(registerAssociation);
        QString error;
        const bool ok = registering ? CuqFileAssociation::registerCuq(&error)
                                    : CuqFileAssociation::unregisterCuq(&error);
        if (!ok) {
            const QByteArray message = QStringLiteral("Cuq: %1\n")
                    .arg(error.isEmpty() ? QStringLiteral("图片打开方式登记失败。") : error)
                    .toLocal8Bit();
            std::fwrite(message.constData(), 1, size_t(message.size()), stderr);
            std::fflush(stderr);
        }
        return ok ? 0 : 1;
    }

    // Windows opens an image by starting a second Cuq.exe with the file as argv[1]. Route
    // that request into the window that is already running instead of stacking viewers.
    // The endpoint is scoped to the current user profile and carries only encoded paths.
    const QString profile = QDir::homePath() + QLatin1Char('|') + qEnvironmentVariable("USERNAME");
    const QString serverName = QStringLiteral("Cuq.SingleInstance.")
            + QString::fromLatin1(QCryptographicHash::hash(profile.toUtf8(), QCryptographicHash::Sha1)
                                          .toHex()
                                          .left(20));
    const auto revealExisting = [](MainWindow *window) {
        if (!window)
            return;
        if (window->isMinimized())
            window->showNormal();
        window->show();
        window->raise();
        window->activateWindow();
    };
    QLocalSocket probe;
    probe.connectToServer(serverName);
    if (probe.waitForConnected(280)) {
        QByteArray payload;
        for (const QString &file : parser.positionalArguments()) {
            if (!file.isEmpty())
                payload += "OPEN " + file.toUtf8().toBase64() + "\n";
        }
        payload += "SHOW\n";
        probe.write(payload);
        probe.flush();
        probe.waitForBytesWritten(1200);
        probe.disconnectFromServer();
        return 0;
    }

    QLocalServer server;
    server.setSocketOptions(QLocalServer::UserAccessOption);
    const bool listening = server.listen(serverName);

    auto *window = QVApplication::newWindow();
    if (!parser.positionalArguments().isEmpty())
        QVApplication::openFile(window, parser.positionalArguments().constFirst(), true);

    if (listening) {
        QObject::connect(&server, &QLocalServer::newConnection, &app, [&server, window, revealExisting]() {
            while (QLocalSocket *socket = server.nextPendingConnection()) {
                const auto buffer = QSharedPointer<QByteArray>::create();
                const auto consume = [socket, buffer, window, revealExisting]() {
                    buffer->append(socket->readAll());
                    while (true) {
                        const int newline = buffer->indexOf('\n');
                        if (newline < 0)
                            break;
                        const QByteArray line = buffer->left(newline).trimmed();
                        buffer->remove(0, newline + 1);
                        if (line == "SHOW") {
                            revealExisting(window);
                        } else if (line.startsWith("OPEN ")) {
                            const QString path = QString::fromUtf8(
                                    QByteArray::fromBase64(line.mid(5)));
                            if (!path.isEmpty() && QFileInfo(path).isFile()) {
                                revealExisting(window);
                                QVApplication::openFile(window, path, true);
                            }
                        }
                    }
                };
                QObject::connect(socket, &QLocalSocket::readyRead, socket, consume);
                QObject::connect(socket, &QLocalSocket::disconnected, socket, &QObject::deleteLater);
                if (socket->bytesAvailable() > 0)
                    consume();
            }
        });
    }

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
