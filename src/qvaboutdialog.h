#ifndef QVABOUTDIALOG_H
#define QVABOUTDIALOG_H

#include <QDialog>
#include <QtNetwork>

class QLabel;
class QPushButton;
class CuqTitleBar;

class QVAboutDialog : public QDialog
{
    Q_OBJECT

public:
    explicit QVAboutDialog(double latestVersionNum = -1.0, QWidget *parent = nullptr);
    ~QVAboutDialog() override;

    void updateText();

    double getLatestVersionNum() const;
    void setLatestVersionNum(double value);

private:
    double latestVersionNum;
    QLabel *statusLabel = nullptr;

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    CuqTitleBar *m_titleBar = nullptr;
    QPushButton *m_closeButton = nullptr;
};

#endif // QVABOUTDIALOG_H
