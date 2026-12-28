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
    Menu,
    OpenFile,
    Settings
};

void install(class QApplication *application);
QFont pixelFont(int pixelSize);
// Cue Omni has no CJK glyphs. Cue fills that gap with Fusion Pixel 10px, so Cuq
// bundles the same face for Chinese labels, buttons and short headings.
QFont pixelUiFont(int pixelSize, bool bold = false);
QString pixelUiFamily();
QFont readableFont(int pixelSize, bool bold = false);
QFont cleanFont(int pixelSize, bool bold = false);
void drawGlyph(QPainter &painter, const QRectF &rect, Glyph glyph, const QColor &color);
}

#endif // CUQTHEME_H
