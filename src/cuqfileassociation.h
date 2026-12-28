#ifndef CUQFILEASSOCIATION_H
#define CUQFILEASSOCIATION_H

#include <QString>
#include <QStringList>

namespace CuqFileAssociation
{
struct Status
{
    bool supported = false;
    bool registered = false;
    bool currentExecutable = false;
    int formatCount = 0;
    int formatTotal = 0;
    int defaultCount = 0;
    QString registeredExecutable;
};

// Formats advertised by the image plugins that were actually deployed with Cuq.
QStringList imageExtensions();

// Register the running Cuq.exe for the current Windows user only. This never elevates and
// never touches another user's hive or protected Windows default-app keys.
bool registerCuq(QString *error = nullptr);
bool unregisterCuq(QString *error = nullptr);

Status status();

// Open Windows' own confirmation surface. Windows 10/11 do not allow an application to
// silently become the default image viewer; the user makes the final choice there.
bool openDefaultAppsSettings();
}

#endif // CUQFILEASSOCIATION_H
