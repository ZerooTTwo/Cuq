#include "cuqwidgets.h"

#include <QDir>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMimeData>
#include <QMovie>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QUrl>
#include <QVBoxLayout>
#include <QWindow>

namespace
{
constexpr int DesignWidth = 1180;
constexpr int DesignHeight = 730;

QPointF eventPoint(const QMouseEvent *event)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return event->position();
#else
    return event->localPos();
#endif
}

QString firstLocalFile(const QMimeData *mimeData)
{
    if (!mimeData || !mimeData->hasUrls())
        return QString();

    for (const QUrl &url : mimeData->urls()) {
        if (url.isLocalFile())
            return QFileInfo(url.toLocalFile()).absoluteFilePath();
    }
    return QString();
}

void drawCenteredText(QPainter &painter, const QRectF &rect, const QFont &font,
                      const QString &text, const QColor &color)
{
    painter.save();
    painter.setFont(font);
    painter.setPen(color);
    painter.drawText(rect, Qt::AlignCenter, text);
    painter.restore();
}
}

CuqIconButton::CuqIconButton(CuqTheme::Glyph glyph, const QString &toolTip, QWidget *parent)
    : QAbstractButton(parent), m_glyph(glyph)
{
    setToolTip(toolTip);
    setAccessibleName(toolTip);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::NoFocus);
    setFixedSize(sizeHint());
}

void CuqIconButton::setGlyph(CuqTheme::Glyph glyph)
{
    if (m_glyph == glyph)
        return;
    m_glyph = glyph;
    update();
}

QSize CuqIconButton::sizeHint() const
{
    return QSize(30, 28);
}

void CuqIconButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const QRectF frame = QRectF(rect()).adjusted(1, 1, -1, -1);
    if (isChecked()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0xf2, 0xf2, 0xf2));
        painter.drawRoundedRect(frame, 4, 4);
    } else if (isDown()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0x26, 0x26, 0x26));
        painter.drawRoundedRect(frame, 4, 4);
    } else if (underMouse()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0x17, 0x17, 0x17));
        painter.drawRoundedRect(frame, 4, 4);
    }

    QColor color = isChecked() ? QColor(0x08, 0x08, 0x08) : QColor(0xa8, 0xa8, 0xa8);
    if (underMouse() && !isChecked())
        color = QColor(0xf2, 0xf2, 0xf2);
    if (!isEnabled())
        color = QColor(0x4a, 0x4a, 0x4a);
    CuqTheme::drawGlyph(painter, QRectF(rect()), m_glyph, color);
}

CuqWindowButton::CuqWindowButton(CuqTheme::Glyph glyph, const QString &toolTip,
                                 bool closeButton, QWidget *parent)
    : QAbstractButton(parent), m_glyph(glyph), m_closeButton(closeButton)
{
    setToolTip(toolTip);
    setAccessibleName(toolTip);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::NoFocus);
    setFixedSize(sizeHint());
}

void CuqWindowButton::setGlyph(CuqTheme::Glyph glyph)
{
    if (m_glyph == glyph)
        return;
    m_glyph = glyph;
    setToolTip(glyph == CuqTheme::Glyph::Restore ? tr("Restore") : tr("Maximize"));
    setAccessibleName(toolTip());
    update();
}

QSize CuqWindowButton::sizeHint() const
{
    return QSize(38, 30);
}

void CuqWindowButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const QRectF frame = QRectF(rect()).adjusted(2, 2, -2, -2);
    if (isDown()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0x2a, 0x2a, 0x2a));
        painter.drawRoundedRect(frame, 4, 4);
    } else if (underMouse()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(m_closeButton ? QColor(0x26, 0x26, 0x26) : QColor(0x17, 0x17, 0x17));
        painter.drawRoundedRect(frame, 4, 4);
    }

    const QColor color = underMouse() ? QColor(0xf5, 0xf5, 0xf5) : QColor(0x9a, 0x9a, 0x9a);
    CuqTheme::drawGlyph(painter, QRectF(rect()), m_glyph, color);
}

CuqTitleBar::CuqTitleBar(QWidget *parent)
    : QWidget(parent), m_subtitle(tr("image viewer")), m_dialogMode(false)
{
    setFixedHeight(CuqTheme::TitleBarHeight);
    m_wordmarkFont = CuqTheme::pixelFont(18);
    m_wordmarkFont.setLetterSpacing(QFont::AbsoluteSpacing, 0.5);

    m_minimizeButton = new CuqWindowButton(CuqTheme::Glyph::Minimize, tr("Minimize"), false, this);
    m_maximizeButton = new CuqWindowButton(CuqTheme::Glyph::Maximize, tr("Maximize"), false, this);
    m_closeButton = new CuqWindowButton(CuqTheme::Glyph::Close, tr("Close"), true, this);

    connect(m_minimizeButton, &QAbstractButton::clicked, this, [this]() {
        if (QWidget *w = window())
            w->showMinimized();
    });
    connect(m_maximizeButton, &QAbstractButton::clicked, this, [this]() {
        if (QWidget *w = window()) {
            if (w->isMaximized())
                w->showNormal();
            else
                w->showMaximized();
        }
    });
    connect(m_closeButton, &QAbstractButton::clicked, this, [this]() {
        if (QWidget *w = window())
            w->close();
    });
}

void CuqTitleBar::setSubtitle(const QString &subtitle)
{
    const QString cleaned = subtitle.trimmed().isEmpty() ? tr("image viewer") : subtitle.trimmed();
    if (m_subtitle == cleaned)
        return;
    m_subtitle = cleaned;
    update();
}

void CuqTitleBar::setBadge(const QString &badge)
{
    if (m_badge == badge)
        return;
    m_badge = badge;
    update();
}

void CuqTitleBar::setDialogMode(bool dialogMode)
{
    m_dialogMode = dialogMode;
    m_minimizeButton->setVisible(!dialogMode);
    m_maximizeButton->setVisible(!dialogMode);
    m_closeButton->setToolTip(tr("Close"));
    update();
}

void CuqTitleBar::setMaximized(bool maximized)
{
    m_maximizeButton->setGlyph(maximized ? CuqTheme::Glyph::Restore : CuqTheme::Glyph::Maximize);
}

bool CuqTitleBar::captionAreaContains(const QPoint &localPos) const
{
    if (!rect().contains(localPos))
        return false;
    return !m_minimizeButton->geometry().contains(localPos)
            && !m_maximizeButton->geometry().contains(localPos)
            && !m_closeButton->geometry().contains(localPos);
}

void CuqTitleBar::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    const int y = (height() - m_closeButton->height()) / 2;
    const int right = width() - 10;
    m_closeButton->move(right - m_closeButton->width(), y);
    m_maximizeButton->move(m_closeButton->x() - m_maximizeButton->width(), y);
    m_minimizeButton->move(m_maximizeButton->x() - m_minimizeButton->width(), y);
}

void CuqTitleBar::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.fillRect(rect(), QColor(0x00, 0x00, 0x00));
    painter.setPen(QColor(0x1c, 0x1c, 0x1c));
    painter.drawLine(0, height() - 1, width(), height() - 1);

    painter.setFont(m_wordmarkFont);
    const QFontMetricsF fm(m_wordmarkFont);
    const QString word = QStringLiteral("cuq");
    const QString dot = QStringLiteral(".");
    qreal x = 18.0;
    const qreal baseline = (height() - 1 + fm.ascent() - fm.descent()) / 2.0;
    painter.setPen(CuqTheme::ink());
    painter.drawText(QPointF(x, baseline), word);
    x += fm.horizontalAdvance(word);
    painter.setPen(CuqTheme::ink());
    painter.drawText(QPointF(x, baseline), dot);
    x += fm.horizontalAdvance(dot);

    const int dividerX = qRound(x + 12.0);
    painter.setPen(QColor(0x2a, 0x2a, 0x2a));
    painter.drawLine(dividerX, 14, dividerX, height() - 15);

    const QFont subtitleFont = CuqTheme::cleanFont(11);
    const QFontMetricsF subtitleMetrics(subtitleFont);
    const int maxSubtitleWidth = qMax(50, width() - dividerX - 160);
    const QString subtitle = subtitleMetrics.elidedText(m_subtitle, Qt::ElideRight, maxSubtitleWidth);
    painter.setFont(subtitleFont);
    painter.setPen(QColor(0x7b, 0x7b, 0x7b));
    const qreal subtitleBaseline =
            (height() - 1 + subtitleMetrics.ascent() - subtitleMetrics.descent()) / 2.0;
    painter.drawText(QPointF(dividerX + 13, subtitleBaseline), subtitle);

    if (!m_badge.isEmpty()) {
        const QFont badgeFont = CuqTheme::pixelFont(8);
        const QFontMetricsF badgeMetrics(badgeFont);
        const qreal badgeX = width() - (m_dialogMode ? 46 : 134)
                - badgeMetrics.horizontalAdvance(m_badge);
        const qreal badgeBaseline =
                (height() - 1 + badgeMetrics.ascent() - badgeMetrics.descent()) / 2.0;
        if (badgeX > dividerX + 160) {
            painter.setFont(badgeFont);
            painter.setPen(QColor(0x5a, 0x5a, 0x5a));
            painter.drawText(QPointF(badgeX, badgeBaseline), m_badge);
        }
    }
}

void CuqTitleBar::mousePressEvent(QMouseEvent *event)
{
    const bool customFrame = m_dialogMode
            || window()->windowFlags().testFlag(Qt::FramelessWindowHint);
    if (customFrame && event->button() == Qt::LeftButton && window()->windowHandle()) {
        if (!m_dialogMode && window()->isMaximized()) {
            QWidget::mousePressEvent(event);
            return;
        }
        // Move the window ourselves instead of relying on startSystemMove(), which is a
        // no-op on some Windows sessions and left the frameless viewer stuck in place.
        m_windowDragging = true;
        m_windowDragOffset =
                event->globalPosition().toPoint() - window()->frameGeometry().topLeft();
        event->accept();
        return;
    }
    QWidget::mousePressEvent(event);
}

void CuqTitleBar::mouseMoveEvent(QMouseEvent *event)
{
    if (m_windowDragging && (event->buttons() & Qt::LeftButton) && window()) {
        if (!m_dialogMode && window()->isMaximized()) {
            m_windowDragging = false;
            QWidget::mouseMoveEvent(event);
            return;
        }
        window()->move(event->globalPosition().toPoint() - m_windowDragOffset);
        event->accept();
        return;
    }
    QWidget::mouseMoveEvent(event);
}

void CuqTitleBar::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_windowDragging) {
        m_windowDragging = false;
        event->accept();
        return;
    }
    QWidget::mouseReleaseEvent(event);
}

void CuqTitleBar::mouseDoubleClickEvent(QMouseEvent *event)
{
    m_windowDragging = false;
    if (m_dialogMode) {
        QWidget::mouseDoubleClickEvent(event);
        return;
    }
    if (event->button() == Qt::LeftButton && window()->windowHandle()) {
        if (window()->isMaximized())
            window()->showNormal();
        else
            window()->showMaximized();
        event->accept();
        return;
    }
    QWidget::mouseDoubleClickEvent(event);
}

CuqHud::CuqHud(QWidget *parent)
    : QWidget(parent), m_fileName(), m_zoomFactor(0.0)
{
    setObjectName(QStringLiteral("cuqHud"));
    setAttribute(Qt::WA_StyledBackground, true);
    setFixedHeight(56);
    setStyleSheet(QStringLiteral(
            "#cuqHud { background-color: rgba(8, 8, 8, 232); border: 1px solid #252525;"
            " border-radius: 8px; }"
            "QLabel#cuqFile { color: #f2f2f2; font-family: 'Cue Clean'; font-size: 13px; font-weight: 600; }"
            "QLabel#cuqMeta { color: #868686; font-family: 'Cue Clean'; font-size: 11px; }"
            "QLabel#cuqZoom { color: #bdbdbd; background: transparent;"
            " border: 1px solid #2c2c2c; border-radius: 3px; padding: 2px 6px;"
            " font-family: 'Cue Clean'; font-size: 10px; }"));

    auto *row = new QHBoxLayout(this);
    row->setContentsMargins(14, 0, 9, 0);
    row->setSpacing(3);
    auto *statusDot = new QFrame(this);
    statusDot->setFixedSize(4, 4);
    statusDot->setStyleSheet(QStringLiteral("background-color: #f2f2f2; border: none; border-radius: 2px;"));
    m_titleLabel = new QLabel(this);
    m_titleLabel->setObjectName(QStringLiteral("cuqFile"));
    m_titleLabel->setTextInteractionFlags(Qt::NoTextInteraction);
    m_titleLabel->setMinimumWidth(0);
    m_titleLabel->setMaximumWidth(240);
    m_metaLabel = new QLabel(this);
    m_metaLabel->setObjectName(QStringLiteral("cuqMeta"));
    m_metaLabel->setMinimumWidth(0);
    m_metaLabel->setMaximumWidth(220);
    m_zoomLabel = new QLabel(this);
    m_zoomLabel->setObjectName(QStringLiteral("cuqZoom"));
    m_zoomLabel->setAlignment(Qt::AlignCenter);
    m_zoomLabel->setToolTip(tr("Zoom relative to fit"));
    row->addWidget(statusDot);
    row->addSpacing(4);
    row->addWidget(m_titleLabel);
    row->addSpacing(6);
    row->addWidget(m_metaLabel);
    row->addStretch(1);
    row->addWidget(m_zoomLabel);
    row->addSpacing(6);

    auto addButton = [this, row](CuqTheme::Glyph glyph, const QString &tip) {
        auto *button = new CuqIconButton(glyph, tip, this);
        row->addWidget(button);
        return button;
    };
    auto addDivider = [this, row]() {
        auto *divider = new QFrame(this);
        divider->setFixedSize(1, 16);
        divider->setStyleSheet(QStringLiteral("background-color: #2a2a2a; border: none;"));
        row->addSpacing(3);
        row->addWidget(divider);
        row->addSpacing(3);
    };

    auto *previous = addButton(CuqTheme::Glyph::Previous, tr("Previous image  (Left)"));
    auto *next = addButton(CuqTheme::Glyph::Next, tr("Next image  (Right)"));
    addDivider();
    auto *zoomOut = addButton(CuqTheme::Glyph::ZoomOut, tr("Zoom out  (-)"));
    auto *zoomIn = addButton(CuqTheme::Glyph::ZoomIn, tr("Zoom in  (+)"));
    auto *fit = addButton(CuqTheme::Glyph::Fit, tr("Fit to window  (Ctrl+0)"));
    addDivider();
    auto *rotate = addButton(CuqTheme::Glyph::Rotate, tr("Rotate right  (R)"));
    auto *info = addButton(CuqTheme::Glyph::Info, tr("Image information  (I)"));
    m_slideshowButton = addButton(CuqTheme::Glyph::Play, tr("Start slideshow  (Space)"));
    m_slideshowButton->setCheckable(true);
    m_menuButton = addButton(CuqTheme::Glyph::Menu, tr("More actions"));

    connect(previous, &QAbstractButton::clicked, this, &CuqHud::previousRequested);
    connect(next, &QAbstractButton::clicked, this, &CuqHud::nextRequested);
    connect(zoomOut, &QAbstractButton::clicked, this, &CuqHud::zoomOutRequested);
    connect(zoomIn, &QAbstractButton::clicked, this, &CuqHud::zoomInRequested);
    connect(fit, &QAbstractButton::clicked, this, &CuqHud::fitRequested);
    connect(rotate, &QAbstractButton::clicked, this, &CuqHud::rotateRequested);
    connect(info, &QAbstractButton::clicked, this, &CuqHud::infoRequested);
    connect(m_slideshowButton, &QAbstractButton::clicked, this, &CuqHud::slideshowRequested);
    connect(m_menuButton, &QAbstractButton::clicked, this, [this]() {
        emit menuRequested(m_menuButton->mapToGlobal(QPoint(0, 0)));
    });

    setFile(QString(), QString());
    setZoom(1.0);
}

void CuqHud::setFile(const QString &fileName, const QString &meta)
{
    m_fileName = fileName;
    const QFontMetrics metrics(m_titleLabel->font());
    m_titleLabel->setText(metrics.elidedText(fileName, Qt::ElideMiddle, 236));
    m_titleLabel->setToolTip(fileName);
    const QFontMetrics metaMetrics(m_metaLabel->font());
    m_metaLabel->setText(metaMetrics.elidedText(meta, Qt::ElideRight, 214));
    m_metaLabel->setToolTip(meta);
}

void CuqHud::setZoom(qreal factor)
{
    if (qAbs(factor - m_zoomFactor) < 0.004)
        return;
    m_zoomFactor = factor;
    if (qAbs(factor - 1.0) < 0.012)
        m_zoomLabel->setText(tr("fit"));
    else
        m_zoomLabel->setText(QString::number(qRound(factor * 100.0)) + QStringLiteral("%"));
}

void CuqHud::setSlideshowActive(bool active)
{
    m_slideshowButton->setChecked(active);
    m_slideshowButton->setGlyph(active ? CuqTheme::Glyph::Pause : CuqTheme::Glyph::Play);
    const QString tip = active ? tr("Stop slideshow  (Space)") : tr("Start slideshow  (Space)");
    m_slideshowButton->setToolTip(tip);
    m_slideshowButton->setAccessibleName(tip);
}

CuqHome::CuqHome(QWidget *parent)
    : QWidget(parent), m_hover(-1), m_pressed(-1), m_canClose(false), m_dragActive(false)
{
    setMouseTracking(true);
    setAcceptDrops(true);
    setAttribute(Qt::WA_OpaquePaintEvent, true);
    setCursor(Qt::ArrowCursor);
}

void CuqHome::setRecents(const QStringList &paths)
{
    m_recentPaths = paths.mid(0, 4);
    if (m_hover >= 100)
        m_hover = -1;
    update();
}

void CuqHome::setCanClose(bool canClose)
{
    if (m_canClose == canClose)
        return;
    m_canClose = canClose;
    update();
}

void CuqHome::transformForSize(int width, int height, qreal &scale, QPointF &origin) const
{
    scale = qMin(width / qreal(DesignWidth), height / qreal(DesignHeight));
    scale = qBound<qreal>(0.55, scale, 1.0);
    origin = QPointF((width - DesignWidth * scale) / 2.0, (height - DesignHeight * scale) / 2.0);
}

int CuqHome::hitAt(const QPointF &widgetPos) const
{
    qreal scale = 1.0;
    QPointF origin;
    transformForSize(width(), height(), scale, origin);
    const QPointF p = (widgetPos - origin) / scale;
    for (const HitArea &hit : m_hits) {
        if (hit.rect.contains(p))
            return hit.id;
    }
    return -1;
}

void CuqHome::activate(int id)
{
    if (id == 1) {
        emit openRequested();
    } else if (id == 2) {
        emit settingsRequested();
    } else if (id == 3) {
        emit aboutRequested();
    } else if (id == 4) {
        emit sourceRequested();
    } else if (id == 5) {
        emit closeRequested();
    } else if (id >= 100) {
        const int index = id - 100;
        if (index >= 0 && index < m_recentPaths.size())
            emit fileRequested(m_recentPaths.at(index));
    }
}

void CuqHome::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), CuqTheme::background());
    if (!isEnabled())
        painter.setOpacity(0.45);

    qreal scale = 1.0;
    QPointF origin;
    transformForSize(width(), height(), scale, origin);
    painter.translate(origin);
    painter.scale(scale, scale);
    m_hits.clear();

    if (m_dragActive) {
        painter.fillRect(QRectF(0, 0, DesignWidth, DesignHeight), QColor(0, 0, 0, 238));
        painter.setPen(QPen(CuqTheme::accent(), 1.5, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(QRectF(22, 22, DesignWidth - 44, DesignHeight - 44), 10, 10);
        drawCenteredText(painter, QRectF(0, 310, DesignWidth, 40), CuqTheme::cleanFont(22, true),
                         tr("drop to open."), CuqTheme::ink());
        drawCenteredText(painter, QRectF(0, 357, DesignWidth, 24), CuqTheme::cleanFont(12),
                         tr("release to view this image."), CuqTheme::muted());
        return;
    }

    const auto record = [this](int id, const QRectF &rect) { m_hits.append({ id, rect }); };
    const auto label = [&painter](const QRectF &rect, const QFont &font, const QString &text,
                                  const QColor &color, Qt::Alignment alignment) {
        painter.save();
        painter.setFont(font);
        painter.setPen(color);
        painter.drawText(rect, alignment, text);
        painter.restore();
    };
    constexpr Qt::Alignment Left = Qt::AlignLeft | Qt::AlignVCenter;
    constexpr Qt::Alignment Right = Qt::AlignRight | Qt::AlignVCenter;

    // Micro labels sit at the edges and stay quiet. The centre is reserved for the mark.
    label(QRectF(40, 24, 180, 16), CuqTheme::pixelFont(8), QStringLiteral("CUQ / 1.0"),
          CuqTheme::faint(), Left);
    label(QRectF(920, 24, 220, 16), CuqTheme::pixelFont(8), QStringLiteral("LOCAL / OFFLINE"),
          CuqTheme::faint(), Right);
    if (m_canClose) {
        const QRectF closeRect(1128, 12, 30, 28);
        if (m_hover == 5) {
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(0x18, 0x18, 0x18));
            painter.drawRoundedRect(closeRect, 4, 4);
        }
        CuqTheme::drawGlyph(painter, closeRect, CuqTheme::Glyph::Close,
                           m_hover == 5 ? CuqTheme::ink() : CuqTheme::muted());
        record(5, closeRect);
    }

    // Wordmark: one white mark on black, no glow, no ornament behind it.
    QFont brandFont = CuqTheme::pixelFont(102);
    brandFont.setLetterSpacing(QFont::AbsoluteSpacing, 3.0);
    const QFontMetricsF brandMetrics(brandFont);
    const QString brandWord = QStringLiteral("cuq");
    const QString brandDot = QStringLiteral(".");
    const qreal brandWidth = brandMetrics.horizontalAdvance(brandWord);
    const qreal dotWidth = brandMetrics.horizontalAdvance(brandDot);
    const qreal brandStart = (DesignWidth - brandWidth - dotWidth) / 2.0;
    const qreal brandBaseline = 140.0;
    painter.setFont(brandFont);
    painter.setPen(CuqTheme::ink());
    painter.drawText(QPointF(brandStart, brandBaseline), brandWord);
    painter.drawText(QPointF(brandStart + brandWidth, brandBaseline), brandDot);

    drawCenteredText(painter, QRectF(0, 155, DesignWidth, 26), CuqTheme::cleanFont(15),
                     tr("the image is the interface."), QColor(0x9b, 0x9b, 0x9b));

    // Three small outlined tabs, as on the Cue landing page.
    const QFont chipFont = CuqTheme::cleanFont(11);
    const QFontMetricsF chipMetrics(chipFont);
    const QStringList chips = { tr("free"), tr("open source"), tr("windows") };
    const qreal chipGap = 8.0;
    const qreal chipHeight = 26.0;
    qreal chipsWidth = 0.0;
    for (const QString &chip : chips)
        chipsWidth += qMax<qreal>(54.0, chipMetrics.horizontalAdvance(chip) + 26.0);
    chipsWidth += chipGap * (chips.size() - 1);
    qreal chipX = (DesignWidth - chipsWidth) / 2.0;
    for (const QString &chip : chips) {
        const qreal chipWidth = qMax<qreal>(54.0, chipMetrics.horizontalAdvance(chip) + 26.0);
        const QRectF chipRect(chipX, 195, chipWidth, chipHeight);
        painter.setPen(QPen(QColor(0x2e, 0x2e, 0x2e), 1));
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(chipRect.adjusted(0.5, 0.5, -0.5, -0.5), 3, 3);
        drawCenteredText(painter, chipRect, chipFont, chip, QColor(0xb8, 0xb8, 0xb8));
        chipX += chipWidth + chipGap;
    }

    // Two compact actions. The primary is inverted white; the secondary stays outlined.
    const QRectF openRect(371, 245, 300, 42);
    const QRectF settingsRect(681, 245, 128, 42);
    if (m_pressed == 1)
        painter.setBrush(QColor(0xcf, 0xcf, 0xcf));
    else if (m_hover == 1)
        painter.setBrush(QColor(0xff, 0xff, 0xff));
    else
        painter.setBrush(QColor(0xf0, 0xf0, 0xf0));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(openRect, 5, 5);
    drawCenteredText(painter, QRectF(openRect.left(), openRect.top(), openRect.width() - 36,
                                     openRect.height()),
                     CuqTheme::cleanFont(13, true), tr("open image"), QColor(0x08, 0x08, 0x08));
    drawCenteredText(painter, QRectF(openRect.right() - 64, openRect.top(), 54, openRect.height()),
                     CuqTheme::cleanFont(10), QStringLiteral("Ctrl O"), QColor(0x45, 0x45, 0x45));
    record(1, openRect);

    if (m_pressed == 2)
        painter.setBrush(QColor(0x1c, 0x1c, 0x1c));
    else if (m_hover == 2)
        painter.setBrush(QColor(0x13, 0x13, 0x13));
    else
        painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(m_hover == 2 ? QColor(0xf0, 0xf0, 0xf0) : QColor(0x33, 0x33, 0x33), 1));
    painter.drawRoundedRect(settingsRect.adjusted(0.5, 0.5, -0.5, -0.5), 5, 5);
    drawCenteredText(painter, settingsRect, CuqTheme::cleanFont(13), tr("settings"),
                     m_hover == 2 ? QColor(0xff, 0xff, 0xff) : QColor(0xcf, 0xcf, 0xcf));
    record(2, settingsRect);

    drawCenteredText(painter, QRectF(0, 305, DesignWidth, 22), CuqTheme::cleanFont(11),
                     tr("or drop a file anywhere"), QColor(0x66, 0x66, 0x66));

    painter.setPen(CuqTheme::hairline());
    painter.drawLine(QPointF(280, 351), QPointF(900, 351));

    label(QRectF(280, 366, 160, 20), CuqTheme::cleanFont(11, true), tr("recent"),
          QColor(0xdd, 0xdd, 0xdd), Left);
    label(QRectF(720, 366, 180, 20), CuqTheme::cleanFont(10), tr("local history"),
          QColor(0x63, 0x63, 0x63), Right);

    if (m_recentPaths.isEmpty()) {
        const QRectF emptyRect(280, 398, 620, 112);
        painter.setPen(QPen(QColor(0x25, 0x25, 0x25), 1, Qt::DashLine));
        painter.setBrush(QColor(0x03, 0x03, 0x03));
        painter.drawRoundedRect(emptyRect, 6, 6);
        drawCenteredText(painter, QRectF(280, 427, 620, 28), CuqTheme::cleanFont(15),
                         tr("nothing here yet."), QColor(0xc8, 0xc8, 0xc8));
        drawCenteredText(painter, QRectF(280, 462, 620, 20), CuqTheme::cleanFont(11),
                         tr("open an image and it will show up here next time."),
                         QColor(0x66, 0x66, 0x66));
    } else {
        const QFont fileNameFont = CuqTheme::cleanFont(13, true);
        const QFont pathFont = CuqTheme::cleanFont(10);
        const QFont indexFont = CuqTheme::cleanFont(10);
        for (int i = 0; i < m_recentPaths.size(); ++i) {
            const QRectF rowRect(280, 398 + i * 48, 620, 42);
            const int id = 100 + i;
            const bool hot = (m_hover == id);
            painter.setPen(QPen(hot ? QColor(0x3c, 0x3c, 0x3c) : QColor(0x1f, 0x1f, 0x1f), 1));
            painter.setBrush(hot ? QColor(0x12, 0x12, 0x12) : QColor(0x06, 0x06, 0x06));
            painter.drawRoundedRect(rowRect.adjusted(0.5, 0.5, -0.5, -0.5), 5, 5);

            const QString path = m_recentPaths.at(i);
            const QFileInfo info(path);
            drawCenteredText(painter, QRectF(rowRect.left() + 10, rowRect.top(), 28,
                                             rowRect.height()),
                             indexFont, QStringLiteral("%1").arg(i + 1, 2, 10, QLatin1Char('0')),
                             hot ? QColor(0xc0, 0xc0, 0xc0) : QColor(0x66, 0x66, 0x66));

            const QRectF textRect(rowRect.left() + 46, rowRect.top() + 5,
                                  rowRect.width() - 86, 32);
            label(QRectF(textRect.left(), textRect.top(), textRect.width(), 17), fileNameFont,
                  QFontMetrics(fileNameFont).elidedText(info.fileName(), Qt::ElideMiddle,
                                                         int(textRect.width())),
                  hot ? QColor(0xff, 0xff, 0xff) : QColor(0xe2, 0xe2, 0xe2), Left);
            const QString parentPath = QDir::toNativeSeparators(info.absolutePath());
            label(QRectF(textRect.left(), textRect.top() + 17, textRect.width(), 15), pathFont,
                  QFontMetrics(pathFont).elidedText(parentPath, Qt::ElideMiddle,
                                                     int(textRect.width())),
                  QColor(0x68, 0x68, 0x68), Left);

            drawCenteredText(painter, QRectF(rowRect.right() - 34, rowRect.top(), 24,
                                             rowRect.height()),
                             CuqTheme::cleanFont(12), QStringLiteral(">"),
                             hot ? QColor(0xff, 0xff, 0xff) : QColor(0x5c, 0x5c, 0x5c));
            record(id, rowRect);
        }
    }

    painter.setPen(CuqTheme::hairline());
    painter.drawLine(QPointF(280, 630), QPointF(900, 630));

    drawCenteredText(painter, QRectF(180, 642, 820, 20), CuqTheme::cleanFont(11),
                     tr("left / right  browse      scroll  zoom      Ctrl O  open"),
                     QColor(0x72, 0x72, 0x72));

    label(QRectF(280, 685, 360, 18), CuqTheme::cleanFont(10),
          tr("an unofficial qView derivative"), QColor(0x55, 0x55, 0x55), Left);

    const QFont linkFont = CuqTheme::cleanFont(11);
    const QFontMetricsF linkMetrics(linkFont);
    const QString aboutText = tr("about");
    const QString sourceText = tr("source");
    const qreal aboutWidth = linkMetrics.horizontalAdvance(aboutText);
    const qreal sourceWidth = linkMetrics.horizontalAdvance(sourceText);
    const qreal linkY = 682.0;
    const qreal sourceX = 900.0 - sourceWidth;
    const qreal aboutX = sourceX - 24.0 - aboutWidth;
    label(QRectF(aboutX, linkY, aboutWidth + 6, 20), linkFont, aboutText,
          m_hover == 3 ? QColor(0xff, 0xff, 0xff) : QColor(0x9a, 0x9a, 0x9a), Left);
    label(QRectF(sourceX, linkY, sourceWidth + 6, 20), linkFont, sourceText,
          m_hover == 4 ? QColor(0xff, 0xff, 0xff) : QColor(0x9a, 0x9a, 0x9a), Left);
    record(3, QRectF(aboutX, linkY - 4, aboutWidth + 10, 26));
    record(4, QRectF(sourceX, linkY - 4, sourceWidth + 10, 26));
}
void CuqHome::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragActive)
        return;
    if (m_windowDragging && (event->buttons() & Qt::LeftButton) && window()) {
        if (!window()->isMaximized())
            window()->move(event->globalPosition().toPoint() - m_windowDragOffset);
        event->accept();
        return;
    }
    const int id = hitAt(eventPoint(event));
    if (id != m_hover) {
        m_hover = id;
        setCursor(id >= 0 ? Qt::PointingHandCursor : Qt::ArrowCursor);
        update();
    }
    QWidget::mouseMoveEvent(event);
}

void CuqHome::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || m_dragActive) {
        QWidget::mousePressEvent(event);
        return;
    }
    const int hit = hitAt(eventPoint(event));
    if (hit < 0 && window()) {
        // Blank space on the home screen is also a caption: drag anywhere that is not a control.
        m_windowDragging = true;
        m_windowDragOffset =
                event->globalPosition().toPoint() - window()->frameGeometry().topLeft();
        m_pressed = -1;
        event->accept();
        return;
    }
    m_pressed = hit;
    update();
    event->accept();
}

void CuqHome::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || m_dragActive) {
        QWidget::mouseReleaseEvent(event);
        return;
    }
    if (m_windowDragging) {
        m_windowDragging = false;
        event->accept();
        return;
    }
    const int released = hitAt(eventPoint(event));
    const int pressed = m_pressed;
    m_pressed = -1;
    update();
    if (released >= 0 && released == pressed)
        activate(released);
    event->accept();
}

void CuqHome::leaveEvent(QEvent *event)
{
    if (m_hover != -1) {
        m_hover = -1;
        setCursor(Qt::ArrowCursor);
        update();
    }
    m_pressed = -1;
    QWidget::leaveEvent(event);
}

void CuqHome::dragEnterEvent(QDragEnterEvent *event)
{
    if (!firstLocalFile(event->mimeData()).isEmpty()) {
        m_dragActive = true;
        event->acceptProposedAction();
        update();
    } else {
        event->ignore();
    }
}

void CuqHome::dragMoveEvent(QDragMoveEvent *event)
{
    if (m_dragActive)
        event->acceptProposedAction();
    else
        event->ignore();
}

void CuqHome::dragLeaveEvent(QDragLeaveEvent *event)
{
    m_dragActive = false;
    update();
    QWidget::dragLeaveEvent(event);
}

void CuqHome::dropEvent(QDropEvent *event)
{
    const QString file = firstLocalFile(event->mimeData());
    m_dragActive = false;
    update();
    if (!file.isEmpty()) {
        event->acceptProposedAction();
        emit fileRequested(file);
    } else {
        event->ignore();
    }
}
