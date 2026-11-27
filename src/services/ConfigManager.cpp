#include "ConfigManager.h"

namespace {
const char kMaximumHistoryCountKey[] = "History/maxCount";
}

const int ConfigManager::DefaultMaximumHistoryCount;
const int ConfigManager::MinimumHistoryCount;
const int ConfigManager::MaximumHistoryCount;

ConfigManager::ConfigManager()
    : m_maximumHistoryCount(DefaultMaximumHistoryCount)
{
}

ConfigManager::ConfigManager(const QString &fileName, QSettings::Format format)
    : m_settings(fileName, format)
    , m_maximumHistoryCount(DefaultMaximumHistoryCount)
{
}

bool ConfigManager::load(QString *errorMessage)
{
    bool valueIsInteger = false;
    const int storedCount = m_settings.value(QLatin1String(kMaximumHistoryCountKey),
                                             DefaultMaximumHistoryCount)
            .toInt(&valueIsInteger);
    if (m_settings.status() != QSettings::NoError) {
        m_maximumHistoryCount = DefaultMaximumHistoryCount;
        if (errorMessage)
            *errorMessage = QStringLiteral("Unable to read application settings.");
        return false;
    }
    if (!valueIsInteger
            || storedCount < MinimumHistoryCount
            || storedCount > MaximumHistoryCount) {
        m_maximumHistoryCount = DefaultMaximumHistoryCount;
        if (errorMessage) {
            *errorMessage = QStringLiteral("History/maxCount must be between %1 and %2.")
                    .arg(MinimumHistoryCount)
                    .arg(MaximumHistoryCount);
        }
        return false;
    }

    m_maximumHistoryCount = storedCount;
    return true;
}

bool ConfigManager::saveMaximumHistoryCount(int count, QString *errorMessage)
{
    if (count < MinimumHistoryCount || count > MaximumHistoryCount) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("History/maxCount must be between %1 and %2.")
                    .arg(MinimumHistoryCount)
                    .arg(MaximumHistoryCount);
        }
        return false;
    }

    m_settings.setValue(QLatin1String(kMaximumHistoryCountKey), count);
    m_settings.sync();
    if (m_settings.status() != QSettings::NoError) {
        if (errorMessage)
            *errorMessage = QStringLiteral("Unable to save application settings.");
        return false;
    }

    m_maximumHistoryCount = count;
    return true;
}

int ConfigManager::maximumHistoryCount() const
{
    return m_maximumHistoryCount;
}
