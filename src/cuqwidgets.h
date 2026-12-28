#ifndef CUQWIDGETS_H
#define CUQWIDGETS_H

#include "cuqtheme.h"

#include <QAbstractButton>
#include <QList>
#include <QPoint>
#include <QPointF>
#include <QRectF>
#include <QStringList>
#include <QWidget>

class QLabel;

class CuqIconButton : public QAbstractButton
{
public:
    explicit CuqIconButton(CuqTheme::Glyph glyph, const QString &toolTip,
                           QWidget *parent = nullptr);

    void setGlyph(CuqTheme::Glyph glyph);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    CuqTheme::Glyph m_glyph;
};

class CuqWindowButton : public QAbstractButton
{
public:
    explicit CuqWindowButton(CuqTheme::Glyph glyph, const QString &toolTip,
                             bool closeButton, QWidget *parent = nullptr);

    void setGlyph(CuqTheme::Glyph glyph);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    CuqTheme::Glyph m_glyph;
    bool m_closeButton;
};

class CuqTitleBar : public QWidget
{
public:
    explicit CuqTitleBar(QWidget *parent = nullptr);

    void setSubtitle(const QString &subtitle);
    void setBadge(const QString &badge);
    void setDialogMode(bool dialogMode);
    void setMaximized(bool maximized);
    bool captionAreaContains(const QPoint &localPos) const;

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    CuqWindowButton *m_minimizeButton;
    CuqWindowButton *m_maximizeButton;
    CuqWindowButton *m_closeButton;
    QString m_subtitle;
    QString m_badge;
    QFont m_wordmarkFont;
    bool m_dialogMode;
    bool m_windowDragging = false;
    QPoint m_windowDragOffset;
};

class CuqHud : public QWidget
{
    Q_OBJECT

public:
    explicit CuqHud(QWidget *parent = nullptr);

    void setFile(const QString &fileName, const QString &meta);
    void setZoom(qreal factor);
    void setSlideshowActive(bool active);

signals:
    void previousRequested();
    void nextRequested();
    void zoomInRequested();
    void zoomOutRequested();
    void fitRequested();
    void rotateRequested();
    void infoRequested();
    void slideshowRequested();
    void menuRequested(const QPoint &globalPos);

private:
    QLabel *m_titleLabel;
    QLabel *m_metaLabel;
    QLabel *m_zoomLabel;
    CuqIconButton *m_slideshowButton;
    CuqIconButton *m_menuButton;
    QString m_fileName;
    qreal m_zoomFactor;
};

class CuqHome : public QWidget
{
    Q_OBJECT

public:
    explicit CuqHome(QWidget *parent = nullptr);

    void setRecents(const QStringList &paths);
    void setCanClose(bool canClose);

signals:
    void openRequested();
    void fileRequested(const QString &absolutePath);
    void settingsRequested();
    void aboutRequested();
    void sourceRequested();
    void closeRequested();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private:
    struct HitArea
    {
        int id;
        QRectF rect;
    };

    int hitAt(const QPointF &widgetPos) const;
    void transformForSize(int width, int height, qreal &scale, QPointF &origin) const;
    void activate(int id);

    QList<HitArea> m_hits;
    QStringList m_recentPaths;
    int m_hover;
    int m_pressed;
    bool m_canClose;
    bool m_dragActive;
    bool m_windowDragging = false;
    QPoint m_windowDragOffset;
};

#endif // CUQWIDGETS_H
