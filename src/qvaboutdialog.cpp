#include "qvaboutdialog.h"

#include "cuqtheme.h"
#include "cuqwidgets.h"
#include "qvapplication.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QRadialGradient>
#include <QVBoxLayout>

namespace
{
QLabel *makeLabel(const QString &text, const QFont &font, const QColor &color, QWidget *parent)
{
    auto *label = new QLabel(text, parent);
    label->setFont(font);
    label->setStyleSheet(QStringLiteral("background: transparent; color: %1;").arg(color.name()));
    label->setWordWrap(true);
    return label;
}

QFrame *makeRule(QWidget *parent)
{
    auto *rule = new QFrame(parent);
    rule->setFixedHeight(1);
    rule->setStyleSheet(QStringLiteral("background: #28241f; border: none;"));
    return rule;
}

QFrame *makeFeature(const QString &number, const QString &title, const QString &body, QWidget *parent)
{
    auto *card = new QFrame(parent);
    card->setObjectName(QStringLiteral("cuqFeature"));
    card->setFixedHeight(92);
    card->setStyleSheet(QStringLiteral(
            "QFrame#cuqFeature { background-color: #0b0b0a; border: 1px solid #211e1a;"
            " border-radius: 4px; }"
            "QFrame#cuqFeature QLabel { background: transparent; border: none; }"));
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(14, 10, 14, 10);
    layout->setSpacing(3);
    layout->addWidget(makeLabel(number, CuqTheme::pixelFont(9), CuqTheme::accent(), card));
    layout->addWidget(makeLabel(title, CuqTheme::pixelFont(14), CuqTheme::ink(), card));
    auto *bodyLabel = makeLabel(body, CuqTheme::readableFont(11), QColor(QStringLiteral("#817b72")), card);
    bodyLabel->setWordWrap(true);
    layout->addWidget(bodyLabel);
    layout->addStretch(1);
    return card;
}
}

QVAboutDialog::QVAboutDialog(double givenLatestVersionNum, QWidget *parent)
    : QDialog(parent), latestVersionNum(givenLatestVersionNum)
{
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setWindowModality(Qt::WindowModal);
    setWindowTitle(tr("About Cuq"));
    setFixedSize(720, 540);

    m_titleBar = new CuqTitleBar(this);
    m_titleBar->setDialogMode(true);
    m_titleBar->setSubtitle(tr("about cuq"));
    m_titleBar->setBadge(QStringLiteral("CUQ / 1.0"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(46, 68, 46, 22);
    layout->setSpacing(0);

    // Hero: painted wordmark on the left, editorial heading on the right.
    auto *hero = new QHBoxLayout();
    hero->setSpacing(26);
    auto *brandSpace = new QWidget(this);
    brandSpace->setFixedSize(246, 126);
    hero->addWidget(brandSpace);

    auto *heroCopy = new QVBoxLayout();
    heroCopy->setSpacing(0);
    auto *eyebrow = makeLabel(tr("ABOUT / LOCAL-FIRST"), CuqTheme::pixelFont(10),
                              CuqTheme::accent(), this);
    heroCopy->addWidget(eyebrow);
    heroCopy->addSpacing(10);
    auto *headline = makeLabel(tr("a quiet place\nfor every frame."), CuqTheme::cleanFont(22, true),
                               CuqTheme::ink(), this);
    headline->setStyleSheet(QStringLiteral("background: transparent; color: #f4f2ea; line-height: 110%;"));
    heroCopy->addWidget(headline);
    heroCopy->addSpacing(9);
    heroCopy->addWidget(makeLabel(tr("no library. no account. no upload."),
                                  CuqTheme::readableFont(12), CuqTheme::muted(), this));
    heroCopy->addStretch(1);
    hero->addLayout(heroCopy, 1);
    layout->addLayout(hero);

    layout->addWidget(makeRule(this));
    layout->addSpacing(15);

    auto *specRow = new QHBoxLayout();
    specRow->setSpacing(12);
    auto *versionChip = makeLabel(tr("CUQ 1.0"), CuqTheme::pixelFont(10),
                                  QColor(QStringLiteral("#ffc18a")), this);
    versionChip->setWordWrap(false);
    versionChip->setStyleSheet(QStringLiteral(
            "background-color: rgba(255, 176, 102, 22); color: #ffc18a; border: 1px solid #513a27;"
            " border-radius: 9px; padding: 2px 10px;"));
    specRow->addWidget(versionChip);
    specRow->addWidget(makeLabel(QStringLiteral("QT %1  /  %2")
                                         .arg(QStringLiteral(QT_VERSION_STR),
                                              QSysInfo::buildCpuArchitecture().toUpper()),
                                 CuqTheme::pixelFont(9), CuqTheme::faint(), this));
    specRow->addStretch(1);
    statusLabel = makeLabel(QString(), CuqTheme::pixelFont(9), CuqTheme::faint(), this);
    statusLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    statusLabel->setWordWrap(false);
    specRow->addWidget(statusLabel);
    layout->addLayout(specRow);

    layout->addSpacing(13);
    auto *description = makeLabel(
            tr("Fast, local image viewing with fit, zoom, rotation, animated frames and slideshows. "
               "A Cue-inspired pixel interface on top of the open-source qView engine."),
            CuqTheme::cleanFont(13), QColor(QStringLiteral("#d6d1c7")), this);
    layout->addWidget(description);
    layout->addSpacing(17);

    auto *features = new QHBoxLayout();
    features->setSpacing(10);
    features->addWidget(makeFeature(tr("01 / VIEW"), tr("look closer."),
                                    tr("fit, zoom, rotate, frame by frame."), this));
    features->addWidget(makeFeature(tr("02 / FLOW"), tr("move quickly."),
                                    tr("browse a folder, or let a slideshow run."), this));
    features->addWidget(makeFeature(tr("03 / FOCUS"), tr("stay in frame."),
                                    tr("fullscreen with a HUD that steps aside."), this));
    layout->addLayout(features);
    layout->addSpacing(15);

    auto *credits = makeLabel(
            tr("built on the open-source qView engine by jurplel and contributors.<br>"
               "<a style='color:#ffb066; text-decoration:none;' href='https://github.com/ZerooTTwo/Cuq'>github.com/ZerooTTwo/Cuq</a>"
               "&nbsp;&nbsp; / &nbsp;&nbsp;"
               "<a style='color:#ffb066; text-decoration:none;' href='https://github.com/jurplel/qView'>upstream qView</a>"),
            CuqTheme::readableFont(11), CuqTheme::faint(), this);
    credits->setTextFormat(Qt::RichText);
    credits->setTextInteractionFlags(Qt::TextBrowserInteraction);
    credits->setOpenExternalLinks(true);
    layout->addWidget(credits);
    layout->addStretch(1);

    auto *footer = new QHBoxLayout();
    footer->setSpacing(8);
    auto *offlineDot = new QFrame(this);
    offlineDot->setFixedSize(5, 5);
    offlineDot->setStyleSheet(QStringLiteral("background-color: #ffb066; border: none; border-radius: 1px;"));
    footer->addWidget(offlineDot);
    footer->addWidget(makeLabel(QStringLiteral("LOCAL / OFFLINE"), CuqTheme::pixelFont(9),
                                CuqTheme::faint(), this));
    footer->addStretch(1);
    auto *closeButton = new QPushButton(tr("close"), this);
    closeButton->setObjectName(QStringLiteral("cuqClose"));
    closeButton->setCursor(Qt::PointingHandCursor);
    closeButton->setMinimumSize(118, 36);
    closeButton->setStyleSheet(QStringLiteral(
            "QPushButton#cuqClose { background-color: #17120e; color: #ffb066;"
            " border: 1px solid #a66e3e; border-radius: 3px; padding: 7px 22px;"
            " font-family: 'Cue Omni'; font-size: 14px; min-width: 74px; }"
            "QPushButton#cuqClose:hover { background-color: #2a1b0f; border-color: #ffc996;"
            " color: #ffd4a8; }"
            "QPushButton#cuqClose:pressed { background-color: #392514; }"));
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
    footer->addWidget(closeButton);
    layout->addLayout(footer);

    updateText();
}

QVAboutDialog::~QVAboutDialog() = default;

void QVAboutDialog::updateText()
{
    if (!statusLabel)
        return;
    if (latestVersionNum > VERSION) {
        statusLabel->setText(tr("update %1 available")
                                     .arg(QString::number(latestVersionNum, 'f', 1)));
    } else {
        statusLabel->setText(tr("this build is ready to view."));
    }
}

void QVAboutDialog::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);
    if (m_titleBar)
        m_titleBar->setGeometry(0, 0, width(), CuqTheme::TitleBarHeight);
}

void QVAboutDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);

    painter.fillRect(rect(), QColor(QStringLiteral("#060606")));
    QRadialGradient glow(QPointF(width() * 0.22, 70), width() * 0.7);
    glow.setColorAt(0.0, QColor(255, 176, 102, 32));
    glow.setColorAt(0.5, QColor(255, 176, 102, 9));
    glow.setColorAt(1.0, QColor(6, 6, 6, 0));
    painter.fillRect(rect(), glow);

    painter.save();
    painter.setPen(QPen(QColor(255, 239, 218, 13), 1));
    for (int x = 16; x < width(); x += 24)
        for (int y = 62; y < height(); y += 24)
            painter.drawPoint(x, y);
    painter.restore();

    // The wordmark and its amber full stop are the constant across every surface.
    QFont brandFont = CuqTheme::pixelFont(80);
    brandFont.setLetterSpacing(QFont::AbsoluteSpacing, 2.0);
    const QFontMetricsF brandMetrics(brandFont);
    const int baseline = CuqTheme::TitleBarHeight + 18 + 82;
    painter.setFont(brandFont);
    painter.setPen(CuqTheme::ink());
    const qreal wordWidth = brandMetrics.horizontalAdvance(QStringLiteral("cuq"));
    painter.drawText(QPointF(46, baseline), QStringLiteral("cuq"));
    painter.setPen(CuqTheme::accent());
    painter.drawText(QPointF(46 + wordWidth, baseline), QStringLiteral("."));

    painter.setFont(CuqTheme::pixelFont(15));
    painter.setPen(CuqTheme::accent());
    painter.drawText(QPointF(46, baseline + 26), QStringLiteral("the image is the interface."));

    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setPen(QPen(QColor(0x2a, 0x26, 0x21), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(rect().adjusted(0, 0, -1, -1));
}

double QVAboutDialog::getLatestVersionNum() const
{
    return latestVersionNum;
}

void QVAboutDialog::setLatestVersionNum(double value)
{
    latestVersionNum = value;
    updateText();
}
