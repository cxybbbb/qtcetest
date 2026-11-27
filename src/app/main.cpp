#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QIcon>
#include <QMessageBox>
#include <QStandardPaths>

#include "ConfigManager.h"
#include "LogManager.h"
#include "MainWindow.h"
#include "PluginManager.h"

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("QtCalculator"));
    QCoreApplication::setApplicationName(QStringLiteral("QtCalculator"));
    application.setWindowIcon(QIcon(QStringLiteral(":/icons/application")));

    LogManager logManager;
    QString logError;
    const QString logDirectory = QDir(QStandardPaths::writableLocation(
                                          QStandardPaths::AppLocalDataLocation))
            .filePath(QStringLiteral("logs"));
    if (!logManager.start(logDirectory, &logError)) {
        QMessageBox::warning(nullptr, QStringLiteral("Logging unavailable"), logError);
    }
    logManager.info(QStringLiteral("Application starting."));

    ConfigManager configManager;
    PluginManager pluginManager(&logManager);
    const QString pluginDirectory = QDir(QCoreApplication::applicationDirPath())
            .filePath(QStringLiteral("plugins"));
    if (!pluginManager.loadPlugins(pluginDirectory)) {
        QMessageBox::critical(nullptr, QStringLiteral("Plugin loading failed"),
                              pluginManager.errors().join(QLatin1Char('\n')));
        return 1;
    }
    if (!pluginManager.errors().isEmpty()) {
        QMessageBox::warning(nullptr, QStringLiteral("Some plugins could not be loaded"),
                             pluginManager.errors().join(QLatin1Char('\n')));
    }

    const QStringList requiredOperations = QStringList()
            << QStringLiteral("basic.add")
            << QStringLiteral("basic.subtract")
            << QStringLiteral("basic.multiply")
            << QStringLiteral("basic.divide")
            << QStringLiteral("basic.square")
            << QStringLiteral("basic.squareRoot")
            << QStringLiteral("scientific.pi")
            << QStringLiteral("scientific.e")
            << QStringLiteral("scientific.sin")
            << QStringLiteral("scientific.cos")
            << QStringLiteral("scientific.tan")
            << QStringLiteral("scientific.ln");
    const QStringList missingOperations = pluginManager.missingOperations(requiredOperations);
    if (!missingOperations.isEmpty()) {
        const QString message = QStringLiteral("Required operations are unavailable: %1")
                .arg(missingOperations.join(QStringLiteral(", ")));
        logManager.error(message);
        QMessageBox::critical(nullptr, QStringLiteral("Plugin loading failed"),
                              message);
        return 1;
    }

    MainWindow window(pluginManager.plugins(), &configManager, &logManager);
    window.show();
    const int exitCode = application.exec();
    logManager.info(QStringLiteral("Application exiting with code %1.").arg(exitCode));
    return exitCode;
}
