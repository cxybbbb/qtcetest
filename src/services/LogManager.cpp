#include "LogManager.h"

#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QTextStream>

bool LogManager::start(const QString &directoryPath, QString *errorMessage)
{
    if (m_file.isOpen()) {
        if (errorMessage)
            *errorMessage = QStringLiteral("Logging has already been started.");
        return false;
    }

    QDir directory;
    if (!directory.mkpath(directoryPath)) {
        if (errorMessage)
            *errorMessage = QStringLiteral("Unable to create log directory: %1").arg(directoryPath);
        return false;
    }

    m_file.setFileName(QDir(directoryPath).filePath(QStringLiteral("QtCalculator.log")));
    if (!m_file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Unable to open log file %1: %2")
                    .arg(m_file.fileName(), m_file.errorString());
        }
        return false;
    }
    return true;
}

void LogManager::info(const QString &message)
{
    write(QStringLiteral("INFO"), message);
}

void LogManager::warning(const QString &message)
{
    write(QStringLiteral("WARNING"), message);
}

void LogManager::error(const QString &message)
{
    write(QStringLiteral("ERROR"), message);
}

QString LogManager::filePath() const
{
    return m_file.fileName();
}

void LogManager::write(const QString &level, const QString &message)
{
    if (!m_file.isOpen())
        return;

    QTextStream stream(&m_file);
    stream << QDateTime::currentDateTimeUtc().toString(Qt::ISODate)
           << " [" << level << "] " << message << '\n';
    stream.flush();
    const bool fileFlushed = m_file.flush();
    if (stream.status() != QTextStream::Ok || !fileFlushed) {
        qWarning().noquote() << QStringLiteral("Unable to write log file %1: %2")
                                .arg(m_file.fileName(), m_file.errorString());
    }
}
