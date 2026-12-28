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
    m_titleBar->setBadge(QStringLiteral("CUQ / 1.0"));
    m_titleBar->setGeometry(0, 0, width(), CuqTheme::TitleBarHeight);
    m_titleBar->raise();

    // Editorially framed pages: every category gets a quiet amber kicker, a clean
    // display title and a pixel-style description above the original qView controls.
    struct PageCopy
    {
        const char *kicker;
        const char *title;
        const char *description;
    };
    const QList<PageCopy> copy = {
        { "01 / WINDOW", "shape the frame.", "window chrome, sizing and colour." },
        { "02 / IMAGE", "see every detail.", "scaling, zoom, background and animation." },
        { "03 / BEHAVIOUR", "make it yours.", "folders, slideshows and local history." },
        { "04 / SHORTCUTS", "keys at your fingertips.", "double-click a binding to change it." }
    };
    for (int i = ui->stackedWidget->count() - 1; i >= 0; --i) {
        QWidget *page = ui->stackedWidget->widget(i);
        ui->stackedWidget->removeWidget(page);
        auto *shell = new QWidget(ui->stackedWidget);
        shell->setObjectName("cuqSettingsCard");
        shell->setAttribute(Qt::WA_StyledBackground, true);
        auto *shellLayout = new QVBoxLayout(shell);
        shellLayout->setContentsMargins(28, 21, 24, 14);
        shellLayout->setSpacing(0);

        auto *kicker = new QLabel(tr(copy.value(i).kicker), shell);
        kicker->setObjectName("cuqPageKicker");
        kicker->setFont(CuqTheme::pixelFont(10));
        shellLayout->addWidget(kicker);
        shellLayout->addSpacing(8);

        auto *title = new QLabel(tr(copy.value(i).title), shell);
        title->setObjectName("cuqPageTitle");
        title->setFont(CuqTheme::cleanFont(24, true));
        title->setWordWrap(true);
        shellLayout->addWidget(title);
        shellLayout->addSpacing(5);

        auto *description = new QLabel(tr(copy.value(i).description), shell);
        description->setObjectName("cuqPageDescription");
        description->setFont(CuqTheme::readableFont(12));
        description->setWordWrap(true);
        shellLayout->addWidget(description);
        shellLayout->addSpacing(16);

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
    sidebar->setFixedWidth(186);
    auto *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(2, 15, 0, 10);
    sideLayout->setSpacing(0);
    auto *sideKicker = new QLabel(tr("CONFIGURE / CUQ 1.0"), sidebar);
    sideKicker->setObjectName("cuqSideKicker");
    sideKicker->setFont(CuqTheme::pixelFont(10));
    sideLayout->addWidget(sideKicker);
    sideLayout->addSpacing(10);
    auto *sideTitle = new QLabel(tr("settings."), sidebar);
    sideTitle->setObjectName("cuqSideTitle");
    sideTitle->setFont(CuqTheme::pixelFont(31));
    sideLayout->addWidget(sideTitle);
    sideLayout->addSpacing(24);
    ui->categoryList->setParent(sidebar);
    ui->categoryList->setFixedWidth(186);
    ui->categoryList->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->categoryList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    sideLayout->addWidget(ui->categoryList);
    sideLayout->addStretch(1);
    auto *localHead = new QLabel(tr("LOCAL FIRST"), sidebar);
    localHead->setObjectName("cuqSideLocal");
    localHead->setFont(CuqTheme::pixelFont(9));
    sideLayout->addWidget(localHead);
    sideLayout->addSpacing(7);
    auto *localBody = new QLabel(tr("everything is stored\non this device."), sidebar);
    localBody->setObjectName("cuqSideNote");
    localBody->setFont(CuqTheme::readableFont(11));
    sideLayout->addWidget(localBody);
    ui->horizontalLayout->insertWidget(0, sidebar, 0);
    ui->horizontalLayout->setStretch(0, 0);
    ui->horizontalLayout->setStretch(1, 1);
    ui->horizontalLayout->setSpacing(22);

    ui->verticalLayout->setContentsMargins(30, CuqTheme::TitleBarHeight + 14, 30, 18);
    ui->verticalLayout->setSpacing(14);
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
    background-color: #060606;
    color: #d9d4cb;
}
QDialog#QVOptionsDialog QLabel {
    background: transparent;
    color: #928c82;
    font-family: 'Cue Readable';
    font-size: 12px;
}
QDialog#QVOptionsDialog QLabel#cuqPageKicker {
    color: #ffb066;
    font-family: 'Cue Omni';
    font-size: 10px;
}
QDialog#QVOptionsDialog QLabel#cuqPageTitle {
    color: #f4f2ea;
    font-family: 'Cue Clean';
    font-size: 24px;
    font-weight: 600;
}
QDialog#QVOptionsDialog QLabel#cuqPageDescription {
    color: #79746b;
    font-family: 'Cue Readable';
    font-size: 12px;
}
QDialog#QVOptionsDialog QWidget#cuqSettingsCard {
    background-color: #0c0c0b;
    border: 1px solid #24211d;
    border-radius: 10px;
}
QDialog#QVOptionsDialog QLabel#cuqSideKicker {
    color: #ffb066;
    font-family: 'Cue Omni';
    font-size: 10px;
}
QDialog#QVOptionsDialog QLabel#cuqSideTitle {
    color: #f4f2ea;
    font-family: 'Cue Omni';
    font-size: 31px;
}
QDialog#QVOptionsDialog QLabel#cuqSideLocal {
    color: #69645c;
    font-family: 'Cue Omni';
    font-size: 9px;
}
QDialog#QVOptionsDialog QLabel#cuqSideNote {
    color: #5f5a52;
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
    color: #8b857b;
    background: transparent;
    border: none;
    border-left: 2px solid transparent;
    border-radius: 3px;
    padding: 9px 9px;
    margin-bottom: 4px;
}
QDialog#QVOptionsDialog QListWidget#categoryList::item:hover {
    color: #d9d4cb;
    background-color: #11100e;
}
QDialog#QVOptionsDialog QListWidget#categoryList::item:selected {
    color: #ffbd83;
    background-color: #1a140e;
    border-left: 2px solid #ffb066;
}
QDialog#QVOptionsDialog QComboBox,
QDialog#QVOptionsDialog QSpinBox,
QDialog#QVOptionsDialog QDoubleSpinBox,
QDialog#QVOptionsDialog QLineEdit {
    min-height: 20px;
    padding: 5px 9px;
    color: #e4dfd6;
    background-color: #11100f;
    border: 1px solid #2c2823;
    border-radius: 4px;
    selection-background-color: #5a4029;
    selection-color: #fff5ea;
    font-family: 'Cue Readable';
    font-size: 12px;
}
QDialog#QVOptionsDialog QComboBox:hover,
QDialog#QVOptionsDialog QSpinBox:hover,
QDialog#QVOptionsDialog QDoubleSpinBox:hover,
QDialog#QVOptionsDialog QLineEdit:hover {
    border-color: #443c33;
}
QDialog#QVOptionsDialog QComboBox:focus,
QDialog#QVOptionsDialog QSpinBox:focus,
QDialog#QVOptionsDialog QDoubleSpinBox:focus,
QDialog#QVOptionsDialog QLineEdit:focus {
    border-color: #b77a46;
}
QDialog#QVOptionsDialog QComboBox:disabled,
QDialog#QVOptionsDialog QSpinBox:disabled,
QDialog#QVOptionsDialog QDoubleSpinBox:disabled,
QDialog#QVOptionsDialog QLineEdit:disabled {
    color: #504c46;
    background-color: #0b0b0a;
    border-color: #1b1916;
}
QDialog#QVOptionsDialog QComboBox::drop-down {
    subcontrol-origin: padding;
    subcontrol-position: top right;
    width: 26px;
    border-left: 1px solid #26221e;
}
QDialog#QVOptionsDialog QComboBox QAbstractItemView {
    color: #e4dfd6;
    background-color: #11100f;
    border: 1px solid #3a332b;
    outline: 0;
    selection-background-color: #2a1c10;
    selection-color: #ffbd83;
}
QDialog#QVOptionsDialog QCheckBox,
QDialog#QVOptionsDialog QRadioButton {
    color: #d8d3ca;
    background: transparent;
    spacing: 8px;
    font-family: 'Cue Readable';
    font-size: 12px;
}
QDialog#QVOptionsDialog QCheckBox:disabled,
QDialog#QVOptionsDialog QRadioButton:disabled {
    color: #5a554e;
}
QDialog#QVOptionsDialog QCheckBox::indicator,
QDialog#QVOptionsDialog QRadioButton::indicator {
    width: 14px;
    height: 14px;
    background-color: #0d0c0b;
    border: 1px solid #4b443b;
}
QDialog#QVOptionsDialog QCheckBox::indicator {
    border-radius: 2px;
}
QDialog#QVOptionsDialog QRadioButton::indicator {
    border-radius: 7px;
}
QDialog#QVOptionsDialog QCheckBox::indicator:hover,
QDialog#QVOptionsDialog QRadioButton::indicator:hover {
    border-color: #a56e3e;
}
QDialog#QVOptionsDialog QCheckBox::indicator:checked,
QDialog#QVOptionsDialog QRadioButton::indicator:checked {
    background-color: #ffb066;
    border-color: #ffb066;
}
QDialog#QVOptionsDialog QCheckBox::indicator:disabled,
QDialog#QVOptionsDialog QRadioButton::indicator:disabled {
    background-color: #0a0a09;
    border-color: #25221e;
}
QDialog#QVOptionsDialog QPushButton {
    padding: 6px 12px;
    color: #d8d2c8;
    background-color: #11100e;
    border: 1px solid #2f2a24;
    border-radius: 4px;
    font-family: 'Cue Readable';
    font-size: 12px;
}
QDialog#QVOptionsDialog QPushButton:hover {
    color: #f4f2ea;
    border-color: #594737;
    background-color: #18130e;
}
QDialog#QVOptionsDialog QPushButton:disabled {
    color: #4d4943;
    border-color: #1e1c19;
    background-color: #0c0c0b;
}
QDialog#QVOptionsDialog QTableWidget {
    color: #d8d3ca;
    background-color: #0e0d0c;
    alternate-background-color: #100f0e;
    border: 1px solid #26221e;
    border-radius: 4px;
    gridline-color: #1c1916;
    outline: 0;
    font-family: 'Cue Readable';
    font-size: 12px;
}
QDialog#QVOptionsDialog QTableWidget::item {
    padding: 4px 8px;
}
QDialog#QVOptionsDialog QTableWidget::item:selected {
    color: #ffd4ae;
    background-color: #2a1c10;
}
QDialog#QVOptionsDialog QHeaderView::section {
    color: #928c82;
    background-color: #0b0b0a;
    border: none;
    border-bottom: 1px solid #26221e;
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
    background: #3a342d;
    border-radius: 3px;
    min-height: 28px;
}
QDialog#QVOptionsDialog QScrollBar::handle:vertical:hover {
    background: #6b5844;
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
    min-width: 94px;
    padding: 9px 17px;
    color: #c9c3b9;
    background-color: #0f0e0d;
    border: 1px solid #35302a;
    border-radius: 4px;
    font-family: 'Cue Omni';
    font-size: 12px;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton:hover:enabled {
    color: #ffd2aa;
    border-color: #7e5939;
    background-color: #1c140d;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqReset {
    margin-left: 8px;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqApply:enabled {
    color: #ffb066;
    border-color: #9e693a;
    background-color: #1b130d;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqSave:enabled {
    color: #17100b;
    background-color: #ffb066;
    border-color: #ffb066;
}
QDialog#QVOptionsDialog QDialogButtonBox QPushButton#cuqSave:hover {
    background-color: #ffc48d;
    border-color: #ffc48d;
}
)QSS"));
}

void QVOptionsDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), CuqTheme::background());

    QRadialGradient bloom(QPointF(width() * 0.76, 80.0), width() * 0.74);
    bloom.setColorAt(0.0, QColor(255, 176, 102, 24));
    bloom.setColorAt(0.42, QColor(255, 176, 102, 8));
    bloom.setColorAt(1.0, QColor(255, 176, 102, 0));
    painter.fillRect(rect(), bloom);

    painter.setPen(QColor(255, 255, 255, 12));
    for (int y = 66; y < height(); y += 24) {
        for (int x = 20; x < width(); x += 24)
            painter.drawPoint(x, y);
    }

    painter.setPen(QPen(QColor("#292520"), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5));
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
    ui->categoryList->setFont(CuqTheme::pixelFont(13));
    ui->categoryList->clear();
    const QStringList entries = {
        tr("01  window"),
        tr("02  image"),
        tr("03  behaviour"),
        tr("04  shortcuts")
    };
    for (const QString &entry : entries) {
        auto *item = new QListWidgetItem(entry);
        item->setSizeHint(QSize(176, 42));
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
