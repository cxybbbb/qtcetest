#include "HistoryWidget.h"

#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

HistoryWidget::HistoryWidget(QWidget *parent)
    : QWidget(parent)
    , m_historyList(new QListWidget(this))
    , m_maximumEntryCount(50)
{
    setObjectName(QStringLiteral("historyWidget"));
    m_historyList->setObjectName(QStringLiteral("historyList"));
    m_historyList->setSelectionMode(QAbstractItemView::SingleSelection);

    QLabel *title = new QLabel(QStringLiteral("\u5386\u53f2\u8bb0\u5f55"), this);
    QPushButton *clearButton = new QPushButton(QStringLiteral("\u6e05\u7a7a\u5386\u53f2"), this);
    clearButton->setObjectName(QStringLiteral("clearHistoryButton"));

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);
    layout->addWidget(title);
    layout->addWidget(m_historyList, 1);
    layout->addWidget(clearButton);

    connect(clearButton, &QPushButton::clicked,
            m_historyList, &QListWidget::clear);
}

void HistoryWidget::addEntry(const QString &expression, const QString &result)
{
    m_historyList->addItem(QStringLiteral("%1 = %2").arg(expression, result));
    trimEntries();
    m_historyList->scrollToBottom();
}

void HistoryWidget::setMaximumEntryCount(int count)
{
    m_maximumEntryCount = qMax(1, count);
    trimEntries();
}

int HistoryWidget::maximumEntryCount() const
{
    return m_maximumEntryCount;
}

int HistoryWidget::entryCount() const
{
    return m_historyList->count();
}

void HistoryWidget::clearEntries()
{
    m_historyList->clear();
}

void HistoryWidget::trimEntries()
{
    while (m_historyList->count() > m_maximumEntryCount)
        delete m_historyList->takeItem(0);
}
