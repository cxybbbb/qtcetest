#include "SettingsDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QSpinBox>
#include <QVBoxLayout>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
    , m_maximumHistoryCount(new QSpinBox(this))
{
    setObjectName(QStringLiteral("settingsDialog"));
    setWindowTitle(QStringLiteral("\u8bbe\u7f6e"));
    setModal(true);

    m_maximumHistoryCount->setObjectName(QStringLiteral("maximumHistoryCount"));
    m_maximumHistoryCount->setRange(1, 1000);

    QFormLayout *formLayout = new QFormLayout;
    formLayout->addRow(QStringLiteral("\u5386\u53f2\u8bb0\u5f55\u6700\u5927\u6761\u6570\uff1a"),
                       m_maximumHistoryCount);

    QDialogButtonBox *buttons = new QDialogButtonBox(
                QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(formLayout);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void SettingsDialog::setMaximumHistoryCount(int count)
{
    m_maximumHistoryCount->setValue(count);
}

int SettingsDialog::maximumHistoryCount() const
{
    return m_maximumHistoryCount->value();
}
