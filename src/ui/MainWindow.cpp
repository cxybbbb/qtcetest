#include "MainWindow.h"

#include "CalculatorController.h"
#include "LogManager.h"
#include "SettingsDialog.h"
#include "components/DisplayWidget.h"
#include "components/HistoryWidget.h"
#include "components/KeypadWidget.h"

#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QVBoxLayout>

MainWindow::MainWindow(const QList<IOperationPlugin *> &operationPlugins, QWidget *parent)
    : MainWindow(operationPlugins, nullptr, nullptr, parent)
{
}

MainWindow::MainWindow(const QList<IOperationPlugin *> &operationPlugins,
                       ConfigManager *configManager,
                       LogManager *logManager,
                       QWidget *parent)
    : QMainWindow(parent)
    , m_controller(new CalculatorController(operationPlugins, this))
    , m_history(new HistoryWidget(this))
    , m_configManager(configManager ? configManager : &m_defaultConfigManager)
    , m_logManager(logManager)
    , m_maximumHistoryCount(ConfigManager::DefaultMaximumHistoryCount)
{
    setWindowTitle(QStringLiteral("QtCalculator"));
    resize(640, 480);

    QWidget *central = new QWidget(this);
    DisplayWidget *display = new DisplayWidget(central);
    KeypadWidget *keypad = new KeypadWidget(central);
    QWidget *calculatorPanel = new QWidget(central);
    QVBoxLayout *calculatorLayout = new QVBoxLayout(calculatorPanel);
    calculatorLayout->setContentsMargins(0, 0, 0, 0);
    calculatorLayout->setSpacing(12);
    calculatorLayout->addWidget(display);
    calculatorLayout->addWidget(keypad, 1);
    calculatorPanel->setMinimumWidth(260);
    m_history->setMinimumWidth(180);

    QSplitter *splitter = new QSplitter(Qt::Horizontal, central);
    splitter->setObjectName(QStringLiteral("mainSplitter"));
    splitter->setChildrenCollapsible(false);
    splitter->addWidget(calculatorPanel);
    splitter->addWidget(m_history);
    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 1);

    QVBoxLayout *layout = new QVBoxLayout(central);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->addWidget(splitter);
    setCentralWidget(central);

    QMenu *applicationMenu = menuBar()->addMenu(QStringLiteral("\u5e94\u7528"));
    QAction *settingsAction = applicationMenu->addAction(QStringLiteral("\u8bbe\u7f6e..."));
    settingsAction->setObjectName(QStringLiteral("settingsAction"));

    QString configError;
    if (!m_configManager->load(&configError)) {
        if (m_logManager)
            m_logManager->warning(QStringLiteral("Configuration load failed: %1").arg(configError));
        QMessageBox::warning(this, QStringLiteral("\u8bbe\u7f6e\u8bfb\u53d6\u5931\u8d25"),
                             QStringLiteral("\u65e0\u6cd5\u8bfb\u53d6\u8bbe\u7f6e\uff0c\u5c06\u4f7f\u7528\u9ed8\u8ba4\u7684 50 \u6761\u5386\u53f2\u8bb0\u5f55\u3002"));
    }
    m_maximumHistoryCount = m_configManager->maximumHistoryCount();
    m_history->setMaximumEntryCount(m_maximumHistoryCount);

    connect(keypad, &KeypadWidget::digitPressed, m_controller, &CalculatorController::inputDigit);
    connect(keypad, &KeypadWidget::operationPressed, m_controller, &CalculatorController::inputOperation);
    connect(keypad, &KeypadWidget::decimalPointPressed, m_controller, &CalculatorController::inputDecimalPoint);
    connect(keypad, &KeypadWidget::squarePressed, m_controller, &CalculatorController::square);
    connect(keypad, &KeypadWidget::squareRootPressed, m_controller, &CalculatorController::squareRoot);
    connect(keypad, &KeypadWidget::constantPressed,
            m_controller, &CalculatorController::inputConstant);
    connect(keypad, &KeypadWidget::scientificOperationPressed,
            m_controller, &CalculatorController::applyScientificOperation);
    connect(keypad, &KeypadWidget::signTogglePressed, m_controller, &CalculatorController::toggleSign);
    connect(keypad, &KeypadWidget::clearPressed, m_controller, &CalculatorController::clear);
    connect(keypad, &KeypadWidget::backspacePressed, m_controller, &CalculatorController::backspace);
    connect(keypad, &KeypadWidget::equalPressed, m_controller, &CalculatorController::calculate);
    connect(m_controller, &CalculatorController::displayChanged, display, &DisplayWidget::setDisplayText);
    connect(m_controller, &CalculatorController::statusChanged, display, &DisplayWidget::setStatusText);
    connect(m_controller, &CalculatorController::historyEntryAdded,
            m_history, &HistoryWidget::addEntry);
    connect(settingsAction, &QAction::triggered, this, &MainWindow::openSettings);
    m_controller->refresh();
}

MainWindow::MainWindow(IOperationPlugin *operationPlugin, QWidget *parent)
    : MainWindow(QList<IOperationPlugin *>() << operationPlugin, parent)
{
}

void MainWindow::openSettings()
{
    SettingsDialog dialog(this);
    dialog.setMaximumHistoryCount(m_maximumHistoryCount);
    if (dialog.exec() != QDialog::Accepted)
        return;

    const int requestedCount = dialog.maximumHistoryCount();
    QString configError;
    if (!m_configManager->saveMaximumHistoryCount(requestedCount, &configError)) {
        if (m_logManager)
            m_logManager->error(QStringLiteral("Configuration save failed: %1").arg(configError));
        QMessageBox::warning(this, QStringLiteral("\u8bbe\u7f6e\u4fdd\u5b58\u5931\u8d25"),
                             QStringLiteral("\u65e0\u6cd5\u4fdd\u5b58\u5386\u53f2\u8bb0\u5f55\u6761\u6570\uff0c\u8bbe\u7f6e\u672a\u66f4\u6539\u3002"));
        return;
    }
    m_maximumHistoryCount = m_configManager->maximumHistoryCount();
    m_history->setMaximumEntryCount(m_maximumHistoryCount);
}
