#ifndef QTCALCULATOR_SETTINGSDIALOG_H
#define QTCALCULATOR_SETTINGSDIALOG_H

#include <QDialog>

class QSpinBox;

class SettingsDialog : public QDialog
{
public:
    explicit SettingsDialog(QWidget *parent = nullptr);

    void setMaximumHistoryCount(int count);
    int maximumHistoryCount() const;

private:
    QSpinBox *m_maximumHistoryCount;
};

#endif
