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
    return QSize(38, 34);
}

void CuqIconButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const QRectF frame = QRectF(rect()).adjusted(2, 2, -2, -2);
    if (isChecked()) {
        painter.setPen(QPen(QColor(0x4a, 0x35, 0x22), 1));
        painter.setBrush(QColor(0x29, 0x1d, 0x12));
        painter.drawRoundedRect(frame, 4, 4);
    } else if (isDown()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0x2b, 0x1e, 0x12));
        painter.drawRoundedRect(frame, 4, 4);
    } else if (underMouse()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0x1c, 0x17, 0x12));
        painter.drawRoundedRect(frame, 4, 4);
    }

    QColor color = isChecked() ? CuqTheme::accent() : QColor(0xd2, 0xce, 0xc5);
    if (underMouse() && !isChecked())
        color = CuqTheme::ink();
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
    return QSize(42, 36);
}

void CuqWindowButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const QRectF frame = QRectF(rect()).adjusted(3, 3, -3, -3);
    if (isDown()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(m_closeButton ? QColor(0x7a, 0x26, 0x26) : QColor(0x24, 0x20, 0x1b));
        painter.drawRoundedRect(frame, 5, 5);
    } else if (underMouse()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(m_closeButton ? QColor(0xc4, 0x3b, 0x3b) : QColor(0x1e, 0x1b, 0x17));
        painter.drawRoundedRect(frame, 5, 5);
    }

    const QColor color = (underMouse() && m_closeButton) ? QColor(0xff, 0xf4, 0xee)
                                                         : QColor(0x9f, 0x9a, 0x91);
    CuqTheme::drawGlyph(painter, QRectF(rect()), m_glyph, color);
}

CuqTitleBar::CuqTitleBar(QWidget *parent)
    : QWidget(parent), m_subtitle(tr("image viewer")), m_dialogMode(false)
{
    setFixedHeight(CuqTheme::TitleBarHeight);
    m_wordmarkFont = CuqTheme::pixelFont(27);
    m_wordmarkFont.setLetterSpacing(QFont::AbsoluteSpacing, 1.0);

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
    // One warm corner, the same low amber bloom as the home canvas, gives every surface
    // the same origin. It is almost black everywhere else so content stays dominant.
    QLinearGradient header(0, 0, width(), 0);
    header.setColorAt(0.0, QColor(0x11, 0x0d, 0x09));
    header.setColorAt(0.32, QColor(0x09, 0x08, 0x07));
    header.setColorAt(1.0, QColor(0x06, 0x06, 0x06));
    painter.fillRect(rect(), header);

    // A hairline plus a short amber spark at the left mirror the HUD and dialog rules.
    painter.setPen(QColor(0x1d, 0x1c, 0x1a));
    painter.drawLine(0, height() - 1, width(), height() - 1);
    QLinearGradient spark(18, 0, 102, 0);
    spark.setColorAt(0.0, QColor(0xff, 0xb0, 0x66, 220));
    spark.setColorAt(1.0, QColor(0xff, 0xb0, 0x66, 0));
    painter.setPen(QPen(QBrush(spark), 1));
    painter.drawLine(18, height() - 1, 102, height() - 1);

    painter.setFont(m_wordmarkFont);
    const QFontMetricsF fm(m_wordmarkFont);
    const QString word = QStringLiteral("cuq");
    const QString dot = QStringLiteral(".");
    qreal x = 18.0;
    const qreal baseline = (height() - 1 + fm.ascent() - fm.descent()) / 2.0;
    painter.setPen(CuqTheme::ink());
    painter.drawText(QPointF(x, baseline), word);
    x += fm.horizontalAdvance(word);
    painter.setPen(CuqTheme::accent());
    painter.drawText(QPointF(x, baseline), dot);
    x += fm.horizontalAdvance(dot);

    const int dividerX = qRound(x + 14.0);
    painter.setPen(QColor(0x2c, 0x29, 0x25));
    painter.drawLine(dividerX, 18, dividerX, height() - 19);

    const QFont subtitleFont = CuqTheme::readableFont(12);
    const QFontMetricsF subtitleMetrics(subtitleFont);
    const int maxSubtitleWidth = qMax(60, width() - dividerX - 170);
    const QString subtitle = subtitleMetrics.elidedText(m_subtitle, Qt::ElideRight, maxSubtitleWidth);
    painter.setFont(subtitleFont);
    painter.setPen(QColor(0x82, 0x7d, 0x74));
    const qreal subtitleBaseline =
            (height() - 1 + subtitleMetrics.ascent() - subtitleMetrics.descent()) / 2.0;
    painter.drawText(QPointF(dividerX + 15, subtitleBaseline), subtitle);

    if (!m_badge.isEmpty()) {
        const QFont badgeFont = CuqTheme::pixelFont(9);
        const QFontMetricsF badgeMetrics(badgeFont);
        const qreal badgeX = width() - (m_dialogMode ? 58 : 146) - badgeMetrics.horizontalAdvance(m_badge);
        const qreal badgeBaseline =
                (height() - 1 + badgeMetrics.ascent() - badgeMetrics.descent()) / 2.0;
        if (badgeX > dividerX + 170) {
            painter.setFont(badgeFont);
            painter.setPen(QColor(0x58, 0x53, 0x4c));
            painter.drawText(QPointF(badgeX, badgeBaseline), m_badge);
        }
    }
}

void CuqTitleBar::mousePressEvent(QMouseEvent *event)
{
    const bool customFrame = m_dialogMode
            || window()->windowFlags().testFlag(Qt::FramelessWindowHint);
    if (customFrame && event->button() == Qt::LeftButton && window()->windowHandle()) {
        window()->windowHandle()->startSystemMove();
        event->accept();
        return;
    }
    QWidget::mousePressEvent(event);
}

void CuqTitleBar::mouseDoubleClickEvent(QMouseEvent *event)
{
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
    : QWidget(parent), m_fileName(), m_zoomFactor(1.0)
{
    setObjectName(QStringLiteral("cuqHud"));
    setAttribute(Qt::WA_StyledBackground, true);
    setFixedHeight(94);
    setStyleSheet(QStringLiteral(
            "#cuqHud { background-color: rgba(9, 9, 8, 236); border: 1px solid #342f29;"
            " border-radius: 14px; }"
            "QLabel#cuqFile { color: #f3f0e8; font-family: 'Cue Clean'; font-size: 14px; font-weight: 600; }"
            "QLabel#cuqMeta { color: #979188; font-family: 'Cue Readable'; font-size: 12px; }"
            "QLabel#cuqZoom { color: #ffc18a; background-color: rgba(255, 176, 102, 22);"
            " border: 1px solid #513a27; border-radius: 9px; padding: 2px 10px;"
            " font-family: 'Cue Omni'; font-size: 12px; }"));

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    auto *topRow = new QHBoxLayout();
    topRow->setContentsMargins(16, 10, 16, 0);
    topRow->setSpacing(9);
    auto *statusDot = new QFrame(this);
    statusDot->setFixedSize(6, 6);
    statusDot->setStyleSheet(QStringLiteral("background-color: #ffb066; border: none; border-radius: 1px;"));
    m_titleLabel = new QLabel(this);
    m_titleLabel->setObjectName(QStringLiteral("cuqFile"));
    m_titleLabel->setTextInteractionFlags(Qt::NoTextInteraction);
    m_titleLabel->setMinimumWidth(0);
    m_titleLabel->setMaximumWidth(430);
    m_metaLabel = new QLabel(this);
    m_metaLabel->setObjectName(QStringLiteral("cuqMeta"));
    m_metaLabel->setMinimumWidth(0);
    m_zoomLabel = new QLabel(this);
    m_zoomLabel->setObjectName(QStringLiteral("cuqZoom"));
    m_zoomLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_zoomLabel->setToolTip(tr("Zoom relative to fit"));
    topRow->addWidget(statusDot);
    topRow->addWidget(m_titleLabel);
    topRow->addWidget(m_metaLabel);
    topRow->addStretch(1);
    topRow->addWidget(m_zoomLabel);
    outer->addLayout(topRow);

    auto *controlRow = new QHBoxLayout();
    controlRow->setContentsMargins(12, 4, 12, 10);
    controlRow->setSpacing(2);

    auto addButton = [this, controlRow](CuqTheme::Glyph glyph, const QString &tip) {
        auto *button = new CuqIconButton(glyph, tip, this);
        controlRow->addWidget(button);
        return button;
    };
    auto addDivider = [this, controlRow]() {
        auto *divider = new QFrame(this);
        divider->setFixedSize(1, 20);
        divider->setStyleSheet(QStringLiteral("background-color: #332d26; border: none;"));
        controlRow->addSpacing(5);
        controlRow->addWidget(divider);
        controlRow->addSpacing(5);
    };

    auto *previous = addButton(CuqTheme::Glyph::Previous, tr("Previous image  (Left)"));
    auto *next = addButton(CuqTheme::Glyph::Next, tr("Next image  (Right)"));
    addDivider();
    auto *zoomOut = addButton(CuqTheme::Glyph::ZoomOut, tr("Zoom out  (-)"));
    auto *zoomIn = addButton(CuqTheme::Glyph::ZoomIn, tr("Zoom in  (+)"));
    auto *fit = addButton(CuqTheme::Glyph::Fit, tr("Fit to window  (Ctrl+0)"));
    addDivider();
    auto *rotate = addButton(CuqTheme::Glyph::Rotate, tr("Rotate right  (R)"));
    controlRow->addStretch(1);
    auto *info = addButton(CuqTheme::Glyph::Info, tr("Image information  (I)"));
    m_slideshowButton = addButton(CuqTheme::Glyph::Play, tr("Start slideshow  (Space)"));
    m_slideshowButton->setCheckable(true);
    m_menuButton = addButton(CuqTheme::Glyph::Menu, tr("More actions"));
    outer->addLayout(controlRow);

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
    m_titleLabel->setText(metrics.elidedText(fileName, Qt::ElideMiddle, 430));
    m_titleLabel->setToolTip(fileName);
    m_metaLabel->setText(meta);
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
    scale = qBound<qreal>(0.42, scale, 1.25);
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

    // Cue keeps its canvas black and lets one quiet spotlight pick out the active control.
    // Here the warm bloom sits behind the actions and fades to true black at the edges.
    QRadialGradient bloom(QPointF(width() * 0.5, height() * 0.36),
                          qMin(width(), height()) * 0.46);
    bloom.setColorAt(0.0, QColor(0x28, 0x1a, 0x10));
    bloom.setColorAt(0.44, QColor(0x11, 0x0d, 0x09));
    bloom.setColorAt(1.0, QColor(0x06, 0x06, 0x06));
    painter.fillRect(rect(), bloom);

    painter.save();
    painter.setPen(QPen(QColor(255, 239, 218, 17), 1));
    for (int x = 14; x < width(); x += 28)
        for (int y = 14; y < height(); y += 28)
            painter.drawPoint(x, y);
    painter.restore();

    qreal scale = 1.0;
    QPointF origin;
    transformForSize(width(), height(), scale, origin);
    painter.translate(origin);
    painter.scale(scale, scale);
    m_hits.clear();

    if (m_dragActive) {
        painter.fillRect(QRectF(0, 0, DesignWidth, DesignHeight), QColor(5, 5, 5, 205));
        QPen dragPen(CuqTheme::accent(), 2, Qt::DashLine);
        painter.setPen(dragPen);
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(QRectF(28, 28, DesignWidth - 56, DesignHeight - 56), 10, 10);
        drawCenteredText(painter, QRectF(0, 306, DesignWidth, 76), CuqTheme::pixelFont(50),
                         tr("drop to open."), CuqTheme::ink());
        drawCenteredText(painter, QRectF(0, 390, DesignWidth, 26), CuqTheme::readableFont(14),
                         tr("release the image and it lands right here."), CuqTheme::muted());
        return;
    }

    const auto record = [this](int id, const QRectF &rect) { m_hits.append({ id, rect }); };

    // Micro-labels borrowed from the Cue site's hardware-like typography.
    painter.setFont(CuqTheme::pixelFont(9));
    painter.setPen(QColor(0x68, 0x62, 0x59));
    painter.drawText(QRectF(28, 20, 180, 20), Qt::AlignLeft | Qt::AlignVCenter,
                     QStringLiteral("CUQ / 1.0"));
    painter.setPen(QColor(0x78, 0x71, 0x67));
    painter.drawText(QRectF(DesignWidth - 196, 20, 168, 20),
                     Qt::AlignRight | Qt::AlignVCenter, QStringLiteral("LOCAL / OFFLINE"));
    painter.fillRect(QRectF(DesignWidth - 204, 28, 5, 5), CuqTheme::accent());

    if (m_canClose) {
        const QRectF closeRect(1126, 14, 32, 32);
        if (m_hover == 5) {
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(0x20, 0x1b, 0x16));
            painter.drawRoundedRect(closeRect, 5, 5);
        }
        CuqTheme::drawGlyph(painter, closeRect, CuqTheme::Glyph::Close,
                           m_hover == 5 ? CuqTheme::accent() : CuqTheme::muted());
        record(5, closeRect);
    }

    // Wordmark: cuq in warm white, followed by an amber full stop.
    QFont brandFont = CuqTheme::pixelFont(152);
    brandFont.setLetterSpacing(QFont::AbsoluteSpacing, 4.0);
    const QFontMetricsF brandMetrics(brandFont);
    const QString brandWord = QStringLiteral("cuq");
    const QString brandDot = QStringLiteral(".");
    const qreal brandWidth = brandMetrics.horizontalAdvance(brandWord);
    const qreal dotWidth = brandMetrics.horizontalAdvance(brandDot);
    const qreal brandStart = (DesignWidth - brandWidth - dotWidth) / 2.0;
    const qreal brandBaseline = 151.0;
    painter.setFont(brandFont);
    painter.setPen(CuqTheme::ink());
    painter.drawText(QPointF(brandStart, brandBaseline), brandWord);
    painter.setPen(CuqTheme::accent());
    painter.drawText(QPointF(brandStart + brandWidth, brandBaseline), brandDot);

    drawCenteredText(painter, QRectF(0, 169, DesignWidth, 32), CuqTheme::pixelFont(20),
                     tr("the image is the interface."), QColor(0xc9, 0xc4, 0xba));

    // Three quiet chips, borrowed from Cue's hero language.
    const QFont chipFont = CuqTheme::pixelFont(14);
    const QFontMetricsF chipMetrics(chipFont);
    const QStringList chips = { tr("free"), tr("open source"), tr("windows") };
    const qreal chipGap = 10.0;
    qreal chipsWidth = 0.0;
    for (const QString &chip : chips)
        chipsWidth += chipMetrics.horizontalAdvance(chip) + 30.0;
    chipsWidth += chipGap * (chips.size() - 1);
    qreal chipX = (DesignWidth - chipsWidth) / 2.0;
    const qreal chipY = 215.0;
    for (const QString &chip : chips) {
        const qreal chipWidth = chipMetrics.horizontalAdvance(chip) + 30.0;
        const QRectF chipRect(chipX, chipY, chipWidth, 30.0);
        painter.setPen(QPen(QColor(0x3b, 0x38, 0x33), 1));
        painter.setBrush(QColor(10, 10, 9, 150));
        painter.drawRoundedRect(chipRect, 2, 2);
        drawCenteredText(painter, chipRect, chipFont, chip, QColor(0xd5, 0xd0, 0xc6));
        chipX += chipWidth + chipGap;
    }

    // Open and settings actions.
    const QRectF openRect(342, 267, 340, 46);
    const QRectF settingsRect(694, 267, 144, 46);
    if (m_pressed == 1)
        painter.setBrush(QColor(0x3c, 0x27, 0x16));
    else if (m_hover == 1)
        painter.setBrush(QColor(0x31, 0x20, 0x12));
    else
        painter.setBrush(QColor(0x1d, 0x14, 0x0d));
    painter.setPen(QPen(m_hover == 1 || m_pressed == 1 ? CuqTheme::accentSoft()
                                                       : QColor(0xb9, 0x7d, 0x4b), 1));
    painter.drawRoundedRect(openRect, 3, 3);
    drawCenteredText(painter, openRect, CuqTheme::pixelFont(20), tr("open image"),
                     m_hover == 1 ? CuqTheme::accentSoft() : CuqTheme::accent());
    const QFont shortcutFont = CuqTheme::readableFont(11);
    drawCenteredText(painter, QRectF(openRect.right() - 78, openRect.top(), 68, openRect.height()),
                     shortcutFont, QStringLiteral("CTRL O"), QColor(0xb4, 0x8a, 0x63));
    record(1, openRect);

    painter.setPen(QPen(m_hover == 2 || m_pressed == 2 ? CuqTheme::accent() : QColor(0x35, 0x32, 0x2d), 1));
    painter.setBrush(m_pressed == 2 ? QColor(0x24, 0x1a, 0x10)
                                    : (m_hover == 2 ? QColor(0x17, 0x12, 0x0d) : QColor(9, 9, 9, 150)));
    painter.drawRoundedRect(settingsRect, 3, 3);
    drawCenteredText(painter, settingsRect, CuqTheme::pixelFont(15), tr("settings"),
                     m_hover == 2 ? CuqTheme::accent() : QColor(0xc5, 0xc0, 0xb6));
    record(2, settingsRect);

    drawCenteredText(painter, QRectF(0, 331, DesignWidth, 24), CuqTheme::readableFont(13),
                     tr("or drop a file anywhere"), QColor(0x82, 0x7c, 0x73));

    painter.setPen(CuqTheme::hairline());
    painter.drawLine(QPointF(220, 378), QPointF(960, 378));

    // Local, private image history.
    drawCenteredText(painter, QRectF(220, 394, 220, 22), CuqTheme::pixelFont(15),
                     tr("recent"), CuqTheme::accent());
    drawCenteredText(painter, QRectF(780, 394, 180, 22), CuqTheme::readableFont(12),
                     tr("local history"), QColor(0x6f, 0x6a, 0x62));

    if (m_recentPaths.isEmpty()) {
        const QRectF emptyRect(220, 428, 740, 126);
        QPen emptyPen(QColor(0x2d, 0x2a, 0x26), 1, Qt::DashLine);
        painter.setPen(emptyPen);
        painter.setBrush(QColor(9, 9, 9, 130));
        painter.drawRoundedRect(emptyRect, 3, 3);
        drawCenteredText(painter, QRectF(220, 452, 740, 30), CuqTheme::pixelFont(19),
                         tr("nothing here yet."), QColor(0xcf, 0xca, 0xc0));
        drawCenteredText(painter, QRectF(220, 490, 740, 24), CuqTheme::readableFont(12),
                         tr("open an image and it will show up here next time."), QColor(0x77, 0x72, 0x6a));
    } else {
        const QFont fileNameFont = CuqTheme::cleanFont(14, true);
        const QFont pathFont = CuqTheme::readableFont(11);
        const QFont indexFont = CuqTheme::pixelFont(13);
        const QFont arrowFont = CuqTheme::pixelFont(14);
        for (int i = 0; i < m_recentPaths.size(); ++i) {
            const QRectF rowRect(220, 428 + i * 50, 740, 44);
            const int id = 100 + i;
            const bool hot = (m_hover == id);
            painter.setPen(QPen(hot ? QColor(0x6a, 0x4c, 0x31) : QColor(0x22, 0x20, 0x1d), 1));
            painter.setBrush(hot ? QColor(0x16, 0x12, 0x0e) : QColor(0x0d, 0x0d, 0x0c));
            painter.drawRoundedRect(rowRect, 3, 3);

            const QString path = m_recentPaths.at(i);
            const QFileInfo info(path);
            drawCenteredText(painter, QRectF(rowRect.left() + 14, rowRect.top(), 32, rowRect.height()),
                             indexFont, QStringLiteral("%1").arg(i + 1, 2, 10, QLatin1Char('0')),
                             hot ? CuqTheme::accent() : QColor(0x93, 0x6d, 0x4c));

            const QRectF textRect(rowRect.left() + 58, rowRect.top() + 5, rowRect.width() - 112, 34);
            painter.save();
            painter.setFont(fileNameFont);
            painter.setPen(hot ? CuqTheme::ink() : QColor(0xe2, 0xde, 0xd5));
            const QFontMetrics nameMetrics(fileNameFont);
            painter.drawText(QRectF(textRect.left(), textRect.top(), textRect.width(), 18),
                             Qt::AlignLeft | Qt::AlignVCenter,
                             nameMetrics.elidedText(info.fileName(), Qt::ElideMiddle,
                                                    int(textRect.width())));
            painter.setFont(pathFont);
            painter.setPen(QColor(0x78, 0x73, 0x6b));
            const QFontMetrics pathMetrics(pathFont);
            const QString parentPath = QDir::toNativeSeparators(info.absolutePath());
            painter.drawText(QRectF(textRect.left(), textRect.top() + 18, textRect.width(), 16),
                             Qt::AlignLeft | Qt::AlignVCenter,
                             pathMetrics.elidedText(parentPath, Qt::ElideMiddle,
                                                    int(textRect.width())));
            painter.restore();

            drawCenteredText(painter, QRectF(rowRect.right() - 48, rowRect.top(), 34, rowRect.height()),
                             arrowFont, QStringLiteral("->"),
                             hot ? CuqTheme::accent() : QColor(0x5f, 0x58, 0x4e));
            record(id, rowRect);
        }
    }

    painter.setPen(CuqTheme::hairline());
    painter.drawLine(QPointF(220, 646), QPointF(960, 646));

    QFont keysFont = CuqTheme::readableFont(12);
    keysFont.setLetterSpacing(QFont::AbsoluteSpacing, 0.25);
    drawCenteredText(painter, QRectF(160, 656, 860, 22), keysFont,
                     tr("left / right  browse     scroll  zoom     ctrl+o  open"),
                     QColor(0x91, 0x8b, 0x81));

    drawCenteredText(painter, QRectF(220, 691, 430, 18), CuqTheme::readableFont(11),
                     tr("an unofficial, pixel-styled qView derivative"), QColor(0x5d, 0x59, 0x53));

    const QFont linkFont = CuqTheme::pixelFont(13);
    const QFontMetricsF linkMetrics(linkFont);
    const QString aboutText = tr("about");
    const QString sourceText = tr("source");
    const qreal aboutWidth = linkMetrics.horizontalAdvance(aboutText);
    const qreal sourceWidth = linkMetrics.horizontalAdvance(sourceText);
    const qreal linkY = 691.0;
    const qreal sourceX = 960.0 - sourceWidth;
    const qreal aboutX = sourceX - 26.0 - aboutWidth;
    drawCenteredText(painter, QRectF(aboutX, linkY, aboutWidth + 8, 18), linkFont, aboutText,
                     m_hover == 3 ? CuqTheme::accent() : QColor(0x9a, 0x94, 0x89));
    drawCenteredText(painter, QRectF(sourceX, linkY, sourceWidth + 8, 18), linkFont, sourceText,
                     m_hover == 4 ? CuqTheme::accent() : QColor(0x9a, 0x94, 0x89));
    record(3, QRectF(aboutX, linkY - 2, aboutWidth + 8, 22));
    record(4, QRectF(sourceX, linkY - 2, sourceWidth + 8, 22));
}

void CuqHome::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragActive)
        return;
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
    m_pressed = hitAt(eventPoint(event));
    update();
    event->accept();
}

void CuqHome::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || m_dragActive) {
        QWidget::mouseReleaseEvent(event);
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
