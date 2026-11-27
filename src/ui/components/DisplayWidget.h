#ifndef QTCALCULATOR_DISPLAYWIDGET_H
#define QTCALCULATOR_DISPLAYWIDGET_H

#include <QWidget>
#include <QString>

class QLabel;

class DisplayWidget : public QWidget
{
public:
    explicit DisplayWidget(QWidget *parent = nullptr);

    void setDisplayText(const QString &text);
    void setStatusText(const QString &text);

private:
    QLabel *m_displayLabel;
    QLabel *m_statusLabel;
};

#endif
