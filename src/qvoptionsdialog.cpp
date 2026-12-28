#include "qvoptionsdialog.h"
#include "ui_qvoptionsdialog.h"
#include "qvapplication.h"
#include "cuqfileassociation.h"
#include "cuqtheme.h"
#include "cuqwidgets.h"
#include <QColorDialog>
#include <QPalette>
#include <QScreen>
#include <QMessageBox>
#include <QSettings>
#include <QKeySequence>
#include <QPainter>
#include <QRadialGradient>
#include <QScrollArea>
#include <QScrollBar>
#include <QFormLayout>
#include <QPushButton>
#include <QLabel>
#include <QFrame>

#include <QDebug>

QVOptionsDialog::QVOptionsDialog(QWidget *parent) : QDialog(parent), ui(new Ui::QVOptionsDialog)
{
    ui->setupUi(this);

    // Set platform-specific modifier text for Ctrl drag checkbox
    QString ctrlString = QKeySequence(Qt::ControlModifier).toString().remove('+');
    ui->ctrlDragCheckbox->setText(ui->ctrlDragCheckbox->text().arg(ctrlString));
    ui->ctrlDragCheckbox->setToolTip(ui->ctrlDragCheckbox->toolTip().arg(ctrlString));
    // The bundled upstream translation does not cover this newer qView option.
    ui->ctrlDragCheckbox->setText(QStringLiteral("按住 Ctrl 拖动窗口"));
    ui->ctrlDragCheckbox->setToolTip(QStringLiteral("按住 Ctrl 并拖动图像，即可移动整个窗口"));

    languageRestartMessageShown = false;

    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setWindowTitle(tr("Settings"));
    setObjectName("QVOptionsDialog");

    resize(1120, 740);
    setMinimumSize(1120, 740);
    setMaximumSize(1120, 740);
    setupCuqPresentation();

    qvApp->ensureFontLoaded(":/fonts/MaterialIconsOutlined-Regular.otf");

    connect(ui->categoryList, &QListWidget::currentRowChanged, this, [this](int currentRow) { ui->stackedWidget->setCurrentIndex(currentRow); });
    connect(ui->buttonBox, &QDialogButtonBox::clicked, this, &QVOptionsDialog::buttonBoxClicked);
    connect(ui->shortcutsTable, &QTableWidget::cellDoubleClicked, this,
            &QVOptionsDialog::shortcutCellDoubleClicked);
    connect(ui->bgColorCheckbox, &QCheckBox::stateChanged, this,
            &QVOptionsDialog::bgColorCheckboxStateChanged);
    connect(ui->scalingCheckbox, &QCheckBox::stateChanged, this,
            &QVOptionsDialog::scalingCheckboxStateChanged);

    QSettings settings;

    populateCategories(settings.value("optionstab", 1).toInt());
    populateLanguages();

    // On macOS, the dialog should not be dependent on any window
#ifndef Q_OS_MACOS
    setWindowModality(Qt::WindowModal);
#else
    // Load window geometry
    restoreGeometry(settings.value("optionsgeometry").toByteArray());
#endif

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // Hide scroll zoom auto-detect option if unsupported
    // TODO: This causes an issue with saving/loading settings
    // between different Qt versions.
    ui->scrollZoomsComboBox->removeItem(1);
#endif

    if (QOperatingSystemVersion::current()
        < QOperatingSystemVersion(QOperatingSystemVersion::MacOS, 13)) {
        setWindowTitle("Preferences");
    }

#ifdef QV_DISABLE_ONLINE_VERSION_CHECK
    ui->updateCheckbox->hide();
#endif // QV_DISABLE_ONLINE_VERSION_CHECK

// Platform specific settings
#ifdef Q_OS_MACOS
    ui->menubarCheckbox->hide();
#else
    ui->forceDarkModeCheckbox->hide();
    ui->hideTitlebarCheckbox->hide();
    ui->quitOnLastWindowCheckbox->hide();
#endif

// Hide language selection below 5.12, as 5.12 does not support embedding the translations :(
#if (QT_VERSION < QT_VERSION_CHECK(5, 12, 0))
    ui->langComboBox->hide();
    ui->langComboLabel->hide();
#endif

// Hide color space conversion below 5.14, which is when color space support was introduced
#if (QT_VERSION < QT_VERSION_CHECK(5, 14, 0))
    ui->colorSpaceConversionComboBox->hide();
    ui->colorSpaceConversionLabel->hide();
#endif

    syncSettings(false, true);
    connect(ui->windowResizeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            &QVOptionsDialog::windowResizeComboBoxCurrentIndexChanged);
    connect(ui->langComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            &QVOptionsDialog::languageComboBoxCurrentIndexChanged);
    connect(ui->scrollZoomsComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            &QVOptionsDialog::scrollZoomsComboBoxCurrentIndexChanged);
    syncShortcuts();
    updateButtonBox();
}

void QVOptionsDialog::setupCuqPresentation()
{
    m_titleBar = new CuqTitleBar(this);
    m_titleBar->setDialogMode(true);
    m_titleBar->setSubtitle(QStringLiteral("设置"));
    m_titleBar->setGeometry(0, 0, width(), CuqTheme::TitleBarHeight);
    m_titleBar->raise();

    // Each category is a quiet, unboxed sheet: micro label, short title, one line of
    // context, then the original qView controls at full function.
    struct PageCopy
    {
        const char *kicker;
        const char *title;
        const char *description;
    };
    const QList<PageCopy> copy = {
        { "01 / 窗口", "窗口", "边框、尺寸与背景。" },
        { "02 / 图像", "图像", "缩放、色彩与动态画面。" },
        { "03 / 行为", "行为", "文件夹、幻灯片与本地记录。" },
        { "04 / 快捷键", "快捷键", "双击按键绑定即可修改。" }
    };
    for (int i = ui->stackedWidget->count() - 1; i >= 0; --i) {
        QWidget *page = ui->stackedWidget->widget(i);
        ui->stackedWidget->removeWidget(page);
        auto *shell = new QWidget(ui->stackedWidget);
        shell->setObjectName("cuqSettingsCard");
        shell->setAttribute(Qt::WA_StyledBackground, true);
        auto *shellLayout = new QVBoxLayout(shell);
        shellLayout->setContentsMargins(24, 18, 22, 12);
        shellLayout->setSpacing(0);

        auto *kicker = new QLabel(tr(copy.value(i).kicker), shell);
        kicker->setObjectName("cuqPageKicker");
        kicker->setFont(CuqTheme::pixelUiFont(10));
        shellLayout->addWidget(kicker);
        shellLayout->addSpacing(7);

        auto *title = new QLabel(tr(copy.value(i).title), shell);
        title->setObjectName("cuqPageTitle");
        title->setFont(CuqTheme::pixelUiFont(18, true));
        title->setWordWrap(true);
        shellLayout->addWidget(title);
        shellLayout->addSpacing(5);

        auto *description = new QLabel(tr(copy.value(i).description), shell);
        description->setObjectName("cuqPageDescription");
        description->setFont(CuqTheme::pixelUiFont(11));
        description->setWordWrap(true);
        shellLayout->addWidget(description);
        shellLayout->addSpacing(13);

        page->setAutoFillBackground(false);
        page->setStyleSheet("background: transparent;");
        if (QLayout *pageLayout = page->layout())
            pageLayout->setContentsMargins(0, 0, 8, 0);
        shellLayout->addWidget(page, 1);
        // removeWidget() hides the page; it has to be shown again once adopted by its new card.
        page->show();
        ui->stackedWidget->insertWidget(i, shell);
    }

    // A dedicated Windows integration page: registering Cuq is explicit, reversible and
    // scoped to the current user. Windows itself still asks the user to confirm the default.
    auto *assocShell = new QWidget(ui->stackedWidget);
    assocShell->setObjectName("cuqSettingsCard");
    assocShell->setAttribute(Qt::WA_StyledBackground, true);
    auto *assocLayout = new QVBoxLayout(assocShell);
    assocLayout->setContentsMargins(24, 18, 22, 14);
    assocLayout->setSpacing(0);
    auto *assocKicker = new QLabel(QStringLiteral("05 / WINDOWS 集成"), assocShell);
    assocKicker->setObjectName("cuqPageKicker");
    assocKicker->setFont(CuqTheme::pixelUiFont(10));
    assocLayout->addWidget(assocKicker);
    assocLayout->addSpacing(7);
    auto *assocTitle = new QLabel(QStringLiteral("Windows 图片打开"), assocShell);
    assocTitle->setObjectName("cuqPageTitle");
    assocTitle->setFont(CuqTheme::pixelUiFont(18, true));
    assocLayout->addWidget(assocTitle);
    assocLayout->addSpacing(5);
    auto *assocDescription = new QLabel(QStringLiteral("让 Cuq 接管「打开方式」，也能成为默认图片查看器。"), assocShell);
    assocDescription->setObjectName("cuqPageDescription");
    assocDescription->setFont(CuqTheme::pixelUiFont(11));
    assocLayout->addWidget(assocDescription);
    assocLayout->addSpacing(14);

    auto *assocStatusFrame = new QFrame(assocShell);
    assocStatusFrame->setObjectName("cuqAssocStatus");
    auto *assocStatusLayout = new QVBoxLayout(assocStatusFrame);
    assocStatusLayout->setContentsMargins(14, 11, 14, 11);
    assocStatusLayout->setSpacing(6);
    m_assocStatus = new QLabel(assocStatusFrame);
    m_assocStatus->setObjectName("cuqAssocHeadline");
    m_assocStatus->setFont(CuqTheme::pixelUiFont(13, true));
    m_assocStatus->setWordWrap(true);
    assocStatusLayout->addWidget(m_assocStatus);
    m_assocFormats = new QLabel(assocStatusFrame);
    m_assocFormats->setObjectName("cuqAssocFormats");
    m_assocFormats->setFont(CuqTheme::pixelUiFont(11));
    m_assocFormats->setWordWrap(true);
    assocStatusLayout->addWidget(m_assocFormats);
    assocLayout->addWidget(assocStatusFrame);
    assocLayout->addSpacing(14);

    auto *assocButtons = new QHBoxLayout();
    assocButtons->setSpacing(8);
    auto *registerButton = new QPushButton(QStringLiteral("接管图片打开"), assocShell);
    registerButton->setObjectName("cuqAssocPrimary");
    registerButton->setFont(CuqTheme::pixelUiFont(13, true));
    registerButton->setCursor(Qt::PointingHandCursor);
    registerButton->setFocusPolicy(Qt::NoFocus);
    registerButton->setMinimumHeight(36);
    m_assocUnregister = new QPushButton(QStringLiteral("撤销接管"), assocShell);
    m_assocUnregister->setFont(CuqTheme::pixelUiFont(12));
    m_assocUnregister->setCursor(Qt::PointingHandCursor);
    m_assocUnregister->setFocusPolicy(Qt::NoFocus);
    m_assocUnregister->setMinimumHeight(36);
    auto *openSettingsButton = new QPushButton(QStringLiteral("打开默认应用"), assocShell);
    openSettingsButton->setFont(CuqTheme::pixelUiFont(12));
    openSettingsButton->setCursor(Qt::PointingHandCursor);
    openSettingsButton->setFocusPolicy(Qt::NoFocus);
    openSettingsButton->setMinimumHeight(36);
    assocButtons->addWidget(registerButton);
    assocButtons->addWidget(m_assocUnregister);
    assocButtons->addWidget(openSettingsButton);
    assocButtons->addStretch(1);
    assocLayout->addLayout(assocButtons);
    assocLayout->addSpacing(12);

    auto *assocHint = new QLabel(
            QStringLiteral("接管会为常见图片格式登记「用 Cuq 打开」，只写入当前用户，无需管理员权限。"
                           "Windows 要求由你在「设置 → 默认应用」中确认默认程序，Cuq 不会静默修改默认选择。"
                           "移动 Cuq 文件夹后，请重新点击「接管图片打开」。"),
            assocShell);
    assocHint->setObjectName("cuqAssocHint");
    assocHint->setFont(CuqTheme::pixelUiFont(11));
    assocHint->setWordWrap(true);
    assocLayout->addWidget(assocHint);
    assocLayout->addStretch(1);
    ui->stackedWidget->addWidget(assocShell);

    connect(registerButton, &QPushButton::clicked, this, [this]() {
        QString error;
        if (!CuqFileAssociation::registerCuq(&error)) {
            QMessageBox::warning(this, QStringLiteral("无法接管图片打开"), error);
            return;
        }
        refreshAssociationUi();
        CuqFileAssociation::openDefaultAppsSettings();
    });
    connect(m_assocUnregister, &QPushButton::clicked, this, [this]() {
        QString error;
        if (!CuqFileAssociation::unregisterCuq(&error)) {
            QMessageBox::warning(this, QStringLiteral("无法撤销接管"), error);
            return;
        }
        refreshAssociationUi();
    });
    connect(openSettingsButton, &QPushButton::clicked, this, []() {
        CuqFileAssociation::openDefaultAppsSettings();
    });
    refreshAssociationUi();

    ui->stackedWidget->setStyleSheet("QStackedWidget { background: transparent; border: none; }");

    for (QScrollArea *area : ui->stackedWidget->findChildren<QScrollArea *>()) {
        area->setFrameShape(QFrame::NoFrame);
        area->setStyleSheet("QScrollArea { background: transparent; border: none; }"
                            "QScrollArea > QWidget > QWidget { background: transparent; }");
        area->viewport()->setAutoFillBackground(false);
    }
    for (QFormLayout *form : ui->stackedWidget->findChildren<QFormLayout *>()) {
        form->setContentsMargins(0, 0, 4, 8);
        form->setHorizontalSpacing(20);
        form->setVerticalSpacing(11);
        form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
        form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        form->setRowWrapPolicy(QFormLayout::DontWrapRows);
    }

    // The settings dialog gets its own typographic rail instead of qView's icon list.
    ui->horizontalLayout->removeWidget(ui->categoryList);
    auto *sidebar = new QWidget(ui->stackedWidget->parentWidget());
    sidebar->setObjectName("cuqSettingsSidebar");
    sidebar->setFixedWidth(172);
    auto *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(2, 18, 0, 10);
    sideLayout->setSpacing(0);
    auto *sideKicker = new QLabel(QStringLiteral("设置"), sidebar);
    sideKicker->setObjectName("cuqSideKicker");
    sideKicker->setFont(CuqTheme::pixelUiFont(12));
    sideLayout->addWidget(sideKicker);
    sideLayout->addSpacing(8);
    auto *sideTitle = new QLabel(QStringLiteral("cuq."), sidebar);
    sideTitle->setObjectName("cuqSideTitle");
    sideTitle->setFont(CuqTheme::pixelFont(22));
    sideLayout->addWidget(sideTitle);
    sideLayout->addSpacing(22);
    ui->categoryList->setParent(sidebar);
    ui->categoryList->setFixedWidth(172);
    ui->categoryList->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->categoryList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    sideLayout->addWidget(ui->categoryList);
    sideLayout->addStretch(1);
    auto *localHead = new QLabel(QStringLiteral("本地 / 离线"), sidebar);
    localHead->setObjectName("cuqSideLocal");
    localHead->setFont(CuqTheme::pixelUiFont(10));
    sideLayout->addWidget(localHead);
    sideLayout->addSpacing(7);
    auto *localBody = new QLabel(QStringLiteral("仅保存在此设备。"), sidebar);
    localBody->setObjectName("cuqSideNote");
    localBody->setFont(CuqTheme::pixelUiFont(10));
    sideLayout->addWidget(localBody);
    ui->horizontalLayout->insertWidget(0, sidebar, 0);
    ui->horizontalLayout->setStretch(0, 0);
    ui->horizontalLayout->setStretch(1, 1);
    ui->horizontalLayout->setSpacing(20);

    ui->verticalLayout->setContentsMargins(26, CuqTheme::TitleBarHeight + 12, 26, 16);
    ui->verticalLayout->setSpacing(12);
    ui->buttonBox->setContentsMargins(0, 0, 0, 0);

    if (auto *button = ui->buttonBox->button(QDialogButtonBox::RestoreDefaults)) {
        button->setText(QStringLiteral("恢复默认"));
        button->setObjectName("cuqReset");
    }
    if (auto *button = ui->buttonBox->button(QDialogButtonBox::Apply)) {
        button->setText(QStringLiteral("应用"));
        button->setObjectName("cuqApply");
    }
    if (auto *button = ui->buttonBox->button(QDialogButtonBox::Cancel)) {
        button->setText(QStringLiteral("取消"));
        button->setObjectName("cuqCancel");
    }
    if (auto *button = ui->buttonBox->button(QDialogButtonBox::Ok)) {
        button->setText(QStringLiteral("保存"));
        button->setObjectName("cuqSave");
    }

    setStyleSheet(QStringLiteral(R"QSS(
QDialog#QVOptionsDialog {
    background-color: #000000;
    color: #d4d4d4;
}
QDialog#QVOptionsDialog QLabel {
    background: transparent;
    color: #8d8d8d;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 12px;
}
QDialog#QVOptionsDialog QLabel#cuqPageKicker {
    color: #858585;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 8px;
}
QDialog#QVOptionsDialog QLabel#cuqPageTitle {
    color: #f2f2f2;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 18px;
    font-weight: 600;
}
QDialog#QVOptionsDialog QLabel#cuqPageDescription {
    color: #747474;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 11px;
}
QDialog#QVOptionsDialog QWidget#cuqSettingsCard {
    background-color: #050505;
    border: 1px solid #1e1e1e;
    border-radius: 0px;
}
QDialog#QVOptionsDialog QLabel#cuqSideKicker {
    color: #777777;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 8px;
}
QDialog#QVOptionsDialog QLabel#cuqSideTitle {
    color: #f2f2f2;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 22px;
}
QDialog#QVOptionsDialog QLabel#cuqSideLocal {
    color: #646464;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 9px;
}
QDialog#QVOptionsDialog QLabel#cuqSideNote {
    color: #5a5a5a;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 11px;
}
QDialog#QVOptionsDialog QListWidget#categoryList {
    background: transparent;
    border: none;
    outline: 0;
    padding: 0;
}
QDialog#QVOptionsDialog QListWidget#categoryList::item {
    color: #868686;
    background: transparent;
    border: none;
    border-left: 2px solid transparent;
    border-radius: 0px;
    padding: 7px 9px;
    margin-bottom: 2px;
}
QDialog#QVOptionsDialog QListWidget#categoryList::item:hover {
    color: #d4d4d4;
    background-color: #101010;
}
QDialog#QVOptionsDialog QListWidget#categoryList::item:selected {
    color: #f2f2f2;
    background-color: #151515;
    border-left: 2px solid #f2f2f2;
}
QDialog#QVOptionsDialog QComboBox,
QDialog#QVOptionsDialog QSpinBox,
QDialog#QVOptionsDialog QDoubleSpinBox,
QDialog#QVOptionsDialog QLineEdit {
    min-height: 20px;
    padding: 5px 9px;
    color: #dfdfdf;
    background-color: #101010;
    border: 1px solid #282828;
    border-radius: 0px;
    selection-background-color: #444444;
    selection-color: #f2f2f2;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 12px;
}
QDialog#QVOptionsDialog QComboBox:hover,
QDialog#QVOptionsDialog QSpinBox:hover,
QDialog#QVOptionsDialog QDoubleSpinBox:hover,
QDialog#QVOptionsDialog QLineEdit:hover {
    border-color: #3d3d3d;
}
QDialog#QVOptionsDialog QComboBox:focus,
QDialog#QVOptionsDialog QSpinBox:focus,
QDialog#QVOptionsDialog QDoubleSpinBox:focus,
QDialog#QVOptionsDialog QLineEdit:focus {
    border-color: #f2f2f2;
}
QDialog#QVOptionsDialog QComboBox:disabled,
QDialog#QVOptionsDialog QSpinBox:disabled,
QDialog#QVOptionsDialog QDoubleSpinBox:disabled,
QDialog#QVOptionsDialog QLineEdit:disabled {
    color: #4c4c4c;
    background-color: #0b0b0b;
    border-color: #191919;
}
QDialog#QVOptionsDialog QComboBox::drop-down {
    subcontrol-origin: padding;
    subcontrol-position: top right;
    width: 26px;
    border-left: 1px solid #232323;
}
QDialog#QVOptionsDialog QComboBox QAbstractItemView {
    color: #dfdfdf;
    background-color: #101010;
    border: 1px solid #343434;
    outline: 0;
    selection-background-color: #1e1e1e;
    selection-color: #f2f2f2;
}
QDialog#QVOptionsDialog QCheckBox,
QDialog#QVOptionsDialog QRadioButton {
    color: #d3d3d3;
    background: transparent;
    spacing: 8px;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 12px;
}
QDialog#QVOptionsDialog QCheckBox:disabled,
QDialog#QVOptionsDialog QRadioButton:disabled {
    color: #565656;
}
QDialog#QVOptionsDialog QCheckBox::indicator,
QDialog#QVOptionsDialog QRadioButton::indicator {
    width: 14px;
    height: 14px;
    background-color: #0c0c0c;
    border: 1px solid #454545;
}
QDialog#QVOptionsDialog QCheckBox::indicator {
    border-radius: 0px;
}
QDialog#QVOptionsDialog QRadioButton::indicator {
    border-radius: 0px;
}
QDialog#QVOptionsDialog QCheckBox::indicator:hover,
QDialog#QVOptionsDialog QRadioButton::indicator:hover {
    border-color: #767676;
}
QDialog#QVOptionsDialog QCheckBox::indicator:checked,
QDialog#QVOptionsDialog QRadioButton::indicator:checked {
    background-color: #f2f2f2;
    border-color: #f2f2f2;
}
QDialog#QVOptionsDialog QCheckBox::indicator:disabled,
QDialog#QVOptionsDialog QRadioButton::indicator:disabled {
    background-color: #0a0a0a;
    border-color: #222222;
}
QDialog#QVOptionsDialog QPushButton {
    padding: 6px 12px;
    color: #d3d3d3;
    background-color: #080808;
    border: 1px solid #3b3b3b;
    border-radius: 0px;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 12px;
}
QDialog#QVOptionsDialog QPushButton:hover {
    color: #050505;
    border-color: #f2f2f2;
    background-color: #f2f2f2;
}
QDialog#QVOptionsDialog QPushButton:pressed {
    color: #050505;
    border-color: #bdbdbd;
    background-color: #bdbdbd;
}
QDialog#QVOptionsDialog QPushButton:disabled {
    color: #494949;
    border-color: #1c1c1c;
    background-color: #0c0c0c;
}
QDialog#QVOptionsDialog QTableWidget {
    color: #d3d3d3;
    background-color: #0d0d0d;
    alternate-background-color: #0f0f0f;
    border: 1px solid #232323;
    border-radius: 0px;
    gridline-color: #191919;
    outline: 0;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 12px;
}
QDialog#QVOptionsDialog QTableWidget::item {
    padding: 4px 8px;
}
QDialog#QVOptionsDialog QTableWidget::item:selected {
    color: #f2f2f2;
    background-color: #1e1e1e;
}
QDialog#QVOptionsDialog QHeaderView::section {
    color: #8d8d8d;
    background-color: #0b0b0b;
    border: none;
    border-bottom: 1px solid #232323;
    padding: 7px 8px;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 10px;
}
QDialog#QVOptionsDialog QScrollBar:vertical {
    background: transparent;
    width: 6px;
    margin: 0;
}
QDialog#QVOptionsDialog QScrollBar::handle:vertical {
    background: #353535;
    border-radius: 0px;
    min-height: 28px;
}
QDialog#QVOptionsDialog QScrollBar::handle:vertical:hover {
    background: #5b5b5b;
}
QDialog#QVOptionsDialog QScrollBar::add-line:vertical,
QDialog#QVOptionsDialog QScrollBar::sub-line:vertical {
    height: 0;
}
QDialog#QVOptionsDialog QScrollBar::add-page:vertical,
QDialog#QVOptionsDialog QScrollBar::sub-page:vertical {
    background: transparent;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton {
    min-width: 76px;
    padding: 7px 14px;
    color: #e8e8e8;
    background-color: #080808;
    border: 1px solid #3b3b3b;
    border-radius: 0px;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 12px;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton:hover:enabled {
    color: #050505;
    border-color: #f2f2f2;
    background-color: #f2f2f2;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqReset {
    margin-left: 8px;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqApply:enabled {
    color: #e8e8e8;
    border-color: #6a6a6a;
    background-color: #080808;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqSave:enabled {
    color: #050505;
    background-color: #f2f2f2;
    border-color: #f2f2f2;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqSave:hover {
    background-color: #ffffff;
    border-color: #ffffff;
    color: #050505;
}
QDialog#QVOptionsDialog QFrame#cuqAssocStatus {
    background-color: #090909;
    border: 1px solid #262626;
    border-radius: 0px;
}
QDialog#QVOptionsDialog QLabel#cuqAssocHeadline {
    color: #f2f2f2;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 13px;
    font-weight: 600;
}
QDialog#QVOptionsDialog QLabel#cuqAssocFormats {
    color: #9a9a9a;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 11px;
}
QDialog#QVOptionsDialog QLabel#cuqAssocHint {
    color: #777777;
    font-family: '__CUQ_PIXEL_UI__';
    font-size: 11px;
}
QDialog#QVOptionsDialog QPushButton#cuqAssocPrimary {
    color: #050505;
    background-color: #f2f2f2;
    border-color: #f2f2f2;
}
QDialog#QVOptionsDialog QPushButton#cuqAssocPrimary:hover {
    background-color: #ffffff;
    border-color: #ffffff;
    color: #050505;
}
)QSS").replace(QStringLiteral("__CUQ_PIXEL_UI__"), CuqTheme::pixelUiFamily()));
}

void QVOptionsDialog::refreshAssociationUi()
{
    if (!m_assocStatus || !m_assocFormats || !m_assocUnregister)
        return;

    const CuqFileAssociation::Status status = CuqFileAssociation::status();
    if (!status.supported) {
        m_assocStatus->setText(QStringLiteral("当前系统不支持图片关联。"));
        m_assocFormats->setText(QStringLiteral("图片关联仅对 Windows 生效。"));
        m_assocUnregister->setEnabled(false);
        return;
    }

    if (!status.registered) {
        m_assocStatus->setText(QStringLiteral("尚未接管"));
        m_assocFormats->setText(
                QStringLiteral("Cuq 支持 %1 种常见图片格式，可为它们登记「用 Cuq 打开」。")
                        .arg(status.formatTotal));
    } else if (!status.currentExecutable) {
        m_assocStatus->setText(QStringLiteral("需要重新接管"));
        m_assocFormats->setText(
                QStringLiteral("之前登记的 Cuq 已不在当前位置：%1。请重新点击「接管图片打开」，"
                               "让 Windows 指向正在运行的这个 Cuq.exe。")
                        .arg(status.registeredExecutable));
    } else if (status.defaultCount > 0) {
        m_assocStatus->setText(QStringLiteral("已接管图片打开"));
        m_assocFormats->setText(
                QStringLiteral("已登记 %1 种图片格式，其中 %2 种默认由 Cuq 打开。可在「打开默认应用」中管理或调整。")
                        .arg(status.formatCount)
                        .arg(status.defaultCount));
    } else {
        m_assocStatus->setText(QStringLiteral("已登记，等待设为默认"));
        m_assocFormats->setText(
                QStringLiteral("已登记 %1 种图片格式。Windows 需要你本人确认：点击「打开默认应用」，"
                               "在设置中找到 Cuq 或「Cuq 图片」，再选择设为默认。")
                        .arg(status.formatCount));
    }
    m_assocUnregister->setEnabled(status.registered);
}

void QVOptionsDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.fillRect(rect(), CuqTheme::background());
    painter.setPen(QColor(0x1c, 0x1c, 0x1c));
    painter.drawRect(rect().adjusted(0, 0, -1, -1));
}

void QVOptionsDialog::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);
    if (m_titleBar) {
        m_titleBar->setGeometry(0, 0, width(), CuqTheme::TitleBarHeight);
        m_titleBar->raise();
    }
}

QVOptionsDialog::~QVOptionsDialog()
{
    delete ui;
}

void QVOptionsDialog::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::PaletteChange)
    {
        populateCategories(ui->categoryList->currentRow());
    }
    QDialog::changeEvent(event);
}

void QVOptionsDialog::done(int r)
{
    // Save window geometry
    QSettings settings;
    settings.setValue("optionsgeometry", saveGeometry());
    settings.setValue("optionstab", ui->categoryList->currentRow());

    QDialog::done(r);
}

void QVOptionsDialog::modifySetting(QString key, QVariant value)
{
    transientSettings.insert(key, value);
    updateButtonBox();
}

void QVOptionsDialog::saveSettings()
{
    QSettings settings;
    settings.beginGroup("options");

    const auto keys = transientSettings.keys();
    for (const auto &key : keys) {
        const auto &value = transientSettings[key];
        settings.setValue(key, value);
    }

    settings.endGroup();
    settings.beginGroup("shortcuts");

    const auto &shortcutsList = qvApp->getShortcutManager().getShortcutsList();
    for (int i = 0; i < transientShortcuts.length(); i++) {
        settings.setValue(shortcutsList.value(i).name, transientShortcuts.value(i));
    }

    qvApp->getShortcutManager().updateShortcuts();
    qvApp->getSettingsManager().loadSettings();
}

void QVOptionsDialog::syncSettings(bool defaults, bool makeConnections)
{
    auto &settingsManager = qvApp->getSettingsManager();
    settingsManager.loadSettings();

    // bgcolorenabled
    syncCheckbox(ui->bgColorCheckbox, "bgcolorenabled", defaults, makeConnections);
    if (ui->bgColorCheckbox->isChecked())
        ui->bgColorButton->setEnabled(true);
    else
        ui->bgColorButton->setEnabled(false);
    // bgcolor
    ui->bgColorButton->setText(settingsManager.getString("bgcolor", defaults));
    transientSettings.insert("bgcolor", ui->bgColorButton->text());
    updateBgColorButton();
    connect(ui->bgColorButton, &QPushButton::clicked, this, &QVOptionsDialog::bgColorButtonClicked);
    // titlebarmode
    syncRadioButtons({ ui->titlebarRadioButton0, ui->titlebarRadioButton1, ui->titlebarRadioButton2,
                       ui->titlebarRadioButton3 },
                     "titlebarmode", defaults, makeConnections);
    // windowresizemode
    syncComboBox(ui->windowResizeComboBox, "windowresizemode", defaults, makeConnections);
    windowResizeComboBoxCurrentIndexChanged(ui->windowResizeComboBox->currentIndex());
    // minwindowresizedpercentage
    syncSpinBox(ui->minWindowResizeSpinBox, "minwindowresizedpercentage", defaults,
                makeConnections);
    // maxwindowresizedperecentage
    syncSpinBox(ui->maxWindowResizeSpinBox, "maxwindowresizedpercentage", defaults,
                makeConnections);
    // hidetitlebar
    syncCheckbox(ui->hideTitlebarCheckbox, "hidetitlebar", defaults, makeConnections);
    // forcedarkmode
    syncCheckbox(ui->forceDarkModeCheckbox, "forcedarkmode", defaults, makeConnections);
    // quitonlastwindow
    syncCheckbox(ui->quitOnLastWindowCheckbox, "quitonlastwindow", defaults, makeConnections);
    // ctrldragwindow
    syncCheckbox(ui->ctrlDragCheckbox, "ctrldragwindow", defaults, makeConnections);
    // menubarenabled
    syncCheckbox(ui->menubarCheckbox, "menubarenabled", defaults, makeConnections);
    // fullscreendetails
    syncCheckbox(ui->detailsInFullscreen, "fullscreendetails", defaults, makeConnections);
    // filteringenabled
    syncCheckbox(ui->filteringCheckbox, "filteringenabled", defaults, makeConnections);
    // scalingenabled
    syncCheckbox(ui->scalingCheckbox, "scalingenabled", defaults, makeConnections);
    ui->scalingTwoCheckbox->setEnabled(ui->scalingCheckbox->isChecked());
    // scalingtwoenabled
    syncCheckbox(ui->scalingTwoCheckbox, "scalingtwoenabled", defaults, makeConnections);
    // scalefactor
    syncSpinBox(ui->scaleFactorSpinBox, "scalefactor", defaults, makeConnections);
    // scrollzoom
    syncComboBox(ui->scrollZoomsComboBox, "scrollzoom", defaults, makeConnections);
    // fractionalzoom
    syncCheckbox(ui->fractionalZoomCheckbox, "fractionalzoom", defaults, makeConnections);
    // cursorzoom
    syncCheckbox(ui->cursorZoomCheckbox, "cursorzoom", defaults, makeConnections);
    // cropmode
    syncComboBox(ui->cropModeComboBox, "cropmode", defaults, makeConnections);
    // pastactualsizeenabled
    syncCheckbox(ui->pastActualSizeCheckbox, "pastactualsizeenabled", defaults, makeConnections);
    // colorspaceconversion
    syncComboBox(ui->colorSpaceConversionComboBox, "colorspaceconversion", defaults,
                 makeConnections);
    // language
    syncComboBoxData(ui->langComboBox, "language", defaults, makeConnections);
    // sortmode
    syncComboBox(ui->sortComboBox, "sortmode", defaults, makeConnections);
    // sortdescending
    syncRadioButtons({ ui->descendingRadioButton0, ui->descendingRadioButton1 }, "sortdescending",
                     defaults, makeConnections);
    // preloadingmode
    syncComboBox(ui->preloadingComboBox, "preloadingmode", defaults, makeConnections);
    // loopfolders
    syncCheckbox(ui->loopFoldersCheckbox, "loopfoldersenabled", defaults, makeConnections);
    // slideshowreversed
    syncComboBox(ui->slideshowDirectionComboBox, "slideshowreversed", defaults, makeConnections);
    // slideshowtimer
    syncDoubleSpinBox(ui->slideshowTimerSpinBox, "slideshowtimer", defaults, makeConnections);
    // afterdelete
    syncComboBox(ui->afterDeletionComboBox, "afterdelete", defaults, makeConnections);
    // askdelete
    syncCheckbox(ui->askDeleteCheckbox, "askdelete", defaults, makeConnections);
    // allowmimecontentdetection
    syncCheckbox(ui->mimeContentDetectionCheckbox, "allowmimecontentdetection", defaults,
                 makeConnections);
    // saverecents
    syncCheckbox(ui->saveRecentsCheckbox, "saverecents", defaults, makeConnections);
    // updatenotifications
    syncCheckbox(ui->updateCheckbox, "updatenotifications", defaults, makeConnections);
    // skiphidden
    syncCheckbox(ui->skipHiddenCheckbox, "skiphidden", defaults, makeConnections);
}

void QVOptionsDialog::syncCheckbox(QCheckBox *checkbox, const QString &key, bool defaults,
                                   bool makeConnection)
{
    auto val = qvApp->getSettingsManager().getBool(key, defaults);
    checkbox->setChecked(val);
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(checkbox, &QCheckBox::stateChanged, this,
                [this, key](int arg1) { modifySetting(key, static_cast<bool>(arg1)); });
    }
}

void QVOptionsDialog::syncRadioButtons(QList<QRadioButton *> buttons, const QString &key,
                                       bool defaults, bool makeConnection)
{
    auto val = qvApp->getSettingsManager().getInt(key, defaults);
    buttons.value(val)->setChecked(true);
    transientSettings.insert(key, val);

    if (makeConnection) {
        for (int i = 0; i < buttons.length(); i++) {
            connect(buttons.value(i), &QRadioButton::clicked, this,
                    [this, key, i] { modifySetting(key, i); });
        }
    }
}

void QVOptionsDialog::syncComboBox(QComboBox *comboBox, const QString &key, bool defaults,
                                   bool makeConnection)
{
    auto val = qvApp->getSettingsManager().getInt(key, defaults);
    comboBox->setCurrentIndex(val);
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
                [this, key](int index) { modifySetting(key, index); });
    }
}

void QVOptionsDialog::syncComboBoxData(QComboBox *comboBox, const QString &key, bool defaults,
                                       bool makeConnection)
{
    auto val = qvApp->getSettingsManager().getString(key, defaults);
    comboBox->setCurrentIndex(comboBox->findData(val));
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
                [this, key, comboBox](int index) {
                    Q_UNUSED(index)
                    modifySetting(key, comboBox->currentData());
                });
    }
}

void QVOptionsDialog::syncSpinBox(QSpinBox *spinBox, const QString &key, bool defaults,
                                  bool makeConnection)
{
    auto val = qvApp->getSettingsManager().getInt(key, defaults);
    spinBox->setValue(val);
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(spinBox, QOverload<int>::of(&QSpinBox::valueChanged), this,
                [this, key](int arg1) { modifySetting(key, arg1); });
    }
}

void QVOptionsDialog::syncDoubleSpinBox(QDoubleSpinBox *doubleSpinBox, const QString &key,
                                        bool defaults, bool makeConnection)
{
    auto val = qvApp->getSettingsManager().getDouble(key, defaults);
    doubleSpinBox->setValue(val);
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(doubleSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
                [this, key](double arg1) { modifySetting(key, arg1); });
    }
}

void QVOptionsDialog::syncShortcuts(bool defaults)
{
    qvApp->getShortcutManager().updateShortcuts();

    transientShortcuts.clear();
    const auto &shortcutsList = qvApp->getShortcutManager().getShortcutsList();
    ui->shortcutsTable->setRowCount(shortcutsList.length());

    for (int i = 0; i < shortcutsList.length(); i++) {
        const ShortcutManager::SShortcut &shortcut = shortcutsList.value(i);

        // Add shortcut to transient shortcut list
        if (defaults)
            transientShortcuts.append(shortcut.defaultShortcuts);
        else
            transientShortcuts.append(shortcut.shortcuts);

        // Add shortcut to table widget
        auto *nameItem = new QTableWidgetItem();
        nameItem->setText(shortcut.readableName);
        ui->shortcutsTable->setItem(i, 0, nameItem);

        auto *shortcutsItem = new QTableWidgetItem();
        shortcutsItem->setText(
                ShortcutManager::stringListToReadableString(transientShortcuts.value(i)));
        ui->shortcutsTable->setItem(i, 1, shortcutsItem);
    }
    updateShortcutsTable();
}

void QVOptionsDialog::updateShortcutsTable()
{
    for (int i = 0; i < transientShortcuts.length(); i++) {
        const QStringList &shortcuts = transientShortcuts.value(i);
        ui->shortcutsTable->item(i, 1)->setText(
                ShortcutManager::stringListToReadableString(shortcuts));
    }
    updateButtonBox();
}

void QVOptionsDialog::shortcutCellDoubleClicked(int row, int column)
{
    Q_UNUSED(column)
    auto getTransientShortcutCallback = [this](int index) {
        return transientShortcuts.value(index);
    };
    auto *shortcutDialog = new QVShortcutDialog(row, getTransientShortcutCallback, this);
    connect(shortcutDialog, &QVShortcutDialog::shortcutsListChanged, this,
            [this](int index, const QStringList &stringListShortcuts) {
                transientShortcuts.replace(index, stringListShortcuts);
                updateShortcutsTable();
            });
    shortcutDialog->open();
}

void QVOptionsDialog::buttonBoxClicked(QAbstractButton *button)
{
    auto role = ui->buttonBox->buttonRole(button);
    if (role == QDialogButtonBox::AcceptRole || role == QDialogButtonBox::ApplyRole) {
        saveSettings();
        if (role == QDialogButtonBox::ApplyRole)
            button->setEnabled(false);
    } else if (role == QDialogButtonBox::ResetRole) {
        syncSettings(true);
        syncShortcuts(true);
    }
}

void QVOptionsDialog::updateButtonBox()
{
    QPushButton *defaultsButton = ui->buttonBox->button(QDialogButtonBox::RestoreDefaults);
    QPushButton *applyButton = ui->buttonBox->button(QDialogButtonBox::Apply);
    defaultsButton->setEnabled(false);
    applyButton->setEnabled(false);

    // settings
    const QList<QString> settingKeys = transientSettings.keys();
    for (const auto &key : settingKeys) {
        const auto &transientValue = transientSettings.value(key);
        const auto &savedValue = qvApp->getSettingsManager().getSetting(key);
        const auto &defaultValue = qvApp->getSettingsManager().getSetting(key, true);

        if (transientValue != savedValue)
            applyButton->setEnabled(true);
        if (transientValue != defaultValue)
            defaultsButton->setEnabled(true);
    }

    // shortcuts
    const QList<ShortcutManager::SShortcut> &shortcutsList =
            qvApp->getShortcutManager().getShortcutsList();
    for (int i = 0; i < transientShortcuts.length(); i++) {
        const auto &transientValue = transientShortcuts.value(i);
        QStringList savedValue = shortcutsList.value(i).shortcuts;
        QStringList defaultValue = shortcutsList.value(i).defaultShortcuts;

        if (transientValue != savedValue)
            applyButton->setEnabled(true);
        if (transientValue != defaultValue)
            defaultsButton->setEnabled(true);
    }
}

void QVOptionsDialog::bgColorButtonClicked()
{

    auto *colorDialog = new QColorDialog(ui->bgColorButton->text(), this);
    colorDialog->setWindowModality(Qt::WindowModal);
    connect(colorDialog, &QDialog::accepted, colorDialog, [this, colorDialog] {
        auto selectedColor = colorDialog->currentColor();

        if (!selectedColor.isValid())
            return;

        modifySetting("bgcolor", selectedColor.name());
        ui->bgColorButton->setText(selectedColor.name());
        updateBgColorButton();
        colorDialog->deleteLater();
    });
    colorDialog->open();
}

void QVOptionsDialog::updateBgColorButton()
{
    QPixmap newPixmap = QPixmap(32, 32);
    newPixmap.fill(ui->bgColorButton->text());
    ui->bgColorButton->setIcon(QIcon(newPixmap));
}

void QVOptionsDialog::bgColorCheckboxStateChanged(int arg1)
{
    if (arg1 > 0)
        ui->bgColorButton->setEnabled(true);
    else
        ui->bgColorButton->setEnabled(false);

    updateBgColorButton();
}

void QVOptionsDialog::scalingCheckboxStateChanged(int arg1)
{
    if (arg1 > 0)
        ui->scalingTwoCheckbox->setEnabled(true);
    else
        ui->scalingTwoCheckbox->setEnabled(false);
}

void QVOptionsDialog::windowResizeComboBoxCurrentIndexChanged(int index)
{
    bool enableRelatedControls = index != 0;
    ui->minWindowResizeLabel->setEnabled(enableRelatedControls);
    ui->minWindowResizeSpinBox->setEnabled(enableRelatedControls);
    ui->maxWindowResizeLabel->setEnabled(enableRelatedControls);
    ui->maxWindowResizeSpinBox->setEnabled(enableRelatedControls);
}

void QVOptionsDialog::populateCategories(int selectedRow)
{
    selectedRow = qBound(0, selectedRow, 4);
    ui->categoryList->setFont(CuqTheme::pixelUiFont(12));
    ui->categoryList->clear();
    const QStringList entries = {
        QStringLiteral("01  窗口"),
        QStringLiteral("02  图像"),
        QStringLiteral("03  行为"),
        QStringLiteral("04  快捷键"),
        QStringLiteral("05  图片关联")
    };
    for (const QString &entry : entries) {
        auto *item = new QListWidgetItem(entry);
        item->setSizeHint(QSize(160, 36));
        ui->categoryList->addItem(item);
    }
    ui->categoryList->setCurrentRow(selectedRow);
}

void QVOptionsDialog::populateLanguages()
{
    ui->langComboBox->clear();

    ui->langComboBox->addItem(tr("System Language"), "system");

    // Put english at the top seperately because it has no file
    QLocale eng("en");
    ui->langComboBox->addItem("English (en)", "en");

    const auto entries = QDir(":/i18n/").entryList();
    for (auto entry : entries) {
        entry.remove(0, 6);
        entry.remove(entry.length() - 3, 3);
        QLocale locale(entry);

        const QString langString = locale.nativeLanguageName() + " (" + entry + ")";

        ui->langComboBox->addItem(langString, entry);
    }
}

void QVOptionsDialog::languageComboBoxCurrentIndexChanged(int index)
{
    Q_UNUSED(index)
    if (!languageRestartMessageShown) {
        QMessageBox::information(this, tr("Restart Required"),
                                 tr("You must restart qView to change the language."));
        languageRestartMessageShown = true;
    }
}

void QVOptionsDialog::scrollZoomsComboBoxCurrentIndexChanged(int index)
{
    const bool zoomScrollEnabled = index != 2;
    ui->fractionalZoomCheckbox->setEnabled(zoomScrollEnabled);
}
