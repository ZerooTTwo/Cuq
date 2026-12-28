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
QStringList withFallbacks(const QString &family)
{
    return { family, QStringLiteral("Segoe UI"), QStringLiteral("Microsoft YaHei UI") };
}

QString themeQss()
{
    return QString::fromLatin1(R"QSS(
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
    background-color: #0a0a0a;
    color: #dedede;
    border: 1px solid #2b2b2b;
    border-radius: 4px;
    padding: 6px 13px;
    min-width: 64px;
    font-family: "Cue Clean";
    font-size: 12px;
}
QPushButton:hover {
    border-color: #707070;
    color: #ffffff;
    background-color: #151515;
}
QPushButton:pressed {
    background-color: #242424;
}
QPushButton:disabled {
    color: #4b4b4b;
    border-color: #1d1d1d;
    background-color: #050505;
}
QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QPlainTextEdit, QTextEdit {
    background-color: #0a0a0a;
    color: #e8e8e8;
    border: 1px solid #282828;
    border-radius: 4px;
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
    border-radius: 3px;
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
    border: none;
    color: #d0d0d0;
    padding: 4px;
}
QToolButton:hover {
    color: #ffffff;
    background-color: #161616;
    border-radius: 3px;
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
    border-radius: 2px;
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
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, true);
    const qreal side = qMin<qreal>(18.0, qMin(rect.width(), rect.height()) * 0.58);
    const QPointF c = rect.center();
    const qreal l = c.x() - side / 2.0;
    const qreal r = c.x() + side / 2.0;
    const qreal t = c.y() - side / 2.0;
    const qreal b = c.y() + side / 2.0;
    const qreal corner = side * 0.23;

    QPen pen(color, qMax<qreal>(1.25, side * 0.085), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);

    switch (glyph) {
    case Glyph::Minimize:
        painter.drawLine(QPointF(l + side * 0.12, c.y() + side * 0.30),
                         QPointF(r - side * 0.12, c.y() + side * 0.30));
        break;
    case Glyph::Maximize:
        painter.drawRoundedRect(QRectF(c.x() - side * 0.34, c.y() - side * 0.34,
                                       side * 0.68, side * 0.68), 1.2, 1.2);
        break;
    case Glyph::Restore:
        painter.drawRoundedRect(QRectF(c.x() - side * 0.22, c.y() - side * 0.22,
                                       side * 0.56, side * 0.56), 1.1, 1.1);
        painter.drawLine(QPointF(c.x() - side * 0.06, t + side * 0.12),
                         QPointF(c.x() + side * 0.34, t + side * 0.12));
        painter.drawLine(QPointF(c.x() - side * 0.34, c.y() - side * 0.06),
                         QPointF(c.x() - side * 0.34, c.y() + side * 0.34));
        break;
    case Glyph::Close:
        painter.drawLine(QPointF(l + side * 0.16, t + side * 0.16),
                         QPointF(r - side * 0.16, b - side * 0.16));
        painter.drawLine(QPointF(r - side * 0.16, t + side * 0.16),
                         QPointF(l + side * 0.16, b - side * 0.16));
        break;
    case Glyph::Previous: {
        painter.drawLine(QPointF(l + side * 0.15, t + side * 0.17),
                         QPointF(l + side * 0.15, b - side * 0.17));
        QPainterPath path;
        path.moveTo(r - side * 0.14, t + side * 0.17);
        path.lineTo(l + side * 0.26, c.y());
        path.lineTo(r - side * 0.14, b - side * 0.17);
        painter.drawPath(path);
        break;
    }
    case Glyph::Next: {
        painter.drawLine(QPointF(r - side * 0.15, t + side * 0.17),
                         QPointF(r - side * 0.15, b - side * 0.17));
        QPainterPath path;
        path.moveTo(l + side * 0.14, t + side * 0.17);
        path.lineTo(r - side * 0.26, c.y());
        path.lineTo(l + side * 0.14, b - side * 0.17);
        painter.drawPath(path);
        break;
    }
    case Glyph::ZoomIn:
        painter.drawLine(QPointF(l + side * 0.17, c.y()), QPointF(r - side * 0.17, c.y()));
        painter.drawLine(QPointF(c.x(), t + side * 0.17), QPointF(c.x(), b - side * 0.17));
        break;
    case Glyph::ZoomOut:
        painter.drawLine(QPointF(l + side * 0.17, c.y()), QPointF(r - side * 0.17, c.y()));
        break;
    case Glyph::Fit: {
        const qreal inset = side * 0.13;
        const qreal left = l + inset, right = r - inset, top = t + inset, bottom = b - inset;
        const qreal len = side * 0.24;
        painter.drawLine(QPointF(left, top + len), QPointF(left, top));
        painter.drawLine(QPointF(left, top), QPointF(left + len, top));
        painter.drawLine(QPointF(right - len, top), QPointF(right, top));
        painter.drawLine(QPointF(right, top), QPointF(right, top + len));
        painter.drawLine(QPointF(left, bottom - len), QPointF(left, bottom));
        painter.drawLine(QPointF(left, bottom), QPointF(left + len, bottom));
        painter.drawLine(QPointF(right - len, bottom), QPointF(right, bottom));
        painter.drawLine(QPointF(right, bottom), QPointF(right, bottom - len));
        break;
    }
    case Glyph::Rotate: {
        const QRectF circle(c.x() - side * 0.34, c.y() - side * 0.34,
                            side * 0.68, side * 0.68);
        painter.drawArc(circle, 55 * 16, 285 * 16);
        const QPointF tip(r - side * 0.04, c.y() - side * 0.36);
        painter.drawLine(tip, QPointF(tip.x() - side * 0.22, tip.y() - side * 0.01));
        painter.drawLine(tip, QPointF(tip.x() + side * 0.01, tip.y() + side * 0.22));
        break;
    }
    case Glyph::Info:
        painter.drawEllipse(c, side * 0.38, side * 0.38);
        painter.drawPoint(QPointF(c.x(), c.y() - side * 0.17));
        painter.drawLine(QPointF(c.x(), c.y() - side * 0.02),
                         QPointF(c.x(), c.y() + side * 0.21));
        break;
    case Glyph::Play: {
        painter.setPen(QPen(color, qMax<qreal>(1.25, side * 0.07), Qt::SolidLine,
                            Qt::RoundCap, Qt::RoundJoin));
        painter.setBrush(color);
        QPolygonF triangle;
        triangle << QPointF(c.x() - side * 0.18, c.y() - side * 0.30)
                 << QPointF(c.x() + side * 0.31, c.y())
                 << QPointF(c.x() - side * 0.18, c.y() + side * 0.30);
        painter.drawPolygon(triangle);
        break;
    }
    case Glyph::Pause: {
        QPen wide(color, qMax<qreal>(2.0, side * 0.13), Qt::SolidLine, Qt::FlatCap);
        painter.setPen(wide);
        painter.drawLine(QPointF(c.x() - side * 0.17, c.y() - side * 0.30),
                         QPointF(c.x() - side * 0.17, c.y() + side * 0.30));
        painter.drawLine(QPointF(c.x() + side * 0.17, c.y() - side * 0.30),
                         QPointF(c.x() + side * 0.17, c.y() + side * 0.30));
        break;
    }
    case Glyph::Menu:
        painter.setPen(Qt::NoPen);
        painter.setBrush(color);
        painter.drawEllipse(QPointF(c.x() - side * 0.27, c.y()), side * 0.075, side * 0.075);
        painter.drawEllipse(QPointF(c.x(), c.y()), side * 0.075, side * 0.075);
        painter.drawEllipse(QPointF(c.x() + side * 0.27, c.y()), side * 0.075, side * 0.075);
        break;
    }
    painter.restore();
}
}
