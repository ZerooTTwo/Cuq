#include "qvaboutdialog.h"

#include "cuqtheme.h"
#include "qvapplication.h"

#include <QDialogButtonBox>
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
    QPalette pal = label->palette();
    pal.setColor(QPalette::WindowText, color);
    label->setPalette(pal);
    label->setStyleSheet(QStringLiteral("background: transparent; color: %1;").arg(color.name()));
    label->setWordWrap(true);
    return label;
}

QFrame *makeRule(QWidget *parent)
{
    auto *rule = new QFrame(parent);
    rule->setFixedHeight(1);
    rule->setStyleSheet(QStringLiteral("background: #2a2723; border: none;"));
    return rule;
}
}

QVAboutDialog::QVAboutDialog(double givenLatestVersionNum, QWidget *parent)
    : QDialog(parent), latestVersionNum(givenLatestVersionNum)
{
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags((windowFlags() & ~Qt::WindowContextHelpButtonHint) | Qt::CustomizeWindowHint);
    setWindowModality(Qt::WindowModal);
    setWindowTitle(tr("About Cuq"));
    setFixedSize(560, 500);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(48, 172, 48, 28);
    layout->setSpacing(0);

    auto *tagline = makeLabel(tr("the image is the interface."), CuqTheme::pixelFont(15),
                              QColor(QStringLiteral("#ffb066")), this);
    layout->addWidget(tagline);
    layout->addSpacing(20);

    auto *headline = makeLabel(tr("a quiet place for every frame."), CuqTheme::cleanFont(24, true),
                               CuqTheme::ink(), this);
    layout->addWidget(headline);
    layout->addSpacing(14);

    auto *version = makeLabel(tr("Cuq 1.0  /  the pixel-styled qView derivative"), CuqTheme::readableFont(11),
                              CuqTheme::muted(), this);
    layout->addWidget(version);
    layout->addSpacing(10);

    auto *description = makeLabel(
            tr("Fast, local image viewing with fit, zoom, rotation, animated frames, "
               "slideshows and a clean fullscreen viewing mode. Built on the open-source "
               "qView engine by jurplel and contributors."),
            CuqTheme::cleanFont(12), CuqTheme::ink(), this);
    description->setStyleSheet(QStringLiteral("background: transparent; color: #d6d1c7;"));
    layout->addWidget(description);
    layout->addSpacing(22);
    layout->addWidget(makeRule(this));
    layout->addSpacing(18);

    auto *credits = makeLabel(
            tr("Qt %1 (%2)  /  GPLv3  /  original qView (c) jurplel and contributors<br>"
               "<a style='color:#ffb066; text-decoration:none;' href='https://github.com/ZerooTTwo/Cuq'>github.com/ZerooTTwo/Cuq</a>"
               "&nbsp;&nbsp; · &nbsp;&nbsp;"
               "<a style='color:#ffb066; text-decoration:none;' href='https://github.com/jurplel/qView'>upstream qView</a>")
                    .arg(QT_VERSION_STR, QSysInfo::buildCpuArchitecture()),
            CuqTheme::pixelFont(10), CuqTheme::muted(), this);
    credits->setTextFormat(Qt::RichText);
    credits->setTextInteractionFlags(Qt::TextBrowserInteraction);
    credits->setOpenExternalLinks(true);
    layout->addWidget(credits);
    layout->addSpacing(8);

    statusLabel = makeLabel(QString(), CuqTheme::pixelFont(10), CuqTheme::faint(), this);
    layout->addWidget(statusLabel);
    layout->addStretch(1);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    buttons->button(QDialogButtonBox::Close)->setText(tr("close"));
    buttons->button(QDialogButtonBox::Close)->setCursor(Qt::PointingHandCursor);
    buttons->button(QDialogButtonBox::Close)->setMinimumSize(118, 38);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);

    updateText();
}

QVAboutDialog::~QVAboutDialog() = default;

void QVAboutDialog::updateText()
{
    if (!statusLabel)
        return;
    if (latestVersionNum > VERSION) {
        statusLabel->setText(tr("a newer version, %1, is available")
                                     .arg(QString::number(latestVersionNum, 'f', 1)));
    } else {
        statusLabel->setText(tr("this build is ready to view."));
    }
}

void QVAboutDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.fillRect(rect(), QColor(QStringLiteral("#060606")));
    QRadialGradient glow(QPointF(width() * 0.3, 30), width() * 0.85);
    glow.setColorAt(0.0, QColor(255, 176, 102, 34));
    glow.setColorAt(0.54, QColor(255, 176, 102, 10));
    glow.setColorAt(1.0, QColor(0, 0, 0, 0));
    painter.fillRect(QRect(0, 0, width(), 170), glow);

    QFont font = CuqTheme::pixelFont(82);
    font.setLetterSpacing(QFont::AbsoluteSpacing, 3.0);
    painter.setFont(font);
    const int baseline = 124;
    const QFontMetricsF metrics(font);
    const qreal widthCuq = metrics.horizontalAdvance(QStringLiteral("cuq"));
    painter.setPen(CuqTheme::ink());
    painter.drawText(QPointF(44, baseline), QStringLiteral("cuq"));
    painter.setPen(CuqTheme::accent());
    painter.drawText(QPointF(44 + widthCuq, baseline), QStringLiteral("."));

    painter.setFont(CuqTheme::pixelFont(9));
    painter.setPen(CuqTheme::faint());
    painter.drawText(QPointF(width() - 142, 48), QStringLiteral("LOCAL / OFFLINE"));
    painter.drawLine(48, 168, width() - 48, 168);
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
