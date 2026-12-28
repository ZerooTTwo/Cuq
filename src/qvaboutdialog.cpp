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
            " border-radius: 0px; }"
            "QFrame#cuqFeature QLabel { background: transparent; border: none; }"));
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(14, 10, 14, 9);
    layout->setSpacing(3);
    layout->addWidget(makeLabel(number, CuqTheme::pixelUiFont(10), CuqTheme::muted(), card));
    layout->addWidget(makeLabel(title, CuqTheme::pixelUiFont(13, true), CuqTheme::ink(), card));
    layout->addWidget(makeLabel(body, CuqTheme::pixelUiFont(11), QColor(0x8a, 0x8a, 0x8a), card));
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
    setWindowTitle(QStringLiteral("关于 Cuq"));
    setFixedSize(720, 520);

    m_titleBar = new CuqTitleBar(this);
    m_titleBar->setDialogMode(true);
    m_titleBar->setSubtitle(QStringLiteral("关于 Cuq"));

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
    heroCopy->addWidget(makeLabel(QStringLiteral("关于 / 本地优先"), CuqTheme::pixelUiFont(10),
                                  QColor(0x7c, 0x7c, 0x7c), this));
    heroCopy->addSpacing(10);
    heroCopy->addWidget(makeLabel(QStringLiteral("安放每一帧的\n安静角落。"),
                                  CuqTheme::pixelUiFont(21, true), CuqTheme::ink(), this));
    heroCopy->addSpacing(8);
    heroCopy->addWidget(makeLabel(QStringLiteral("无图库。无账号。不上传。"),
                                  CuqTheme::pixelUiFont(11), CuqTheme::muted(), this));
    heroCopy->addStretch(1);
    hero->addLayout(heroCopy, 1);
    layout->addLayout(hero);

    layout->addSpacing(10);
    layout->addWidget(makeRule(this));
    layout->addSpacing(14);

    auto *specRow = new QHBoxLayout();
    specRow->setSpacing(12);
    auto *versionChip = makeLabel(QStringLiteral("Cuq 1.0"), CuqTheme::pixelUiFont(11), QColor(0xd8, 0xd8, 0xd8), this);
    versionChip->setWordWrap(false);
    versionChip->setStyleSheet(QStringLiteral(
            "background-color: #090909; color: #d8d8d8; border: 1px solid #2d2d2d;"
            " border-radius: 0px; padding: 2px 8px;"));
    specRow->addWidget(versionChip);
    specRow->addWidget(makeLabel(QStringLiteral("QT %1  /  %2")
                                         .arg(QStringLiteral(QT_VERSION_STR),
                                              QSysInfo::buildCpuArchitecture().toUpper()),
                                 CuqTheme::pixelFont(8), CuqTheme::faint(), this));
    specRow->addStretch(1);
    statusLabel = makeLabel(QString(), CuqTheme::pixelUiFont(11), CuqTheme::faint(), this);
    statusLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    statusLabel->setWordWrap(false);
    specRow->addWidget(statusLabel);
    layout->addLayout(specRow);

    layout->addSpacing(13);
    layout->addWidget(makeLabel(
            QStringLiteral("快速、本地的图片查看器：适应窗口、缩放、旋转、逐帧动画与幻灯片播放。"
                           "基于开源 qView 引擎，呈现 Cue 风格的像素单色界面，"
                           "并可接管 Windows 图片打开方式。"),
            CuqTheme::pixelUiFont(12), QColor(0xc0, 0xc0, 0xc0), this));
    layout->addSpacing(15);

    auto *features = new QHBoxLayout();
    features->setSpacing(10);
    features->addWidget(makeFeature(QStringLiteral("01 / 查看"), QStringLiteral("贴近细节。"),
                                    QStringLiteral("适应、缩放、旋转，逐帧查看。"), this));
    features->addWidget(makeFeature(QStringLiteral("02 / 浏览"), QStringLiteral("快速浏览。"),
                                    QStringLiteral("翻阅整个文件夹，或让幻灯片自动播放。"), this));
    features->addWidget(makeFeature(QStringLiteral("03 / 专注"), QStringLiteral("专注于画面。"),
                                    QStringLiteral("全屏时隐藏边框，小工具条会在需要时出现。"), this));
    layout->addLayout(features);
    layout->addSpacing(14);

    auto *credits = makeLabel(
            QStringLiteral("基于 jurplel 与贡献者的开源 qView 引擎构建。<br>"
               "<a style='color:#cfcfcf; text-decoration:none;' href='https://github.com/ZerooTTwo/Cuq'>github.com/ZerooTTwo/Cuq</a>"
               "&nbsp;&nbsp; / &nbsp;&nbsp;"
               "<a style='color:#cfcfcf; text-decoration:none;' href='https://github.com/jurplel/qView'>上游 qView</a>"),
            CuqTheme::pixelUiFont(11), CuqTheme::faint(), this);
    credits->setTextFormat(Qt::RichText);
    credits->setTextInteractionFlags(Qt::TextBrowserInteraction);
    credits->setOpenExternalLinks(true);
    layout->addWidget(credits);
    layout->addStretch(1);

    auto *footer = new QHBoxLayout();
    footer->setSpacing(7);
    auto *offlineDot = new QFrame(this);
    offlineDot->setFixedSize(4, 4);
    offlineDot->setStyleSheet(QStringLiteral("background-color: #bdbdbd; border: none; border-radius: 0px;"));
    footer->addWidget(offlineDot);
    footer->addWidget(makeLabel(QStringLiteral("本地 / 离线"), CuqTheme::pixelUiFont(10),
                                CuqTheme::faint(), this));
    footer->addStretch(1);
    m_closeButton = new QPushButton(QStringLiteral("关闭"), this);
    m_closeButton->setFont(CuqTheme::pixelUiFont(12));
    m_closeButton->setObjectName(QStringLiteral("cuqClose"));
    m_closeButton->setCursor(Qt::PointingHandCursor);
    m_closeButton->setFixedSize(94, 32);
    m_closeButton->setStyleSheet(QStringLiteral(
            "QPushButton#cuqClose { background-color: #0a0a0a; color: #dedede;"
            " border: 1px solid #303030; border-radius: 0px; padding: 0; min-width: 0; }"
            "QPushButton#cuqClose:hover { background-color: #f2f2f2; border-color: #f2f2f2;"
            " color: #050505; }"
            "QPushButton#cuqClose:pressed { background-color: #bdbdbd; color: #050505; }"));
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
        statusLabel->setText(QStringLiteral("有新版本 %1 可用")
                                     .arg(QString::number(latestVersionNum, 'f', 1)));
    } else {
        statusLabel->setText(QStringLiteral("此版本已可查看。"));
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
