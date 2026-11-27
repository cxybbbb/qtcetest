#include <QtTest>

#include "IOperationPlugin.h"
#include "LogManager.h"
#include "PluginManager.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>

class PluginSystemTest : public QObject
{
    Q_OBJECT

private slots:
    void missingDirectoryReportsError();
    void invalidLibraryReportsError();
    void loadsBasicPluginAndExecutesOperations();
    void writesLoadFailureToLog();
};

void PluginSystemTest::missingDirectoryReportsError()
{
    PluginManager manager;
    QTemporaryDir temporaryDirectory;
    QVERIFY(temporaryDirectory.isValid());
    const QString missing = QDir(temporaryDirectory.path()).filePath(QStringLiteral("missing"));
    QVERIFY(!manager.loadPlugins(missing));
    QVERIFY(!manager.errors().isEmpty());
}

void PluginSystemTest::invalidLibraryReportsError()
{
    QTemporaryDir temporaryDirectory;
    QVERIFY(temporaryDirectory.isValid());
#ifdef Q_OS_WIN
    const QString fileName = QStringLiteral("invalid.dll");
#elif defined(Q_OS_MACOS)
    const QString fileName = QStringLiteral("libinvalid.dylib");
#else
    const QString fileName = QStringLiteral("libinvalid.so");
#endif
    QFile invalidFile(QDir(temporaryDirectory.path()).filePath(fileName));
    QVERIFY(invalidFile.open(QIODevice::WriteOnly));
    QVERIFY(invalidFile.write("not a plugin") > 0);
    invalidFile.close();

    PluginManager manager;
    QVERIFY(!manager.loadPlugins(temporaryDirectory.path()));
    QVERIFY(!manager.errors().isEmpty());
}

void PluginSystemTest::loadsBasicPluginAndExecutesOperations()
{
    QDir pluginDirectory(QCoreApplication::applicationDirPath());
#ifdef Q_OS_WIN
#ifdef QT_DEBUG
    QVERIFY(pluginDirectory.cd(QStringLiteral("../../src/app/debug/plugins")));
#else
    QVERIFY(pluginDirectory.cd(QStringLiteral("../../src/app/release/plugins")));
#endif
#else
    QVERIFY(pluginDirectory.cd(QStringLiteral("../src/app/plugins")));
#endif

    PluginManager manager;
    QVERIFY2(manager.loadPlugins(pluginDirectory.absolutePath()),
             qPrintable(manager.errors().join(QLatin1Char('\n'))));
    QCOMPARE(manager.plugins().size(), 2);

    IOperationPlugin *plugin = manager.pluginForOperation(QStringLiteral("basic.add"));
    QVERIFY(plugin);
    QCOMPARE(plugin->pluginId(), QStringLiteral("org.qtcalculator.basic"));
    QCOMPARE(plugin->operations().size(), 6);

    OperationResult result = plugin->calculate(
                QStringLiteral("basic.add"), QList<double>() << 2.0 << 3.0);
    QVERIFY(result.succeeded());
    QCOMPARE(result.value, 5.0);

    result = plugin->calculate(QStringLiteral("basic.square"), QList<double>() << 4.0);
    QVERIFY(result.succeeded());
    QCOMPARE(result.value, 16.0);

    result = plugin->calculate(QStringLiteral("basic.squareRoot"), QList<double>() << 9.0);
    QVERIFY(result.succeeded());
    QCOMPARE(result.value, 3.0);

    result = plugin->calculate(QStringLiteral("basic.divide"), QList<double>() << 1.0 << 0.0);
    QCOMPARE(result.error, OperationResult::DivisionByZero);

    IOperationPlugin *scientific = manager.pluginForOperation(QStringLiteral("scientific.sin"));
    QVERIFY(scientific);
    QCOMPARE(scientific->pluginId(), QStringLiteral("org.qtcalculator.scientific"));
    QCOMPARE(scientific->operations().size(), 6);
    result = scientific->calculate(QStringLiteral("scientific.pi"), QList<double>());
    QVERIFY(result.succeeded());
    QCOMPARE(result.value, 3.14159265358979323846);
    result = scientific->calculate(QStringLiteral("scientific.e"), QList<double>());
    QVERIFY(result.succeeded());
    QCOMPARE(result.value, 2.71828182845904523536);
    result = scientific->calculate(QStringLiteral("scientific.sin"), QList<double>() << 0.0);
    QVERIFY(result.succeeded());
    QCOMPARE(result.value, 0.0);
    result = scientific->calculate(QStringLiteral("scientific.cos"), QList<double>() << 0.0);
    QVERIFY(result.succeeded());
    QCOMPARE(result.value, 1.0);
    result = scientific->calculate(QStringLiteral("scientific.ln"), QList<double>() << 1.0);
    QVERIFY(result.succeeded());
    QCOMPARE(result.value, 0.0);
    result = scientific->calculate(QStringLiteral("scientific.ln"), QList<double>() << 0.0);
    QCOMPARE(result.error, OperationResult::DomainError);
    QVERIFY(!manager.pluginForOperation(QStringLiteral("unknown.operation")));
    QVERIFY(manager.missingOperations(QStringList()
                                      << QStringLiteral("basic.add")
                                      << QStringLiteral("scientific.sin")).isEmpty());
    QCOMPARE(manager.missingOperations(QStringList()
                                       << QStringLiteral("basic.add")
                                       << QStringLiteral("unknown.operation")),
             QStringList() << QStringLiteral("unknown.operation"));
}

void PluginSystemTest::writesLoadFailureToLog()
{
    QTemporaryDir temporaryDirectory;
    QVERIFY(temporaryDirectory.isValid());

    LogManager logger;
    QString logError;
    QVERIFY2(logger.start(temporaryDirectory.path(), &logError), qPrintable(logError));

    PluginManager manager(&logger);
    const QString missingDirectory = QDir(temporaryDirectory.path())
            .filePath(QStringLiteral("missing"));
    QVERIFY(!manager.loadPlugins(missingDirectory));

    QFile logFile(logger.filePath());
    QVERIFY(logFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const QByteArray contents = logFile.readAll();
    QVERIFY(contents.contains("Scanning plugin directory"));
    QVERIFY(contents.contains("Plugin directory does not exist"));
}

QTEST_GUILESS_MAIN(PluginSystemTest)

#include "test_plugins.moc"
