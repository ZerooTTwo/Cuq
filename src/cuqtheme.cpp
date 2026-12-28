#include "cuqtheme.h"

#include <QApplication>
#include <QFontDatabase>
#include <QPainter>
#include <QPalette>
#include <QStyleFactory>
#include <QVector>

namespace
{
const char *glyphPattern(CuqTheme::Glyph glyph)
{
    using G = CuqTheme::Glyph;
    switch (glyph) {
    case G::Minimize:
        return "........."
               "........."
               "........."
               "........."
               "........."
               "........."
               "........."
               ".#######."
               ".........";
    case G::Maximize:
        return "#########"
               "#.......#"
               "#.......#"
               "#.......#"
               "#.......#"
               "#.......#"
               "#.......#"
               "#.......#"
               "#########";
    case G::Restore:
        return "..######."
               "..#....#."
               "..#....#."
               "###.##.#."
               "#..##..#."
               "#..#...#."
               "#...####."
               "#......#."
               "########.";
    case G::Close:
        return "#.......#"
               ".#.....#."
               "..#...#.."
               "...#.#..."
               "....#...."
               "...#.#..."
               "..#...#.."
               ".#.....#."
               "#.......#";
    case G::Previous:
        return "...#...#."
               "..##...#."
               ".###...#."
               "####...#."
               "####...#."
               "####...#."
               ".###...#."
               "..##...#."
               "...#...#.";
    case G::Next:
        return ".#...#..."
               ".#...##.."
               ".#...###."
               ".#...####"
               ".#...####"
               ".#...####"
               ".#...###."
               ".#...##.."
               ".#...#...";
    case G::ZoomIn:
        return "........."
        "....#...."
        "....#...."
        "..#####.."
        "....#...."
        "....#...."
        "........."
        "........."
        ".........";
    case G::ZoomOut:
        return "........."
               "........."
               "........."
               "..#####.."
               "........."
               "........."
               "........."
               "........."
               ".........";
    case G::Fit:
        return "###...###"
               "#.......#"
               "#.......#"
               "........."
               "........."
               "........."
               "#.......#"
               "#.......#"
               "###...###";
    case G::Rotate:
        return ".....###."
               "....#####"
               "...#..###"
               "..#......"
               "..#......"
               "..#......"
               "...#....#"
               "....####."
               ".....###.";
    case G::Info:
        return "....#...."
               "........."
               "...###..."
               "....#...."
               "....#...."
               "....#...."
               "....#...."
               "...###..."
               ".........";
    case G::Play:
        return "..#......"
               "..##....."
               "..###...."
               "..####..."
               "..#####.."
               "..####..."
               "..###...."
               "..##....."
               "..#......";
    case G::Pause:
        return "..##.##.."
               "..##.##.."
               "..##.##.."
               "..##.##.."
               "..##.##.."
               "..##.##.."
               "..##.##.."
               "..##.##.."
               "..##.##..";
    case G::Menu:
        return "........."
               "........."
               "........."
               "..#.#.#.."
               "..#.#.#.."
               "..#.#.#.."
               "........."
               "........."
               ".........";
    }
    return "";
}

QString themeQss()
{
    return QString::fromLatin1(R"QSS(
QWidget {
    color: #e7e3da;
    selection-background-color: #7a4d29;
    selection-color: #fff5e9;
}
QMainWindow, QDialog {
    background-color: #080808;
}
QMenuBar {
    background-color: #0b0b0a;
    color: #cfcac0;
    border-bottom: 1px solid #282520;
    padding: 2px 6px;
    font-family: "Cue Omni";
    font-size: 13px;
}
QMenuBar::item {
    background: transparent;
    padding: 6px 10px;
}
QMenuBar::item:selected {
    background-color: #1c1610;
    color: #ffb066;
}
QMenu {
    background-color: #0c0c0b;
    border: 1px solid #37322b;
    border-radius: 3px;
    padding: 6px;
    color: #dcd7cd;
    font-family: "Cue Omni";
    font-size: 13px;
}
QMenu::item {
    padding: 7px 28px 7px 14px;
    border-radius: 2px;
    background: transparent;
}
QMenu::item:selected {
    background-color: #261a10;
    color: #ffc58f;
}
QMenu::item:disabled {
    color: #5b5751;
}
QMenu::separator {
    height: 1px;
    background-color: #2a2621;
    margin: 6px 10px;
}
QMenu::indicator {
    width: 12px;
    height: 12px;
    margin-left: 6px;
}
QToolTip {
    background-color: #12100e;
    color: #f1ede4;
    border: 1px solid #544231;
    padding: 5px 8px;
    font-family: "Cue Readable";
    font-size: 12px;
}
QPushButton {
    background-color: #11110f;
    color: #ebe7df;
    border: 1px solid #39352f;
    border-radius: 3px;
    padding: 7px 14px;
    min-width: 70px;
    font-family: "Cue Omni";
    font-size: 13px;
}
QPushButton:hover {
    border-color: #ffb066;
    color: #ffc892;
    background-color: #1b140e;
}
QPushButton:pressed {
    background-color: #2b1e12;
}
QPushButton:disabled {
    color: #5c5852;
    border-color: #242220;
    background-color: #0c0c0b;
}
QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QPlainTextEdit, QTextEdit {
    background-color: #0d0d0c;
    color: #e9e5dd;
    border: 1px solid #34312d;
    border-radius: 2px;
    padding: 5px 7px;
    selection-background-color: #7a4f2c;
    selection-color: #fff5e9;
}
QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus,
QPlainTextEdit:focus, QTextEdit:focus {
    border-color: #ffb066;
}
QComboBox::drop-down {
    border: none;
    width: 24px;
}
QComboBox QAbstractItemView {
    background-color: #0e0e0d;
    color: #e3dfd6;
    border: 1px solid #34312d;
    selection-background-color: #2a1c11;
    selection-color: #ffc38c;
    outline: 0;
}
QCheckBox, QRadioButton {
    spacing: 8px;
    color: #dfdbd2;
}
QCheckBox::indicator, QRadioButton::indicator {
    width: 15px;
    height: 15px;
    border: 1px solid #4a443c;
    background-color: #0d0d0c;
    border-radius: 2px;
}
QCheckBox::indicator:hover, QRadioButton::indicator:hover {
    border-color: #ffb066;
}
QCheckBox::indicator:checked {
    background-color: #ffb066;
    border-color: #ffb066;
}
QRadioButton::indicator {
    border-radius: 8px;
}
QRadioButton::indicator:checked {
    background-color: #ffb066;
    border: 3px solid #17120e;
}
QAbstractItemView {
    background-color: #0c0c0b;
    alternate-background-color: #10100f;
    color: #e3dfd6;
    border: 1px solid #2c2925;
    border-radius: 2px;
    selection-background-color: #2a1c11;
    selection-color: #ffc38c;
    outline: 0;
}
QListView::item, QTreeView::item {
    padding: 4px;
}
QHeaderView::section {
    background-color: #12110f;
    color: #bfb9ae;
    border: 0;
    border-right: 1px solid #2c2925;
    border-bottom: 1px solid #2c2925;
    padding: 5px 8px;
    font-family: "Cue Readable";
}
QGroupBox {
    border: 1px solid #2c2925;
    border-radius: 3px;
    margin-top: 12px;
    padding-top: 10px;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 10px;
    padding: 0 5px;
    color: #ffb066;
    font-family: "Cue Omni";
    font-size: 12px;
}
QTabWidget::pane {
    border: 1px solid #2c2925;
    top: -1px;
    background-color: #080808;
}
QTabBar::tab {
    background-color: #0d0d0c;
    color: #938e85;
    border: 1px solid #262421;
    padding: 7px 14px;
    margin-right: 2px;
    font-family: "Cue Omni";
    font-size: 12px;
}
QTabBar::tab:selected {
    color: #ffb066;
    background-color: #17110c;
    border-color: #3d2d1e;
}
QScrollBar:vertical {
    background-color: #080808;
    width: 10px;
    margin: 0;
}
QScrollBar::handle:vertical {
    background-color: #3c3731;
    min-height: 24px;
    border-radius: 3px;
    margin: 2px;
}
QScrollBar::handle:vertical:hover {
    background-color: #ffb066;
}
QScrollBar:horizontal {
    background-color: #080808;
    height: 10px;
    margin: 0;
}
QScrollBar::handle:horizontal {
    background-color: #3c3731;
    min-width: 24px;
    border-radius: 3px;
    margin: 2px;
}
QScrollBar::handle:horizontal:hover {
    background-color: #ffb066;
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
    background-color: #2a2723;
}
QSlider::sub-page:horizontal {
    background-color: #8a5d36;
}
QSlider::handle:horizontal {
    width: 8px;
    height: 14px;
    margin: -6px 0;
    background-color: #ffb066;
    border-radius: 1px;
}
QToolButton {
    background-color: transparent;
    border: none;
    color: #d8d4cb;
    padding: 4px;
}
QToolButton:hover {
    color: #ffb066;
    background-color: #1b140e;
}
QStatusBar {
    background-color: #0b0b0a;
    color: #8c877e;
}
QProgressBar {
    background-color: #0c0c0b;
    border: 1px solid #34312d;
    border-radius: 2px;
    text-align: center;
    color: #e7e3da;
}
QProgressBar::chunk {
    background-color: #ffb066;
    border-radius: 1px;
}
)QSS");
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

    if (auto *fusion = QStyleFactory::create(QStringLiteral("Fusion")))
        application->setStyle(fusion);

    QPalette palette;
    palette.setColor(QPalette::Window, QColor(0x08, 0x08, 0x08));
    palette.setColor(QPalette::WindowText, QColor(0xe7, 0xe3, 0xda));
    palette.setColor(QPalette::Base, QColor(0x0c, 0x0c, 0x0b));
    palette.setColor(QPalette::AlternateBase, QColor(0x10, 0x10, 0x0f));
    palette.setColor(QPalette::ToolTipBase, QColor(0x12, 0x10, 0x0e));
    palette.setColor(QPalette::ToolTipText, QColor(0xf1, 0xed, 0xe4));
    palette.setColor(QPalette::Text, QColor(0xe7, 0xe3, 0xda));
    palette.setColor(QPalette::Button, QColor(0x11, 0x11, 0x0f));
    palette.setColor(QPalette::ButtonText, QColor(0xeb, 0xe7, 0xdf));
    palette.setColor(QPalette::BrightText, Qt::white);
    palette.setColor(QPalette::Highlight, QColor(0xff, 0xb0, 0x66));
    palette.setColor(QPalette::HighlightedText, QColor(0x17, 0x12, 0x0e));
    palette.setColor(QPalette::Link, QColor(0xff, 0xb0, 0x66));
    palette.setColor(QPalette::LinkVisited, QColor(0xd8, 0xa3, 0x75));
    palette.setColor(QPalette::PlaceholderText, QColor(0x70, 0x6b, 0x63));
    palette.setColor(QPalette::Light, QColor(0x2e, 0x2b, 0x27));
    palette.setColor(QPalette::Midlight, QColor(0x23, 0x21, 0x1e));
    palette.setColor(QPalette::Mid, QColor(0x1b, 0x1a, 0x18));
    palette.setColor(QPalette::Dark, QColor(0x06, 0x06, 0x06));
    palette.setColor(QPalette::Shadow, QColor(0x00, 0x00, 0x00));
    palette.setColor(QPalette::Disabled, QPalette::WindowText, QColor(0x5e, 0x5a, 0x54));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(0x5e, 0x5a, 0x54));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(0x5e, 0x5a, 0x54));
    palette.setColor(QPalette::Disabled, QPalette::Highlight, QColor(0x3b, 0x33, 0x2b));
    palette.setColor(QPalette::Disabled, QPalette::HighlightedText, QColor(0x8a, 0x81, 0x77));
    application->setPalette(palette);

    application->setFont(cleanFont(13));
    application->setStyleSheet(themeQss());
}

QFont pixelFont(int pixelSize)
{
    QFont font(QStringLiteral("Cue Omni"));
    font.setPixelSize(pixelSize);
    font.setStyleStrategy(QFont::NoAntialias);
    return font;
}

QFont readableFont(int pixelSize, bool bold)
{
    QFont font(QStringLiteral("Cue Readable"));
    font.setPixelSize(pixelSize);
    font.setBold(bold);
    return font;
}

QFont cleanFont(int pixelSize, bool bold)
{
    QFont font(QStringLiteral("Cue Clean"));
    font.setPixelSize(pixelSize);
    font.setBold(bold);
    return font;
}

void drawGlyph(QPainter &painter, const QRectF &rect, Glyph glyph, const QColor &color)
{
    const QByteArray pattern = QByteArray::fromRawData(glyphPattern(glyph), 81);
    const qreal cell = qMax<qreal>(1.0, qRound(qMin(rect.width(), rect.height()) / 9.0));
    const qreal side = cell * 9.0;
    const QPointF topLeft(qRound(rect.center().x() - side / 2.0),
                          qRound(rect.center().y() - side / 2.0));

    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    for (int y = 0; y < 9; ++y) {
        for (int x = 0; x < 9; ++x) {
            if (pattern.at(y * 9 + x) == '#')
                painter.drawRect(QRectF(topLeft.x() + x * cell, topLeft.y() + y * cell, cell, cell));
        }
    }
    painter.restore();
}
}
