#include "qvoptionsdialog.h"
#include "ui_qvoptionsdialog.h"
#include "qvapplication.h"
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

    languageRestartMessageShown = false;

    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setWindowTitle(tr("Settings"));
    setObjectName("QVOptionsDialog");

    resize(840, 590);
    setMinimumSize(840, 590);
    setMaximumSize(840, 590);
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
    m_titleBar->setSubtitle(tr("settings"));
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
        { "01 / WINDOW", "window", "frame, size and background." },
        { "02 / IMAGE", "image", "scaling, zoom, colour and motion." },
        { "03 / BEHAVIOUR", "behaviour", "folders, slideshows and local history." },
        { "04 / SHORTCUTS", "shortcuts", "double-click a binding to change it." }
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
        kicker->setFont(CuqTheme::pixelFont(8));
        shellLayout->addWidget(kicker);
        shellLayout->addSpacing(7);

        auto *title = new QLabel(tr(copy.value(i).title), shell);
        title->setObjectName("cuqPageTitle");
        title->setFont(CuqTheme::cleanFont(18, true));
        title->setWordWrap(true);
        shellLayout->addWidget(title);
        shellLayout->addSpacing(5);

        auto *description = new QLabel(tr(copy.value(i).description), shell);
        description->setObjectName("cuqPageDescription");
        description->setFont(CuqTheme::cleanFont(11));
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
    auto *sideKicker = new QLabel(QStringLiteral("SETTINGS"), sidebar);
    sideKicker->setObjectName("cuqSideKicker");
    sideKicker->setFont(CuqTheme::pixelFont(8));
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
    auto *localHead = new QLabel(QStringLiteral("LOCAL / OFFLINE"), sidebar);
    localHead->setObjectName("cuqSideLocal");
    localHead->setFont(CuqTheme::pixelFont(8));
    sideLayout->addWidget(localHead);
    sideLayout->addSpacing(7);
    auto *localBody = new QLabel(tr("stored on this device."), sidebar);
    localBody->setObjectName("cuqSideNote");
    localBody->setFont(CuqTheme::cleanFont(10));
    sideLayout->addWidget(localBody);
    ui->horizontalLayout->insertWidget(0, sidebar, 0);
    ui->horizontalLayout->setStretch(0, 0);
    ui->horizontalLayout->setStretch(1, 1);
    ui->horizontalLayout->setSpacing(20);

    ui->verticalLayout->setContentsMargins(26, CuqTheme::TitleBarHeight + 12, 26, 16);
    ui->verticalLayout->setSpacing(12);
    ui->buttonBox->setContentsMargins(0, 0, 0, 0);

    if (auto *button = ui->buttonBox->button(QDialogButtonBox::RestoreDefaults)) {
        button->setText(tr("restore defaults"));
        button->setObjectName("cuqReset");
    }
    if (auto *button = ui->buttonBox->button(QDialogButtonBox::Apply)) {
        button->setText(tr("apply"));
        button->setObjectName("cuqApply");
    }
    if (auto *button = ui->buttonBox->button(QDialogButtonBox::Cancel)) {
        button->setText(tr("cancel"));
        button->setObjectName("cuqCancel");
    }
    if (auto *button = ui->buttonBox->button(QDialogButtonBox::Ok)) {
        button->setText(tr("save"));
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
    font-family: 'Cue Readable';
    font-size: 12px;
}
QDialog#QVOptionsDialog QLabel#cuqPageKicker {
    color: #858585;
    font-family: 'Cue Omni';
    font-size: 8px;
}
QDialog#QVOptionsDialog QLabel#cuqPageTitle {
    color: #f2f2f2;
    font-family: 'Cue Clean';
    font-size: 18px;
    font-weight: 600;
}
QDialog#QVOptionsDialog QLabel#cuqPageDescription {
    color: #747474;
    font-family: 'Cue Clean';
    font-size: 11px;
}
QDialog#QVOptionsDialog QWidget#cuqSettingsCard {
    background-color: #050505;
    border: 1px solid #1e1e1e;
    border-radius: 8px;
}
QDialog#QVOptionsDialog QLabel#cuqSideKicker {
    color: #777777;
    font-family: 'Cue Omni';
    font-size: 8px;
}
QDialog#QVOptionsDialog QLabel#cuqSideTitle {
    color: #f2f2f2;
    font-family: 'Cue Omni';
    font-size: 22px;
}
QDialog#QVOptionsDialog QLabel#cuqSideLocal {
    color: #646464;
    font-family: 'Cue Omni';
    font-size: 9px;
}
QDialog#QVOptionsDialog QLabel#cuqSideNote {
    color: #5a5a5a;
    font-family: 'Cue Readable';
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
    border-radius: 3px;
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
    border-radius: 4px;
    selection-background-color: #444444;
    selection-color: #f2f2f2;
    font-family: 'Cue Readable';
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
    font-family: 'Cue Readable';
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
    border-radius: 2px;
}
QDialog#QVOptionsDialog QRadioButton::indicator {
    border-radius: 7px;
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
    background-color: #101010;
    border: 1px solid #2b2b2b;
    border-radius: 4px;
    font-family: 'Cue Readable';
    font-size: 12px;
}
QDialog#QVOptionsDialog QPushButton:hover {
    color: #f2f2f2;
    border-color: #4a4a4a;
    background-color: #141414;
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
    border-radius: 4px;
    gridline-color: #191919;
    outline: 0;
    font-family: 'Cue Readable';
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
    font-family: 'Cue Omni';
    font-size: 10px;
}
QDialog#QVOptionsDialog QScrollBar:vertical {
    background: transparent;
    width: 6px;
    margin: 0;
}
QDialog#QVOptionsDialog QScrollBar::handle:vertical {
    background: #353535;
    border-radius: 3px;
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
    color: #c4c4c4;
    background-color: #0e0e0e;
    border: 1px solid #313131;
    border-radius: 4px;
    font-family: 'Cue Clean';
    font-size: 11px;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton:hover:enabled {
    color: #f2f2f2;
    border-color: #5f5f5f;
    background-color: #151515;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqReset {
    margin-left: 8px;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqApply:enabled {
    color: #f2f2f2;
    border-color: #717171;
    background-color: #141414;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqSave:enabled {
    color: #050505;
    background-color: #f2f2f2;
    border-color: #f2f2f2;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqSave:hover {
    background-color: #f2f2f2;
    border-color: #f2f2f2;
}
)QSS"));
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
    selectedRow = qBound(0, selectedRow, 3);
    ui->categoryList->setFont(CuqTheme::cleanFont(12));
    ui->categoryList->clear();
    const QStringList entries = {
        tr("01  window"),
        tr("02  image"),
        tr("03  behaviour"),
        tr("04  shortcuts")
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
