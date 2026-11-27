#include <QtTest>

#include "ConfigManager.h"
#include "LogManager.h"

#include <QDir>
#include <QFile>
#include <QSettings>
#include <QTemporaryDir>

class InfrastructureTest : public QObject
{
    Q_OBJECT

private slots:
    void configUsesDefaultAndPersistsValidValue();
    void configRejectsInvalidValues();
    void logCreatesFileAndWritesLevels();
    void logReportsDirectoryFailure();
};

void InfrastructureTest::configUsesDefaultAndPersistsValidValue()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString filePath = QDir(directory.path()).filePath(QStringLiteral("settings.ini"));

    ConfigManager config(filePath);
    QString error;
    QVERIFY2(config.load(&error), qPrintable(error));
    QCOMPARE(config.maximumHistoryCount(), ConfigManager::DefaultMaximumHistoryCount);
    QVERIFY2(config.saveMaximumHistoryCount(75, &error), qPrintable(error));

    ConfigManager reloaded(filePath);
    QVERIFY2(reloaded.load(&error), qPrintable(error));
    QCOMPARE(reloaded.maximumHistoryCount(), 75);
}

void InfrastructureTest::configRejectsInvalidValues()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString filePath = QDir(directory.path()).filePath(QStringLiteral("settings.ini"));
    QSettings settings(filePath, QSettings::IniFormat);
    settings.setValue(QStringLiteral("History/maxCount"), QStringLiteral("invalid"));
    settings.sync();

    ConfigManager config(filePath);
    QString error;
    QVERIFY(!config.load(&error));
    QVERIFY(!error.isEmpty());
    QCOMPARE(config.maximumHistoryCount(), ConfigManager::DefaultMaximumHistoryCount);
    QVERIFY(!config.saveMaximumHistoryCount(0, &error));
    QVERIFY(!error.isEmpty());
}

void InfrastructureTest::logCreatesFileAndWritesLevels()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    LogManager logger;
    QString error;
    QVERIFY2(logger.start(directory.path(), &error), qPrintable(error));
    logger.info(QStringLiteral("application started"));
    logger.warning(QStringLiteral("configuration fallback"));
    logger.error(QStringLiteral("plugin failed"));

    QFile logFile(logger.filePath());
    QVERIFY(logFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const QByteArray contents = logFile.readAll();
    QVERIFY(contents.contains("[INFO] application started"));
    QVERIFY(contents.contains("[WARNING] configuration fallback"));
    QVERIFY(contents.contains("[ERROR] plugin failed"));
    QVERIFY(!logger.start(directory.path(), &error));
}

void InfrastructureTest::logReportsDirectoryFailure()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString filePath = QDir(directory.path()).filePath(QStringLiteral("regular-file"));
    QFile file(filePath);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.close();

    LogManager logger;
    QString error;
    QVERIFY(!logger.start(QDir(filePath).filePath(QStringLiteral("logs")), &error));
    QVERIFY(!error.isEmpty());
}

QTEST_GUILESS_MAIN(InfrastructureTest)

#include "test_infrastructure.moc"
