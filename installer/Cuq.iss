; Cuq — Windows 图片查看器安装程序
; 使用 Inno Setup 6 编译；CI 通过 /DAppVersion=... 覆盖版本号。

#ifndef AppVersion
  #define AppVersion "1.0.1"
#endif
#ifndef SourceDir
  #define SourceDir "..\bin"
#endif

#define AppName "Cuq"
#define AppPublisher "ZerooTTwo"
#define AppURL "https://github.com/ZerooTTwo/Cuq"
#define AppExeName "Cuq.exe"

[Setup]
AppId={{1E0C8A6E-5A4C-4F3B-9D6B-9A7E4D0B7C21}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher={#AppPublisher}
AppPublisherURL={#AppURL}
AppSupportURL={#AppURL}/issues
AppUpdatesURL={#AppURL}/releases
VersionInfoVersion={#AppVersion}.0
VersionInfoCompany={#AppPublisher}
VersionInfoDescription=Cuq 图片查看器安装程序
VersionInfoProductName={#AppName}
VersionInfoProductVersion={#AppVersion}
; 明确使用当前用户目录：{autopf} 在部分 Inno Setup/运行环境组合下会解析成
; C:\Program Files，而本安装器是 lowest 权限的 per-user 安装，无法写入那里。
DefaultDirName={localappdata}\Programs\Cuq
DefaultGroupName=Cuq
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
OutputDir=output
OutputBaseFilename=Cuq-Setup-x64-{#AppVersion}
SetupIconFile=..\dist\win\Cuq.ico
UninstallDisplayIcon={app}\Cuq.exe
UninstallDisplayName=Cuq 图片查看器
WizardStyle=modern
WizardImageFile=assets\cuq-wizard.bmp
WizardSmallImageFile=assets\cuq-wizard-small.bmp
DisableWelcomePage=no
DisableReadyPage=no
Compression=lzma2/max
SolidCompression=yes
CloseApplications=yes
RestartApplications=no
SetupLogging=yes
; 不使用旧的 Program Files 安装记录，避免升级时沿用无写权限的目录。
UsePreviousAppDir=no

[Languages]
Name: "chinesesimplified"; MessagesFile: "languages\ChineseSimplified.isl"

[Tasks]
Name: "associate"; Description: "关联常见图片文件（用 Cuq 打开）"; GroupDescription: "文件关联："; Flags: checkedonce

[Files]
Source: "{#SourceDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Cuq 图片查看器"; Filename: "{app}\{#AppExeName}"; Comment: "Cuq 图片查看器"
Name: "{group}\卸载 Cuq"; Filename: "{uninstallexe}"

[Run]
Filename: "{app}\{#AppExeName}"; Parameters: "--register-image-app"; StatusMsg: "正在登记 Windows 图片打开方式..."; Flags: runhidden waituntilterminated; Tasks: associate
Filename: "{app}\{#AppExeName}"; Description: "启动 Cuq 图片查看器"; Flags: nowait postinstall skipifsilent

[UninstallRun]
Filename: "{app}\{#AppExeName}"; Parameters: "--unregister-image-app"; Flags: runhidden waituntilterminated; RunOnceId: "CuqUnregisterImageApp"

[UninstallDelete]
Type: filesandordirs; Name: "{app}\translations"

[Code]
procedure InitializeWizard();
var
  AssociateHint: TNewStaticText;
begin
  AssociateHint := TNewStaticText.Create(WizardForm);
  AssociateHint.Parent := WizardForm.SelectTasksPage;
  AssociateHint.Left := WizardForm.TasksList.Left;
  AssociateHint.Top := WizardForm.TasksList.Top + WizardForm.TasksList.Height + ScaleY(14);
  AssociateHint.Width := WizardForm.TasksList.Width;
  AssociateHint.Height := ScaleY(42);
  AssociateHint.AutoSize := False;
  AssociateHint.WordWrap := True;
  AssociateHint.Font.Color := clGrayText;
  AssociateHint.Caption :=
    '勾选后，可在图片的「打开方式」中选择 Cuq。' + #13#10 +
    'Windows 仍会由你在「默认应用」中确认默认图片查看器。';
end;
