#ifndef CUQTHEME_H
#define CUQTHEME_H

#include <QColor>
#include <QFont>
#include <QRectF>
#include <QString>

class QPainter;

namespace CuqTheme
{
constexpr int TitleBarHeight = 42;

// One ink on pure black: hierarchy comes from contrast, spacing and hairlines, never colour.
inline QColor ink() { return QColor(0xf2, 0xf2, 0xf2); }
inline QColor muted() { return QColor(0x8a, 0x8a, 0x8a); }
inline QColor faint() { return QColor(0x5c, 0x5c, 0x5c); }
inline QColor accent() { return QColor(0xf2, 0xf2, 0xf2); }
inline QColor accentSoft() { return QColor(0xff, 0xff, 0xff); }
inline QColor hairline() { return QColor(0x1f, 0x1f, 0x1f); }
inline QColor background() { return QColor(0x00, 0x00, 0x00); }
inline QColor panel() { return QColor(0x08, 0x08, 0x08); }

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
// CJK-capable pixel face for buttons, labels and short headings. Fusion Pixel is
// distributed under the SIL Open Font License in resources/fonts.
QFont pixelUiFont(int pixelSize, bool bold = false);
QString pixelUiFamily();
QFont readableFont(int pixelSize, bool bold = false);
QFont cleanFont(int pixelSize, bool bold = false);
void drawGlyph(QPainter &painter, const QRectF &rect, Glyph glyph, const QColor &color);
}

#endif // CUQTHEME_H
