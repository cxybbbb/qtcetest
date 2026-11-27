#ifndef QTCALCULATOR_HISTORYWIDGET_H
#define QTCALCULATOR_HISTORYWIDGET_H

#include <QWidget>
#include <QString>

class QListWidget;

class HistoryWidget : public QWidget
{
public:
    explicit HistoryWidget(QWidget *parent = nullptr);

    void addEntry(const QString &expression, const QString &result);
    void setMaximumEntryCount(int count);
    int maximumEntryCount() const;
    int entryCount() const;
    void clearEntries();

private:
    void trimEntries();

    QListWidget *m_historyList;
    int m_maximumEntryCount;
};

#endif
