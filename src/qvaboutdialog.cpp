#include "qvaboutdialog.h"

#include "cuqtheme.h"
#include "cuqwidgets.h"
#include "qvapplication.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QSysInfo>
#include <QVBoxLayout>

namespace
{
QLabel *makeLabel(const QString &text, const QFont &font, const QColor &color, QWidget *parent)
{
    auto *label = new QLabel(text, parent);
    label->setFont(font);
    label->setStyleSheet(QStringLiteral("background: transparent; color: %1; border: none;")
                                 .arg(color.name()));
    label->setWordWrap(true);
    return label;
}

QFrame *makeRule(QWidget *parent)
{
    auto *rule = new QFrame(parent);
    rule->setFixedHeight(1);
    rule->setStyleSheet(QStringLiteral("background: #1f1f1f; border: none;"));
    return rule;
}

QFrame *makeFeature(const QString &number, const QString &title, const QString &body, QWidget *parent)
{
    auto *card = new QFrame(parent);
    card->setObjectName(QStringLiteral("cuqFeature"));
    card->setFixedHeight(86);
    card->setStyleSheet(QStringLiteral(
            "QFrame#cuqFeature { background-color: #050505; border: 1px solid #1c1c1c;"
            " border-radius: 5px; }"
            "QFrame#cuqFeature QLabel { background: transparent; border: none; }"));
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(14, 10, 14, 9);
    layout->setSpacing(3);
    layout->addWidget(makeLabel(number, CuqTheme::pixelFont(8), CuqTheme::muted(), card));
    layout->addWidget(makeLabel(title, CuqTheme::cleanFont(13, true), CuqTheme::ink(), card));
    layout->addWidget(makeLabel(body, CuqTheme::cleanFont(11), QColor(0x7c, 0x7c, 0x7c), card));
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
    setFixedSize(720, 520);

    m_titleBar = new CuqTitleBar(this);
    m_titleBar->setDialogMode(true);
    m_titleBar->setSubtitle(tr("about cuq"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(42, 64, 42, 22);
    layout->setSpacing(0);

    auto *hero = new QHBoxLayout();
    hero->setSpacing(24);
    auto *brand = makeLabel(QStringLiteral("cuq."), CuqTheme::pixelFont(74), CuqTheme::ink(), this);
    brand->setWordWrap(false);
    brand->setFixedSize(258, 112);
    brand->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    hero->addWidget(brand);

    auto *heroCopy = new QVBoxLayout();
    heroCopy->setSpacing(0);
    heroCopy->addWidget(makeLabel(tr("ABOUT / LOCAL-FIRST"), CuqTheme::pixelFont(8),
                                  QColor(0x7c, 0x7c, 0x7c), this));
    heroCopy->addSpacing(10);
    heroCopy->addWidget(makeLabel(tr("a quiet place\nfor every frame."),
                                  CuqTheme::cleanFont(21, true), CuqTheme::ink(), this));
    heroCopy->addSpacing(8);
    heroCopy->addWidget(makeLabel(tr("no library. no account. no upload."),
                                  CuqTheme::cleanFont(11), CuqTheme::muted(), this));
    heroCopy->addStretch(1);
    hero->addLayout(heroCopy, 1);
    layout->addLayout(hero);

    layout->addSpacing(10);
    layout->addWidget(makeRule(this));
    layout->addSpacing(14);

    auto *specRow = new QHBoxLayout();
    specRow->setSpacing(12);
    auto *versionChip = makeLabel(tr("CUQ 1.0"), CuqTheme::cleanFont(10), QColor(0xd8, 0xd8, 0xd8), this);
    versionChip->setWordWrap(false);
    versionChip->setStyleSheet(QStringLiteral(
            "background-color: #090909; color: #d8d8d8; border: 1px solid #2d2d2d;"
            " border-radius: 3px; padding: 2px 8px;"));
    specRow->addWidget(versionChip);
    specRow->addWidget(makeLabel(QStringLiteral("QT %1  /  %2")
                                         .arg(QStringLiteral(QT_VERSION_STR),
                                              QSysInfo::buildCpuArchitecture().toUpper()),
                                 CuqTheme::pixelFont(8), CuqTheme::faint(), this));
    specRow->addStretch(1);
    statusLabel = makeLabel(QString(), CuqTheme::cleanFont(10), CuqTheme::faint(), this);
    statusLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    statusLabel->setWordWrap(false);
    specRow->addWidget(statusLabel);
    layout->addLayout(specRow);

    layout->addSpacing(13);
    layout->addWidget(makeLabel(
            tr("Fast, local image viewing with fit, zoom, rotation, animated frames and slideshows. "
               "A Cue-inspired monochrome interface on top of the open-source qView engine."),
            CuqTheme::cleanFont(13), QColor(0xbb, 0xbb, 0xbb), this));
    layout->addSpacing(15);

    auto *features = new QHBoxLayout();
    features->setSpacing(10);
    features->addWidget(makeFeature(tr("01 / VIEW"), tr("look closer."),
                                    tr("fit, zoom, rotate, frame by frame."), this));
    features->addWidget(makeFeature(tr("02 / FLOW"), tr("move quickly."),
                                    tr("browse a folder, or let a slideshow run."), this));
    features->addWidget(makeFeature(tr("03 / FOCUS"), tr("stay in frame."),
                                    tr("fullscreen with a small HUD that steps aside."), this));
    layout->addLayout(features);
    layout->addSpacing(14);

    auto *credits = makeLabel(
            tr("built on the open-source qView engine by jurplel and contributors.<br>"
               "<a style='color:#cfcfcf; text-decoration:none;' href='https://github.com/ZerooTTwo/Cuq'>github.com/ZerooTTwo/Cuq</a>"
               "&nbsp;&nbsp; / &nbsp;&nbsp;"
               "<a style='color:#cfcfcf; text-decoration:none;' href='https://github.com/jurplel/qView'>upstream qView</a>"),
            CuqTheme::cleanFont(10), CuqTheme::faint(), this);
    credits->setTextFormat(Qt::RichText);
    credits->setTextInteractionFlags(Qt::TextBrowserInteraction);
    credits->setOpenExternalLinks(true);
    layout->addWidget(credits);
    layout->addStretch(1);

    auto *footer = new QHBoxLayout();
    footer->setSpacing(7);
    auto *offlineDot = new QFrame(this);
    offlineDot->setFixedSize(4, 4);
    offlineDot->setStyleSheet(QStringLiteral("background-color: #bdbdbd; border: none; border-radius: 2px;"));
    footer->addWidget(offlineDot);
    footer->addWidget(makeLabel(QStringLiteral("LOCAL / OFFLINE"), CuqTheme::pixelFont(8),
                                CuqTheme::faint(), this));
    footer->addStretch(1);
    m_closeButton = new QPushButton(tr("close"), this);
    m_closeButton->setObjectName(QStringLiteral("cuqClose"));
    m_closeButton->setCursor(Qt::PointingHandCursor);
    m_closeButton->setFixedSize(94, 32);
    m_closeButton->setStyleSheet(QStringLiteral(
            "QPushButton#cuqClose { background-color: #0a0a0a; color: #dedede;"
            " border: 1px solid #303030; border-radius: 4px; padding: 0;"
            " font-family: 'Cue Clean'; font-size: 11px; min-width: 0; }"
            "QPushButton#cuqClose:hover { background-color: #171717; border-color: #f0f0f0;"
            " color: #ffffff; }"
            "QPushButton#cuqClose:pressed { background-color: #242424; }"));
    connect(m_closeButton, &QPushButton::clicked, this, &QDialog::accept);
    m_closeButton->move(width() - 42 - m_closeButton->width(),
                        height() - 22 - m_closeButton->height());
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
    if (m_closeButton)
        m_closeButton->move(width() - 42 - m_closeButton->width(),
                            height() - 22 - m_closeButton->height());
}

void QVAboutDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(), QColor(0x00, 0x00, 0x00));
    painter.setPen(QColor(0x1c, 0x1c, 0x1c));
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
