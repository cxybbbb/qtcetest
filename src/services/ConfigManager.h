#ifndef QTCALCULATOR_CONFIGMANAGER_H
#define QTCALCULATOR_CONFIGMANAGER_H

#include <QSettings>
#include <QString>

class ConfigManager
{
public:
    static const int DefaultMaximumHistoryCount = 50;
    static const int MinimumHistoryCount = 1;
    static const int MaximumHistoryCount = 1000;

    ConfigManager();
    explicit ConfigManager(const QString &fileName,
                           QSettings::Format format = QSettings::IniFormat);

    bool load(QString *errorMessage = nullptr);
    bool saveMaximumHistoryCount(int count, QString *errorMessage = nullptr);
    int maximumHistoryCount() const;

private:
    QSettings m_settings;
    int m_maximumHistoryCount;
};

#endif
