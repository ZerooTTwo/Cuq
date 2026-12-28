#include "cuqtheme.h"

#include <QApplication>
#include <QFontDatabase>
#include <QPainter>
#include <QPainterPath>
#include <QPalette>
#include <QPolygonF>
#include <QStringList>
#include <QStyleFactory>

namespace
{
QString g_pixelUiFamily = QStringLiteral("Microsoft YaHei UI");

QStringList withFallbacks(const QString &family)
{
    return { family, QStringLiteral("Segoe UI"), QStringLiteral("Microsoft YaHei UI") };
}

QString themeQss()
{
    QString qss = QString::fromLatin1(R"QSS(
QWidget {
    color: #dedede;
    selection-background-color: #f2f2f2;
    selection-color: #000000;
}
QMainWindow, QDialog {
    background-color: #000000;
}
QMenuBar {
    background-color: #000000;
    color: #a8a8a8;
    border-bottom: 1px solid #1c1c1c;
    padding: 2px 6px;
    font-family: "Cue Clean";
    font-size: 12px;
}
QMenuBar::item {
    background: transparent;
    padding: 5px 10px;
    border-radius: 3px;
}
QMenuBar::item:selected {
    background-color: #181818;
    color: #ffffff;
}
QMenu {
    background-color: #0a0a0a;
    border: 1px solid #2a2a2a;
    border-radius: 4px;
    padding: 6px;
    color: #c8c8c8;
    font-family: "Cue Clean";
    font-size: 12px;
}
QMenu::item {
    padding: 7px 27px 7px 14px;
    border-radius: 3px;
    background: transparent;
}
QMenu::item:selected {
    background-color: #202020;
    color: #ffffff;
}
QMenu::item:disabled {
    color: #4e4e4e;
}
QMenu::separator {
    height: 1px;
    background-color: #232323;
    margin: 6px 10px;
}
QMenu::indicator {
    width: 12px;
    height: 12px;
    margin-left: 6px;
}
QToolTip {
    background-color: #111111;
    color: #f0f0f0;
    border: 1px solid #333333;
    padding: 5px 8px;
    font-family: "Cue Clean";
    font-size: 11px;
}
QPushButton {
    background-color: #080808;
    color: #e8e8e8;
    border: 1px solid #3b3b3b;
    border-radius: 0px;
    padding: 7px 13px;
    min-width: 66px;
    font-family: "__CUQ_PIXEL_UI__";
    font-size: 12px;
}
QPushButton:hover {
    border-color: #f2f2f2;
    color: #050505;
    background-color: #f2f2f2;
}
QPushButton:pressed {
    background-color: #bdbdbd;
    border-color: #bdbdbd;
    color: #050505;
}
QPushButton:disabled {
    color: #4b4b4b;
    border-color: #202020;
    background-color: #060606;
}
QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QPlainTextEdit, QTextEdit {
    background-color: #0a0a0a;
    color: #e8e8e8;
    border: 1px solid #282828;
    border-radius: 0px;
    padding: 5px 7px;
    selection-background-color: #f2f2f2;
    selection-color: #000000;
}
QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus,
QPlainTextEdit:focus, QTextEdit:focus {
    border-color: #9a9a9a;
}
QComboBox::drop-down {
    border: none;
    width: 22px;
}
QComboBox QAbstractItemView {
    background-color: #0e0e0e;
    color: #d8d8d8;
    border: 1px solid #2a2a2a;
    selection-background-color: #2a2a2a;
    selection-color: #ffffff;
    outline: 0;
}
QCheckBox, QRadioButton {
    spacing: 8px;
    color: #d0d0d0;
}
QCheckBox::indicator, QRadioButton::indicator {
    width: 15px;
    height: 15px;
    border: 1px solid #444444;
    background-color: #080808;
    border-radius: 0px;
}
QCheckBox::indicator:hover, QRadioButton::indicator:hover {
    border-color: #a0a0a0;
}
QCheckBox::indicator:checked {
    background-color: #f2f2f2;
    border-color: #f2f2f2;
}
QRadioButton::indicator {
    border-radius: 8px;
}
QRadioButton::indicator:checked {
    background-color: #f2f2f2;
    border: 4px solid #000000;
}
QAbstractItemView {
    background-color: #080808;
    alternate-background-color: #0b0b0b;
    color: #d8d8d8;
    border: 1px solid #242424;
    border-radius: 3px;
    selection-background-color: #262626;
    selection-color: #ffffff;
    outline: 0;
}
QListView::item, QTreeView::item {
    padding: 4px;
}
QHeaderView::section {
    background-color: #0b0b0b;
    color: #9b9b9b;
    border: 0;
    border-right: 1px solid #202020;
    border-bottom: 1px solid #202020;
    padding: 5px 8px;
    font-family: "Cue Clean";
}
QGroupBox {
    border: 1px solid #242424;
    border-radius: 4px;
    margin-top: 12px;
    padding-top: 10px;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 10px;
    padding: 0 5px;
    color: #a8a8a8;
    font-family: "Cue Clean";
    font-size: 11px;
}
QTabWidget::pane {
    border: 1px solid #242424;
    top: -1px;
    background-color: #000000;
}
QTabBar::tab {
    background-color: #060606;
    color: #8a8a8a;
    border: 1px solid #202020;
    padding: 7px 14px;
    margin-right: 2px;
    font-family: "Cue Clean";
    font-size: 12px;
}
QTabBar::tab:selected {
    color: #ffffff;
    background-color: #161616;
    border-color: #3a3a3a;
}
QScrollBar:vertical {
    background-color: #000000;
    width: 8px;
    margin: 0;
}
QScrollBar::handle:vertical {
    background-color: #303030;
    min-height: 24px;
    border-radius: 3px;
    margin: 2px;
}
QScrollBar::handle:vertical:hover {
    background-color: #7a7a7a;
}
QScrollBar:horizontal {
    background-color: #000000;
    height: 8px;
    margin: 0;
}
QScrollBar::handle:horizontal {
    background-color: #303030;
    min-width: 24px;
    border-radius: 3px;
    margin: 2px;
}
QScrollBar::handle:horizontal:hover {
    background-color: #7a7a7a;
}
QScrollBar::add-line, QScrollBar::sub-line {
    width: 0;
    height: 0;
    border: none;
    background: transparent;
}
QScrollBar::add-page, QScrollBar::sub-page {
    background: transparent;
}
QSlider::groove:horizontal {
    height: 2px;
    background-color: #2a2a2a;
}
QSlider::sub-page:horizontal {
    background-color: #8a8a8a;
}
QSlider::handle:horizontal {
    width: 10px;
    height: 10px;
    margin: -4px 0;
    background-color: #f2f2f2;
    border-radius: 5px;
}
QToolButton {
    background-color: transparent;
    border: 1px solid transparent;
    color: #d0d0d0;
    padding: 4px;
    border-radius: 0px;
}
QToolButton:hover {
    color: #050505;
    background-color: #f2f2f2;
    border-color: #f2f2f2;
}
QStatusBar {
    background-color: #000000;
    color: #888888;
}
QProgressBar {
    background-color: #080808;
    border: 1px solid #282828;
    border-radius: 3px;
    text-align: center;
    color: #e0e0e0;
}
QProgressBar::chunk {
    background-color: #f2f2f2;
    border-radius: 0px;
}
)QSS");
    return qss.replace(QStringLiteral("__CUQ_PIXEL_UI__"), g_pixelUiFamily);
}
}
}

namespace CuqTheme
{
void install(QApplication *application)
{
    QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/CueClean.ttf"));
    QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/CueReadable.ttf"));
    QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/CueOmni.ttf"));
    QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/MaterialIconsOutlined-Regular.otf"));
    const int pixelId = QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/FusionPixel10.ttf"));
    if (pixelId >= 0) {
        const QStringList families = QFontDatabase::applicationFontFamilies(pixelId);
        // The proportional archive ships several regional glyph sets. Accept both
        // spellings used by Fusion Pixel releases.
        bool foundChinese = false;
        for (const QString &family : families) {
            const QString normalized = QString(family).replace(QLatin1Char('-'), QLatin1Char('_'));
            if (normalized.contains(QStringLiteral("zh_hans"), Qt::CaseInsensitive)) {
                g_pixelUiFamily = family;
                foundChinese = true;
                break;
            }
        }
        if (!foundChinese && !families.isEmpty())
            g_pixelUiFamily = families.first();
    }

    if (auto *fusion = QStyleFactory::create(QStringLiteral("Fusion")))
        application->setStyle(fusion);

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(0x00, 0x00, 0x00));
    palette.setColor(QPalette::WindowText, QColor(0xde, 0xde, 0xde));
    palette.setColor(QPalette::Base, QColor(0x08, 0x08, 0x08));
    palette.setColor(QPalette::AlternateBase, QColor(0x0d, 0x0d, 0x0d));
    palette.setColor(QPalette::ToolTipBase, QColor(0x10, 0x10, 0x10));
    palette.setColor(QPalette::ToolTipText, QColor(0xf0, 0xf0, 0xf0));
    palette.setColor(QPalette::Text, QColor(0xde, 0xde, 0xde));
    palette.setColor(QPalette::Button, QColor(0x0a, 0x0a, 0x0a));
    palette.setColor(QPalette::ButtonText, QColor(0xde, 0xde, 0xde));
    palette.setColor(QPalette::BrightText, Qt::white);
    palette.setColor(QPalette::Highlight, QColor(0xf2, 0xf2, 0xf2));
    palette.setColor(QPalette::HighlightedText, QColor(0x00, 0x00, 0x00));
    palette.setColor(QPalette::Link, QColor(0xcf, 0xcf, 0xcf));
    palette.setColor(QPalette::LinkVisited, QColor(0x9a, 0x9a, 0x9a));
    palette.setColor(QPalette::PlaceholderText, QColor(0x66, 0x66, 0x66));
    palette.setColor(QPalette::Light, QColor(0x3a, 0x3a, 0x3a));
    palette.setColor(QPalette::Midlight, QColor(0x2a, 0x2a, 0x2a));
    palette.setColor(QPalette::Mid, QColor(0x1c, 0x1c, 0x1c));
    palette.setColor(QPalette::Dark, QColor(0x00, 0x00, 0x00));
    palette.setColor(QPalette::Shadow, QColor(0x00, 0x00, 0x00));
    palette.setColor(QPalette::Disabled, QPalette::WindowText, QColor(0x55, 0x55, 0x55));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(0x55, 0x55, 0x55));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(0x55, 0x55, 0x55));
    palette.setColor(QPalette::Disabled, QPalette::Highlight, QColor(0x35, 0x35, 0x35));
    palette.setColor(QPalette::Disabled, QPalette::HighlightedText, QColor(0x8a, 0x8a, 0x8a));
    application->setPalette(palette);

    application->setFont(cleanFont(13));
    application->setStyleSheet(themeQss());
}

QFont pixelFont(int pixelSize)
{
    QFont font;
    font.setFamilies(withFallbacks(QStringLiteral("Cue Omni")));
    font.setPixelSize(pixelSize);
    font.setStyleStrategy(QFont::NoAntialias);
    return font;
}

QFont pixelUiFont(int pixelSize, bool bold)
{
    QFont font;
    font.setFamilies({ g_pixelUiFamily, QStringLiteral("Microsoft YaHei UI"),
                       QStringLiteral("Cue Clean"), QStringLiteral("Segoe UI") });
    font.setPixelSize(pixelSize);
    font.setBold(bold);
    font.setStyleStrategy(QFont::NoAntialias);
    font.setHintingPreference(QFont::PreferFullHinting);
    return font;
}

QString pixelUiFamily()
{
    return g_pixelUiFamily;
}

QFont readableFont(int pixelSize, bool bold)
{
    QFont font;
    font.setFamilies(withFallbacks(QStringLiteral("Cue Readable")));
    font.setPixelSize(pixelSize);
    font.setBold(bold);
    return font;
}

QFont cleanFont(int pixelSize, bool bold)
{
    QFont font;
    font.setFamilies(withFallbacks(QStringLiteral("Cue Clean")));
    font.setPixelSize(pixelSize);
    font.setBold(bold);
    return font;
}

void drawGlyph(QPainter &painter, const QRectF &rect, Glyph glyph, const QColor &color)
{
    // These matrices are copied from tinypeep/cue (src/icons.json and
    // src/ui/action_icons.inc, GPL-3.0-or-later). Keeping the original bitmaps
    // instead of redrawing them as vectors preserves Cue's 5px and 7px pixel geometry.
    struct PixelBitmap
    {
        int width;
        int height;
        const char *bits;
    };

    PixelBitmap bitmap{};
    switch (glyph) {
    case Glyph::Minimize:
        bitmap = { 5, 1, "#####" };
        break;
    case Glyph::Maximize:
        bitmap = { 5, 5, "#####" "#...#" "#...#" "#...#" "#####" };
        break;
    case Glyph::Restore:
        bitmap = { 6, 6, "..####" "..#..#" "####.#" "#..###" "#..#.." "####.." };
        break;
    case Glyph::Close:
        bitmap = { 3, 3, "#.#" ".#." "#.#" };
        break;
    case Glyph::Previous:
        bitmap = { 5, 5, "#...#" "#..##" "#.###" "#..##" "#...#" };
        break;
    case Glyph::Next:
        bitmap = { 5, 5, "#...#" "##..#" "###.#" "##..#" "#...#" };
        break;
    case Glyph::ZoomOut:
        bitmap = { 5, 5, "....." "....." "#####" "....." "....." };
        break;
    case Glyph::ZoomIn:
        bitmap = { 5, 5, "..#.." "..#.." "#####" "..#.." "..#.." };
        break;
    case Glyph::Fit:
        bitmap = { 7, 7, "###.###" "#.....#" "#.....#" "......." "#.....#" "#.....#" "###.###" };
        break;
    case Glyph::Rotate:
        bitmap = { 7, 7, "#.###.." "##...#." "###...#" "......#" "#.....#" ".#...#." "..###.." };
        break;
    case Glyph::Info:
        bitmap = { 8, 18,
                   "..####.." "..####.." "..####.." "..####.." "........" "........"
                   "######.." "######.." "..####.." "..####.." "..####.." "..####.."
                   "..####.." "..####.." "..####.." "..####.." "########" "########" };
        break;
    case Glyph::Play:
        bitmap = { 7, 7, "#......" "###...." "#####.." "#######" "#####.." "###...." "#......" };
        break;
    case Glyph::Pause:
        bitmap = { 7, 7, "##...##" "##...##" "##...##" "##...##" "##...##" "##...##" "##...##" };
        break;
    case Glyph::Menu:
        bitmap = { 5, 1, "#.#.#" };
        break;
    case Glyph::Settings:
        bitmap = { 7, 7, "...#..." ".#####." ".#...#." "###.###" ".#...#." ".#####." "...#..." };
        break;
    case Glyph::OpenFile:
        bitmap = { 22, 15,
                   "#########............." "#########............."
                   "##......##############" "##......##############"
                   "##..................##" "##..................##"
                   "##..................##" "##..................##"
                   "##..................##" "##..................##"
                   "##..................##" "##..................##"
                   "##..................##"
                   "######################" "######################" };
        break;
    }

    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, false);

    // Scale whole art pixels, never individual bars. Cue uses 1.25*s cells; the
    // integer choices below give the same crisp weights at this UI's scale.
    int cell = 2;
    if (bitmap.width == 8)
        cell = 1;
    else if (bitmap.width >= 20)
        cell = 2;
    else if (bitmap.width <= 3)
        cell = 4;
    else if (bitmap.height == 1)
        cell = 3;

    const int width = bitmap.width * cell;
    const int height = bitmap.height * cell;
    const int originX = qRound(rect.center().x() - width / 2.0);
    const int originY = qRound(rect.center().y() - height / 2.0);
    for (int y = 0; y < bitmap.height; ++y) {
        for (int x = 0; x < bitmap.width; ++x) {
            if (bitmap.bits[y * bitmap.width + x] == '#')
                painter.fillRect(originX + x * cell, originY + y * cell, cell, cell, color);
        }
    }
    painter.restore();
}
