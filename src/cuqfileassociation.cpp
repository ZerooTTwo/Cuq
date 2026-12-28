#include "cuqfileassociation.h"

#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QImageReader>
#include <QProcess>
#include <QSet>
#include <QFile>
#include <QUrl>

#ifdef Q_OS_WIN
#  include <string>
#  include <windows.h>
#endif

namespace
{
QString normalizedExecutable()
{
    const QFileInfo info(QCoreApplication::applicationFilePath());
    const QString canonical = info.canonicalFilePath();
    return QDir::toNativeSeparators(canonical.isEmpty() ? info.absoluteFilePath() : canonical);
}

QString openCommand(const QString &executable)
{
    return QLatin1Char('"') + executable + QStringLiteral("\" \"%1\"");
}

QString iconSpec(const QString &executable)
{
    return QLatin1Char('"') + executable + QStringLiteral("\",0");
}

#ifdef Q_OS_WIN
constexpr const wchar_t *CapabilitiesKey = L"Software\\Cuq\\Capabilities";
constexpr const wchar_t *AssociationKey = L"Software\\Cuq\\Association";
constexpr const wchar_t *ProgIdKey = L"Software\\Classes\\Cuq.Image";
constexpr const wchar_t *ApplicationKey = L"Software\\Classes\\Applications\\Cuq.exe";
constexpr const wchar_t *RegisteredApplicationsKey = L"Software\\RegisteredApplications";
constexpr const wchar_t *ExplorerFileExtsKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts";

// The association code builds readable HKEY_CURRENT_USER\... paths. Every
// helper below already opens with HKEY_CURRENT_USER as the root, so strip that
// textual prefix before calling the registry API; otherwise Windows would
// create a literal "HKEY_CURRENT_USER" child key under HKCU.
std::wstring registrySubKey(const QString &path)
{
    QString relative = path;
    if (relative.startsWith(QStringLiteral("HKEY_CURRENT_USER\\"), Qt::CaseInsensitive))
        relative.remove(0, 18);
    else if (relative.startsWith(QStringLiteral("HKCU\\"), Qt::CaseInsensitive))
        relative.remove(0, 5);
    return relative.toStdWString();
}

QString registryError(const wchar_t *context, LSTATUS code)
{
    return QStringLiteral("%1 (Windows 错误 %2)").arg(QString::fromWCharArray(context)).arg(code);
}

// Some locked-down machines deny registry writes from portable, unsigned
// applications even inside the current user's own hive. Buffer the exact same
// changes as a .reg script and let Windows' signed reg.exe import them. Normal
// installations never take this path.
bool fallbackActive = false;
QString fallbackText;

QString regFileString(const QString &value)
{
    QString escaped;
    escaped.reserve(value.size() + 8);
    for (const QChar ch : value) {
        if (ch == QLatin1Char('\\'))
            escaped += QStringLiteral("\\\\");
        else if (ch == QLatin1Char('"'))
            escaped += QStringLiteral("\\\"");
        else if (ch == QLatin1Char('\r'))
            escaped += QStringLiteral("\\r");
        else if (ch == QLatin1Char('\n'))
            escaped += QStringLiteral("\\n");
        else
            escaped += ch;
    }
    return escaped;
}

void startFallback()
{
    if (fallbackActive)
        return;
    fallbackActive = true;
    fallbackText = QStringLiteral("Windows Registry Editor Version 5.00\r\n\r\n");
}

void queueFallbackValue(const QString &subKey, const wchar_t *valueName, DWORD type,
                        const void *data, DWORD bytes)
{
    startFallback();
    fallbackText += QLatin1Char('[') + subKey + QStringLiteral("]\r\n");
    fallbackText += valueName ? QLatin1Char('"') + regFileString(QString::fromWCharArray(valueName))
                                            + QLatin1Char('"')
                              : QStringLiteral("@");
    fallbackText += QLatin1Char('=');
    if (type == REG_SZ || type == REG_EXPAND_SZ) {
        QString value;
        if (data && bytes >= sizeof(wchar_t)) {
            value = QString::fromWCharArray(static_cast<const wchar_t *>(data),
                                            int(bytes / sizeof(wchar_t)));
            while (value.endsWith(QChar(u'\0')))
                value.chop(1);
        }
        fallbackText += QLatin1Char('"') + regFileString(value) + QLatin1Char('"');
    } else if (type == REG_DWORD && data && bytes >= sizeof(DWORD)) {
        fallbackText += QStringLiteral("dword:%1").arg(*static_cast<const DWORD *>(data), 8, 16,
                                                       QLatin1Char('0'));
    } else {
        // OpenWithProgids accepts an empty value regardless of REG_NONE vs REG_SZ.
        fallbackText += QStringLiteral("\"\"");
    }
    fallbackText += QStringLiteral("\r\n\r\n");
}

bool flushFallback(QString *error)
{
    if (!fallbackActive)
        return true;
    const QString script = fallbackText;
    fallbackActive = false;
    fallbackText.clear();

    QFile file;
    const QString fileName = QStringLiteral("cuq-registry-%1.reg").arg(QCoreApplication::applicationPid());
    for (const QString &directory : {QDir::tempPath(), QCoreApplication::applicationDirPath()}) {
        file.setFileName(QDir(directory).filePath(fileName));
        if (file.open(QIODevice::WriteOnly | QIODevice::Truncate))
            break;
    }
    if (!file.isOpen()) {
        if (error)
            *error = QStringLiteral("无法创建注册表脚本临时文件：%1").arg(file.errorString());
        return false;
    }
    const QString path = file.fileName();
    QByteArray output;
    output.append('\xff');
    output.append('\xfe');
    const QByteArray utf16(reinterpret_cast<const char *>(script.utf16()),
                           int(script.size() * sizeof(QChar)));
    output.append(utf16);
    file.write(output);
    file.close();

    QProcess importer;
    importer.start(QStringLiteral("reg.exe"),
                   {QStringLiteral("import"), QDir::toNativeSeparators(path)});
    if (!importer.waitForStarted(5000) || !importer.waitForFinished(30000)
        || importer.exitStatus() != QProcess::NormalExit || importer.exitCode() != 0) {
        if (error) {
            const QString detail = QString::fromLocal8Bit(importer.readAllStandardError()).trimmed();
            *error = QStringLiteral("Windows 拒绝写入图片关联注册表（reg.exe：%1）。脚本保留在 %2，可在普通用户权限下手动导入，或检查安全软件与系统策略。")
                    .arg(detail.isEmpty() ? importer.errorString() : detail,
                         QDir::toNativeSeparators(file.fileName()));
        }
        return false;
    }
    file.remove();
    return true;
}

bool writeValue(const QString &subKey, const wchar_t *valueName, DWORD type,
                const void *data, DWORD bytes, QString *error)
{
    if (fallbackActive) {
        queueFallbackValue(subKey, valueName, type, data, bytes);
        return true;
    }
    HKEY key = nullptr;
    const std::wstring path = registrySubKey(subKey);
    LSTATUS result = RegCreateKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, nullptr, 0,
                                     KEY_WRITE | KEY_QUERY_VALUE, nullptr, &key, nullptr);
    if (result != ERROR_SUCCESS) {
        if (result == ERROR_ACCESS_DENIED) {
            queueFallbackValue(subKey, valueName, type, data, bytes);
            return true;
        }
        if (error)
            *error = registryError(L"无法打开注册表项", result);
        return false;
    }
    static constexpr BYTE emptyValue = 0;
    result = RegSetValueExW(key, valueName, 0, type,
                            data ? static_cast<const BYTE *>(data) : &emptyValue, bytes);
    RegCloseKey(key);
    if (result != ERROR_SUCCESS) {
        if (result == ERROR_ACCESS_DENIED) {
            queueFallbackValue(subKey, valueName, type, data, bytes);
            return true;
        }
        if (error)
            *error = registryError(L"无法写入注册表项", result);
        return false;
    }
    return true;
}

bool writeString(const QString &subKey, const wchar_t *valueName, const QString &value,
                 QString *error)
{
    const std::wstring wide = value.toStdWString();
    return writeValue(subKey, valueName, REG_SZ, wide.c_str(),
                      DWORD((wide.size() + 1) * sizeof(wchar_t)), error);
}

bool writeEmpty(const QString &subKey, const wchar_t *valueName, DWORD type, QString *error)
{
    return writeValue(subKey, valueName, type, nullptr, 0, error);
}

bool writeNamedString(const QString &subKey, const QString &valueName, const QString &value,
                      QString *error)
{
    const std::wstring name = valueName.toStdWString();
    return writeString(subKey, name.c_str(), value, error);
}

bool writeNamedEmpty(const QString &subKey, const QString &valueName, DWORD type, QString *error)
{
    const std::wstring name = valueName.toStdWString();
    return writeEmpty(subKey, name.c_str(), type, error);
}

bool readValue(const QString &subKey, const wchar_t *valueName, QByteArray *data = nullptr,
               DWORD *typeOut = nullptr)
{
    HKEY key = nullptr;
    const std::wstring path = registrySubKey(subKey);
    if (RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS)
        return false;

    DWORD type = 0;
    DWORD size = 0;
    LSTATUS result = RegQueryValueExW(key, valueName, nullptr, &type, nullptr, &size);
    if (result != ERROR_SUCCESS) {
        RegCloseKey(key);
        return false;
    }
    QByteArray buffer(qMax<DWORD>(size, 1), Qt::Uninitialized);
    result = RegQueryValueExW(key, valueName, nullptr, &type,
                              reinterpret_cast<BYTE *>(buffer.data()), &size);
    RegCloseKey(key);
    if (result != ERROR_SUCCESS)
        return false;
    if (typeOut)
        *typeOut = type;
    if (data)
        *data = buffer.left(int(size));
    return true;
}

bool readString(const QString &subKey, const wchar_t *valueName, QString *value)
{
    QByteArray data;
    DWORD type = 0;
    if (!readValue(subKey, valueName, &data, &type))
        return false;
    if (type != REG_SZ && type != REG_EXPAND_SZ)
        return false;
    if (value) {
        const int chars = int(data.size() / sizeof(wchar_t));
        *value = QString::fromWCharArray(reinterpret_cast<const wchar_t *>(data.constData()), chars);
        while (value->endsWith(QChar(u'\0')))
            value->chop(1);
    }
    return true;
}

void deleteValue(const QString &subKey, const wchar_t *valueName)
{
    if (!fallbackActive) {
        const std::wstring path = registrySubKey(subKey);
        const LSTATUS result = RegDeleteKeyValueW(HKEY_CURRENT_USER, path.c_str(), valueName);
        if (result != ERROR_ACCESS_DENIED)
            return;
    }
    startFallback();
    fallbackText += QLatin1Char('[') + subKey + QStringLiteral("]\r\n\"")
            + regFileString(QString::fromWCharArray(valueName)) + QStringLiteral("\"=-\r\n\r\n");
}

void deleteTree(const QString &subKey)
{
    if (!fallbackActive) {
        const std::wstring path = registrySubKey(subKey);
        LSTATUS result = RegDeleteTreeW(HKEY_CURRENT_USER, path.c_str());
        if (result == ERROR_SUCCESS)
            result = RegDeleteKeyW(HKEY_CURRENT_USER, path.c_str());
        if (result != ERROR_ACCESS_DENIED)
            return;
    }
    startFallback();
    fallbackText += QStringLiteral("[-") + subKey + QStringLiteral("]\r\n\r\n");
}

bool keyExists(const QString &subKey)
{
    HKEY key = nullptr;
    const std::wstring path = registrySubKey(subKey);
    if (RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS)
        return false;
    RegCloseKey(key);
    return true;
}

QString fileExtensionKey(const QString &prefix, const QString &extension)
{
    return QStringLiteral("HKEY_CURRENT_USER\\%1\\%2").arg(prefix, extension);
}
#endif
}

namespace CuqFileAssociation
{
QStringList imageExtensions()
{
    static const QStringList preferred = {
        QStringLiteral(".jpg"), QStringLiteral(".jpeg"), QStringLiteral(".png"),
        QStringLiteral(".gif"), QStringLiteral(".bmp"), QStringLiteral(".webp"),
        QStringLiteral(".tif"), QStringLiteral(".tiff"), QStringLiteral(".ico"),
        QStringLiteral(".svg"), QStringLiteral(".avif"), QStringLiteral(".heic"),
        QStringLiteral(".heif"), QStringLiteral(".jxl"), QStringLiteral(".tga"),
        QStringLiteral(".psd"), QStringLiteral(".jp2"), QStringLiteral(".qoi"),
        QStringLiteral(".exr"), QStringLiteral(".hdr"), QStringLiteral(".dds")
    };
    QSet<QString> available;
    for (const QByteArray &format : QImageReader::supportedImageFormats()) {
        const QString extension = QLatin1Char('.') + QString::fromLatin1(format).toLower();
        if (extension == QStringLiteral(".pdf"))
            continue;
        available.insert(extension);
        if (extension == QStringLiteral(".jpg")) {
            available.insert(QStringLiteral(".jpe"));
        }
    }

    QStringList ordered;
    for (const QString &extension : preferred) {
        if (available.remove(extension))
            ordered.append(extension);
    }
    // The preferred order above is the order Windows shows. Anything else the installed
    // plugins can actually decode follows alphabetically, so we never claim a format twice.
    QStringList remaining = available.values();
    remaining.sort();
    ordered.append(remaining);
    return ordered;
}

Status status()
{
    Status result;
    result.formatTotal = imageExtensions().size();
#ifdef Q_OS_WIN
    result.supported = true;
    const QString current = normalizedExecutable();
    readString(QStringLiteral("HKEY_CURRENT_USER\\%1").arg(QString::fromWCharArray(AssociationKey)),
               L"ExePath", &result.registeredExecutable);

    QString registeredPath;
    const bool linked = readString(QStringLiteral("HKEY_CURRENT_USER\\%1")
                                           .arg(QString::fromWCharArray(RegisteredApplicationsKey)),
                                   L"Cuq", &registeredPath)
            && !registeredPath.isEmpty();
    QString command;
    const bool hasCommand = readString(QStringLiteral("HKEY_CURRENT_USER\\%1\\shell\\open\\command")
                                               .arg(QString::fromWCharArray(ProgIdKey)),
                                       nullptr, &command)
            && !command.isEmpty();
    result.registered = linked && hasCommand;
    if (result.registeredExecutable.isEmpty() && hasCommand) {
        // Older or manually created registrations may not have our helper key.
        const int firstQuote = command.indexOf(QLatin1Char('"'));
        const int secondQuote = command.indexOf(QLatin1Char('"'), firstQuote + 1);
        if (firstQuote >= 0 && secondQuote > firstQuote)
            result.registeredExecutable = QDir::toNativeSeparators(command.mid(firstQuote + 1, secondQuote - firstQuote - 1));
    }
    result.currentExecutable = result.registered && !current.isEmpty()
            && QDir::cleanPath(result.registeredExecutable).compare(QDir::cleanPath(current),
                                                                   Qt::CaseInsensitive) == 0;
    result.formatCount = result.registered ? imageExtensions().size() : 0;

    const QString extRoot = QStringLiteral("HKEY_CURRENT_USER\\%1")
            .arg(QString::fromWCharArray(ExplorerFileExtsKey));
    for (const QString &extension : imageExtensions()) {
        QString progId;
        if (readString(extRoot + QLatin1Char('\\') + extension + QStringLiteral("\\UserChoice"),
                       L"ProgId", &progId)
            && (progId.compare(QStringLiteral("Cuq.Image"), Qt::CaseInsensitive) == 0
                || progId.compare(QStringLiteral("Cuq"), Qt::CaseInsensitive) == 0
                || progId.compare(QStringLiteral("Applications\\Cuq.exe"), Qt::CaseInsensitive) == 0)) {
            ++result.defaultCount;
        }
    }
#else
    Q_UNUSED(result)
#endif
    return result;
}

bool registerCuq(QString *error)
{
#ifdef Q_OS_WIN
    const QString executable = normalizedExecutable();
    if (executable.isEmpty() || !QFileInfo::exists(executable)) {
        if (error)
            *error = QStringLiteral("找不到当前 Cuq.exe，请先完整解压后再注册。");
        return false;
    }

    const QString associationRoot = QStringLiteral("HKEY_CURRENT_USER\\%1")
            .arg(QString::fromWCharArray(AssociationKey));
    const QString capabilityRoot = QStringLiteral("HKEY_CURRENT_USER\\%1")
            .arg(QString::fromWCharArray(CapabilitiesKey));
    if (!writeString(associationRoot, L"ExePath", executable, error)
        || !writeString(capabilityRoot, L"ApplicationName", QStringLiteral("Cuq"), error)
        || !writeString(capabilityRoot, L"ApplicationDescription",
                        QStringLiteral("Cuq 图片查看器：轻量、本地、像素风格"), error)
        || !writeString(capabilityRoot, L"ApplicationIcon", iconSpec(executable), error)) {
        return false;
    }

    const QStringList extensions = imageExtensions();
    const QString progId = QStringLiteral("Cuq.Image");
    for (const QString &extension : extensions) {
        if (!writeNamedString(capabilityRoot + QStringLiteral("\\FileAssociations"), extension,
                              progId, error)) {
            return false;
        }
    }

    const QString registeredApps = QStringLiteral("HKEY_CURRENT_USER\\%1")
            .arg(QString::fromWCharArray(RegisteredApplicationsKey));
    if (!writeString(registeredApps, L"Cuq", QStringLiteral("Software\\Cuq\\Capabilities"), error))
        return false;

    const QString progRoot = QStringLiteral("HKEY_CURRENT_USER\\%1").arg(ProgIdKey);
    if (!writeString(progRoot, nullptr, QStringLiteral("Cuq 图片"), error)
        || !writeString(progRoot, L"FriendlyTypeName", QStringLiteral("Cuq 图片"), error)
        || !writeString(progRoot + QStringLiteral("\\DefaultIcon"), nullptr, iconSpec(executable), error)
        || !writeString(progRoot + QStringLiteral("\\shell\\open\\command"), nullptr, openCommand(executable), error)) {
        return false;
    }

    const QString appRoot = QStringLiteral("HKEY_CURRENT_USER\\%1").arg(ApplicationKey);
    if (!writeString(appRoot, L"FriendlyAppName", QStringLiteral("Cuq 图片查看器"), error)
        || !writeString(appRoot + QStringLiteral("\\DefaultIcon"), nullptr, iconSpec(executable), error)
        || !writeString(appRoot + QStringLiteral("\\shell\\open\\command"), nullptr, openCommand(executable), error)
        || !writeString(appRoot, L"ApplicationName", QStringLiteral("Cuq.exe"), error)) {
        return false;
    }

    for (const QString &extension : extensions) {
        const QString classesRoot = fileExtensionKey(QStringLiteral("Software\\Classes"), extension);
        if (!writeEmpty(classesRoot + QStringLiteral("\\OpenWithProgids"), L"Cuq.Image", REG_NONE, error))
            return false;
        if (!writeNamedEmpty(appRoot + QStringLiteral("\\SupportedTypes"), extension, REG_SZ, error)) {
            return false;
        }
        // SystemFileAssociations is the documented per-type verb location. It gives
        // Explorer a useful "Open with Cuq" entry without touching other applications.
        const QString verbRoot = fileExtensionKey(QStringLiteral("Software\\Classes\\SystemFileAssociations"),
                                                  extension)
                + QStringLiteral("\\shell\\Cuq");
        if (!writeString(verbRoot, nullptr, QStringLiteral("用 Cuq 打开"), error)
            || !writeString(verbRoot, L"Icon", iconSpec(executable), error)
            || !writeString(verbRoot + QStringLiteral("\\command"), nullptr, openCommand(executable), error)) {
            return false;
        }
    }

    if (!flushFallback(error))
        return false;

    const Status check = status();
    if (!check.registered || !check.currentExecutable) {
        if (error)
            *error = QStringLiteral("注册表写入后校验失败，请检查当前用户是否有写入注册表的权限。");
        return false;
    }
    return true;
#else
    if (error)
        *error = QStringLiteral("图片打开方式接管仅支持 Windows。");
    return false;
#endif
}

bool unregisterCuq(QString *error)
{
    Q_UNUSED(error)
#ifdef Q_OS_WIN
    for (const QString &extension : imageExtensions()) {
        const QString classesRoot = fileExtensionKey(QStringLiteral("Software\\Classes"), extension);
        deleteValue(classesRoot + QStringLiteral("\\OpenWithProgids"), L"Cuq.Image");
        deleteTree(classesRoot + QStringLiteral("\\shell\\Cuq"));
        deleteTree(fileExtensionKey(QStringLiteral("Software\\Classes\\SystemFileAssociations"), extension)
                   + QStringLiteral("\\shell\\Cuq"));
    }
    deleteTree(QStringLiteral("HKEY_CURRENT_USER\\%1").arg(ApplicationKey));
    deleteTree(QStringLiteral("HKEY_CURRENT_USER\\%1").arg(ProgIdKey));
    deleteValue(QStringLiteral("HKEY_CURRENT_USER\\%1")
                        .arg(QString::fromWCharArray(RegisteredApplicationsKey)), L"Cuq");
    deleteTree(QStringLiteral("HKEY_CURRENT_USER\\%1").arg(CapabilitiesKey));
    deleteTree(QStringLiteral("HKEY_CURRENT_USER\\%1").arg(AssociationKey));
    if (!flushFallback(error))
        return false;
    if (status().registered) {
        if (error)
            *error = QStringLiteral("部分关联项仍被系统占用，请关闭使用 Cuq 的文件窗口后重试。");
        return false;
    }
    return true;
#else
    return false;
#endif
}

bool openDefaultAppsSettings()
{
#ifdef Q_OS_WIN
    // "registeredAppUser" makes Windows 11 open the Cuq card directly. Windows 10
    // ignores the hint and opens the Default apps page; both surfaces require the
    // user to confirm before a default changes.
    if (QDesktopServices::openUrl(QUrl(QStringLiteral(
            "ms-settings:defaultapps?registeredAppUser=Cuq")))) {
        return true;
    }
    return QProcess::startDetached(QStringLiteral("explorer.exe"),
                                   {QStringLiteral("ms-settings:defaultapps")});
#else
    return false;
#endif
}
}
