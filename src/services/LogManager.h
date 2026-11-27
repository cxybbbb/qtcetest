#ifndef QTCALCULATOR_LOGMANAGER_H
#define QTCALCULATOR_LOGMANAGER_H

#include <QFile>
#include <QString>

class LogManager
{
public:
    bool start(const QString &directoryPath, QString *errorMessage = nullptr);
    void info(const QString &message);
    void warning(const QString &message);
    void error(const QString &message);
    QString filePath() const;

private:
    void write(const QString &level, const QString &message);

    QFile m_file;
};

#endif
