#include "DisplayWidget.h"

#include <QFont>
#include <QLabel>
#include <QVBoxLayout>

DisplayWidget::DisplayWidget(QWidget *parent)
    : QWidget(parent)
    , m_displayLabel(new QLabel(QStringLiteral("0"), this))
    , m_statusLabel(new QLabel(this))
{
    m_displayLabel->setObjectName(QStringLiteral("displayValue"));
    m_statusLabel->setObjectName(QStringLiteral("displayStatus"));
    m_displayLabel->setTextFormat(Qt::PlainText);
    m_statusLabel->setTextFormat(Qt::PlainText);
    m_displayLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_statusLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    QFont valueFont = m_displayLabel->font();
    valueFont.setPointSize(28);
    m_displayLabel->setFont(valueFont);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(8);
    layout->addWidget(m_statusLabel);
    layout->addWidget(m_displayLabel);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

void DisplayWidget::setDisplayText(const QString &text)
{
    m_displayLabel->setText(text);
}

void DisplayWidget::setStatusText(const QString &text)
{
    m_statusLabel->setText(text);
}
