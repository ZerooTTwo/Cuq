#ifndef CUQTHEME_H
#define CUQTHEME_H

#include <QColor>
#include <QFont>
#include <QRectF>
#include <QString>

class QPainter;

namespace CuqTheme
{
constexpr int TitleBarHeight = 50;

inline QColor ink() { return QColor(0xf4, 0xf2, 0xea); }
inline QColor muted() { return QColor(0x9a, 0x94, 0x89); }
inline QColor faint() { return QColor(0x5f, 0x5a, 0x53); }
inline QColor accent() { return QColor(0xff, 0xb0, 0x66); }
inline QColor accentSoft() { return QColor(0xff, 0xc9, 0x96); }
inline QColor hairline() { return QColor(0x2a, 0x27, 0x23); }
inline QColor background() { return QColor(0x06, 0x06, 0x06); }
inline QColor panel() { return QColor(0x0d, 0x0d, 0x0c); }

enum class Glyph
{
    Minimize,
    Maximize,
    Restore,
    Close,
    Previous,
    Next,
    ZoomOut,
    ZoomIn,
    Fit,
    Rotate,
    Info,
    Play,
    Pause,
    Menu
};

void install(class QApplication *application);
QFont pixelFont(int pixelSize);
QFont readableFont(int pixelSize, bool bold = false);
QFont cleanFont(int pixelSize, bool bold = false);
void drawGlyph(QPainter &painter, const QRectF &rect, Glyph glyph, const QColor &color);
}

#endif // CUQTHEME_H
