#include <QtTest>

#include "CalculatorController.h"
#include "MainWindow.h"
#include "SettingsDialog.h"
#include "TestOperationPlugin.h"
#include "components/HistoryWidget.h"
#include "components/KeypadWidget.h"

#include <QAction>
#include <QApplication>
#include <QDir>
#include <QKeyEvent>
#include <QLabel>
#include <QListWidget>
#include <QLocale>
#include <QPushButton>
#include <QSettings>
#include <QSignalSpy>
#include <QSpinBox>
#include <QSplitter>
#include <QTimer>

class InteractionTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void controllerRoutesInput();
    void controllerMapsErrors();
    void controllerPublishesHistory();
    void controllerPublishesContinuousHistory();
    void controllerPublishesScientificHistory();
    void mouseInputUsesController();
    void splitterKeepsBothPanelsVisible();
    void historyWidgetLimitsAndClearsEntries();
    void settingsDialogEditsHistoryLimit();
    void mainWindowLoadsAndSavesSettings();
    void mainAndNumericKeypadInput();
    void keyboardOperationKeys();
    void keyboardControlKeys();
    void localizedDecimalSeparator();
    void spaceActivatesFocusedButton();
    void keyboardModifierAndRepeatRules();

private:
    static QPushButton *buttonWithText(QWidget *root, const QString &text);
    TestOperationPlugin m_plugin;
};

void InteractionTest::initTestCase()
{
    QCoreApplication::setOrganizationName(QStringLiteral("QtCalculatorTests"));
    QCoreApplication::setApplicationName(QStringLiteral("InteractionTests"));
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope,
                       QDir::tempPath() + QStringLiteral("/QtCalculatorTests"));
    QSettings settings;
    settings.clear();
}

void InteractionTest::cleanupTestCase()
{
    QSettings settings;
    settings.clear();
}

void InteractionTest::controllerRoutesInput()
{
    CalculatorController controller(&m_plugin);
    QSignalSpy displaySpy(&controller, &CalculatorController::displayChanged);
    QSignalSpy statusSpy(&controller, &CalculatorController::statusChanged);

    controller.refresh();
    QCOMPARE(displaySpy.takeLast().at(0).toString(), QStringLiteral("0"));
    QCOMPARE(statusSpy.takeLast().at(0).toString(), QString());

    controller.inputDigit(1);
    controller.inputOperation(QStringLiteral("+"));
    QCOMPARE(statusSpy.takeLast().at(0).toString(), QStringLiteral("\u5f85\u6267\u884c\uff1a+"));
    controller.inputDigit(2);
    controller.calculate();
    QCOMPARE(displaySpy.takeLast().at(0).toString(), QStringLiteral("3"));
    QCOMPARE(statusSpy.takeLast().at(0).toString(), QStringLiteral("\u7ed3\u679c"));
}

void InteractionTest::controllerMapsErrors()
{
    CalculatorController controller(&m_plugin);
    QSignalSpy displaySpy(&controller, &CalculatorController::displayChanged);
    QSignalSpy statusSpy(&controller, &CalculatorController::statusChanged);

    controller.inputDigit(8);
    controller.inputOperation(QStringLiteral("/"));
    controller.inputDigit(0);
    controller.calculate();
    QCOMPARE(displaySpy.takeLast().at(0).toString(), QStringLiteral("Error"));
    QCOMPARE(statusSpy.takeLast().at(0).toString(), QStringLiteral("\u4e0d\u80fd\u9664\u4ee5\u96f6"));

    controller.clear();
    QCOMPARE(displaySpy.takeLast().at(0).toString(), QStringLiteral("0"));
    QCOMPARE(statusSpy.takeLast().at(0).toString(), QString());
}

void InteractionTest::controllerPublishesHistory()
{
    CalculatorController controller(&m_plugin);
    QSignalSpy historySpy(&controller, &CalculatorController::historyEntryAdded);

    controller.inputDigit(1);
    controller.inputOperation(QStringLiteral("+"));
    controller.inputDigit(2);
    controller.calculate();
    QCOMPARE(historySpy.count(), 1);
    QCOMPARE(historySpy.at(0).at(0).toString(), QStringLiteral("1 + 2"));
    QCOMPARE(historySpy.at(0).at(1).toString(), QStringLiteral("3"));

    controller.square();
    QCOMPARE(historySpy.count(), 2);
    QCOMPARE(historySpy.at(1).at(0).toString(), QStringLiteral("3\u00b2"));
    QCOMPARE(historySpy.at(1).at(1).toString(), QStringLiteral("9"));

    controller.toggleSign();
    controller.squareRoot();
    QCOMPARE(historySpy.count(), 2);
}

void InteractionTest::controllerPublishesContinuousHistory()
{
    CalculatorController controller(&m_plugin);
    QSignalSpy historySpy(&controller, &CalculatorController::historyEntryAdded);

    controller.inputDigit(8);
    controller.inputOperation(QStringLiteral("+"));
    controller.inputOperation(QStringLiteral("*"));
    QCOMPARE(historySpy.count(), 0);
    controller.clear();

    controller.inputDigit(1);
    controller.inputOperation(QStringLiteral("+"));
    controller.inputDigit(2);
    controller.inputOperation(QStringLiteral("*"));
    QCOMPARE(historySpy.count(), 1);
    QCOMPARE(historySpy.at(0).at(0).toString(), QStringLiteral("1 + 2"));
    QCOMPARE(historySpy.at(0).at(1).toString(), QStringLiteral("3"));

    controller.inputDigit(4);
    controller.calculate();
    QCOMPARE(historySpy.count(), 2);
    QCOMPARE(historySpy.at(1).at(0).toString(), QStringLiteral("3 \u00d7 4"));
    QCOMPARE(historySpy.at(1).at(1).toString(), QStringLiteral("12"));
}

void InteractionTest::controllerPublishesScientificHistory()
{
    CalculatorController controller(&m_plugin);
    QSignalSpy displaySpy(&controller, &CalculatorController::displayChanged);
    QSignalSpy statusSpy(&controller, &CalculatorController::statusChanged);
    QSignalSpy historySpy(&controller, &CalculatorController::historyEntryAdded);

    controller.inputDigit(1);
    controller.applyScientificOperation(QStringLiteral("scientific.ln"), QStringLiteral("ln"));
    QCOMPARE(displaySpy.takeLast().at(0).toString(), QStringLiteral("0"));
    QCOMPARE(historySpy.count(), 1);
    QCOMPARE(historySpy.at(0).at(0).toString(), QStringLiteral("ln(1)"));

    controller.inputDigit(0);
    controller.applyScientificOperation(QStringLiteral("scientific.ln"), QStringLiteral("ln"));
    QCOMPARE(displaySpy.takeLast().at(0).toString(), QStringLiteral("Error"));
    QCOMPARE(statusSpy.takeLast().at(0).toString(),
             QStringLiteral("\u8f93\u5165\u8d85\u51fa\u51fd\u6570\u5b9a\u4e49\u57df"));
    QCOMPARE(historySpy.count(), 1);
}

void InteractionTest::mouseInputUsesController()
{
    MainWindow window(&m_plugin);
    QLabel *display = window.findChild<QLabel *>(QStringLiteral("displayValue"));
    QLabel *status = window.findChild<QLabel *>(QStringLiteral("displayStatus"));
    QListWidget *history = window.findChild<QListWidget *>(QStringLiteral("historyList"));
    QVERIFY(display);
    QVERIFY(status);
    QVERIFY(history);

    const QString input[] = {QStringLiteral("1"), QStringLiteral("+"),
                             QStringLiteral("2"), QStringLiteral("=")};
    for (const QString &text : input) {
        QPushButton *button = buttonWithText(&window, text);
        QVERIFY(button);
        button->click();
    }
    QCOMPARE(display->text(), QStringLiteral("3"));
    QCOMPARE(history->count(), 1);
    QCOMPARE(history->item(0)->text(), QStringLiteral("1 + 2 = 3"));

    const QString errorInput[] = {QStringLiteral("C"), QStringLiteral("8"),
                                  QStringLiteral("\u00f7"), QStringLiteral("0"),
                                  QStringLiteral("=")};
    for (const QString &text : errorInput) {
        QPushButton *button = buttonWithText(&window, text);
        QVERIFY(button);
        button->click();
    }
    QCOMPARE(display->text(), QStringLiteral("Error"));
    QCOMPARE(status->text(), QStringLiteral("\u4e0d\u80fd\u9664\u4ee5\u96f6"));
    QCOMPARE(history->count(), 1);

    buttonWithText(&window, QStringLiteral("C"))->click();
    QCOMPARE(display->text(), QStringLiteral("0"));
    QCOMPARE(status->text(), QString());

    buttonWithText(&window, QStringLiteral("1"))->click();
    QPushButton *naturalLogButton = buttonWithText(&window, QStringLiteral("ln"));
    QVERIFY(naturalLogButton);
    naturalLogButton->click();
    QCOMPARE(display->text(), QStringLiteral("0"));
    QCOMPARE(history->count(), 2);
    QCOMPARE(history->item(1)->text(), QStringLiteral("ln(1) = 0"));

    buttonWithText(&window, QStringLiteral("\u03c0"))->click();
    QCOMPARE(display->text(), QStringLiteral("3.14159265358979"));
    buttonWithText(&window, QStringLiteral("7"))->click();
    QCOMPARE(display->text(), QStringLiteral("7"));
}

void InteractionTest::splitterKeepsBothPanelsVisible()
{
    MainWindow window(&m_plugin);
    QSplitter *splitter = window.findChild<QSplitter *>(QStringLiteral("mainSplitter"));
    QWidget *history = window.findChild<QWidget *>(QStringLiteral("historyWidget"));
    QVERIFY(splitter);
    QVERIFY(history);
    QCOMPARE(splitter->childrenCollapsible(), false);
    QVERIFY(splitter->widget(0)->minimumWidth() > 0);
    QVERIFY(history->minimumWidth() > 0);

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    splitter->setSizes(QList<int>() << 0 << 1000);
    QCoreApplication::processEvents();
    QVERIFY(splitter->sizes().at(0) >= splitter->widget(0)->minimumWidth());

    splitter->setSizes(QList<int>() << 1000 << 0);
    QCoreApplication::processEvents();
    QVERIFY(splitter->sizes().at(1) >= history->minimumWidth());
}

void InteractionTest::historyWidgetLimitsAndClearsEntries()
{
    HistoryWidget history;
    QListWidget *list = history.findChild<QListWidget *>(QStringLiteral("historyList"));
    QPushButton *clearButton = history.findChild<QPushButton *>(QStringLiteral("clearHistoryButton"));
    QVERIFY(list);
    QVERIFY(clearButton);

    history.setMaximumEntryCount(2);
    history.addEntry(QStringLiteral("1 + 1"), QStringLiteral("2"));
    history.addEntry(QStringLiteral("2 + 2"), QStringLiteral("4"));
    history.addEntry(QStringLiteral("3 + 3"), QStringLiteral("6"));
    QCOMPARE(history.entryCount(), 2);
    QCOMPARE(list->item(0)->text(), QStringLiteral("2 + 2 = 4"));
    QCOMPARE(list->item(1)->text(), QStringLiteral("3 + 3 = 6"));

    clearButton->click();
    QCOMPARE(history.entryCount(), 0);
}

void InteractionTest::settingsDialogEditsHistoryLimit()
{
    SettingsDialog dialog;
    QSpinBox *spinBox = dialog.findChild<QSpinBox *>(QStringLiteral("maximumHistoryCount"));
    QVERIFY(spinBox);

    dialog.setMaximumHistoryCount(75);
    QCOMPARE(dialog.maximumHistoryCount(), 75);
    QCOMPARE(spinBox->minimum(), 1);
    QCOMPARE(spinBox->maximum(), 1000);
}

void InteractionTest::mainWindowLoadsAndSavesSettings()
{
    QSettings settings;
    settings.setValue(QStringLiteral("History/maxCount"), 2);
    settings.sync();
    QCOMPARE(settings.status(), QSettings::NoError);

    MainWindow window(&m_plugin);
    QWidget *historyObject = window.findChild<QWidget *>(QStringLiteral("historyWidget"));
    HistoryWidget *history = static_cast<HistoryWidget *>(historyObject);
    QLabel *display = window.findChild<QLabel *>(QStringLiteral("displayValue"));
    QAction *settingsAction = window.findChild<QAction *>(QStringLiteral("settingsAction"));
    QVERIFY(history);
    QVERIFY(display);
    QVERIFY(settingsAction);
    QCOMPARE(history->maximumEntryCount(), 2);

    QTimer::singleShot(0, [&window]() {
        QDialog *dialogObject = window.findChild<QDialog *>(QStringLiteral("settingsDialog"));
        SettingsDialog *dialog = static_cast<SettingsDialog *>(dialogObject);
        QVERIFY(dialog);
        QSpinBox *spinBox = dialog->findChild<QSpinBox *>(QStringLiteral("maximumHistoryCount"));
        QVERIFY(spinBox);
        spinBox->selectAll();
        QTest::keyClick(spinBox, Qt::Key_3);
        dialog->accept();
    });
    settingsAction->trigger();

    QCOMPARE(history->maximumEntryCount(), 3);
    QCOMPARE(display->text(), QStringLiteral("0"));
    settings.sync();
    QCOMPARE(settings.value(QStringLiteral("History/maxCount")).toInt(), 3);

    QTimer::singleShot(0, [&window]() {
        QDialog *dialogObject = window.findChild<QDialog *>(QStringLiteral("settingsDialog"));
        SettingsDialog *dialog = static_cast<SettingsDialog *>(dialogObject);
        QVERIFY(dialog);
        dialog->setMaximumHistoryCount(4);
        dialog->reject();
    });
    settingsAction->trigger();

    QCOMPARE(history->maximumEntryCount(), 3);
    settings.sync();
    QCOMPARE(settings.value(QStringLiteral("History/maxCount")).toInt(), 3);
}

void InteractionTest::mainAndNumericKeypadInput()
{
    MainWindow window(&m_plugin);
    QLabel *display = window.findChild<QLabel *>(QStringLiteral("displayValue"));
    QPushButton *focusButton = buttonWithText(&window, QStringLiteral("7"));
    QVERIFY(display);
    QVERIFY(focusButton);

    QTest::keyClick(focusButton, Qt::Key_1);
    QTest::keyClick(focusButton, Qt::Key_Plus);
    QTest::keyClick(focusButton, Qt::Key_2, Qt::KeypadModifier);
    QTest::keyClick(focusButton, Qt::Key_Enter, Qt::KeypadModifier);
    QCOMPARE(display->text(), QStringLiteral("3"));

    QTest::keyClick(focusButton, Qt::Key_Escape);
    QTest::keyClick(focusButton, Qt::Key_3);
    QTest::keyClick(focusButton, Qt::Key_Plus);
    QTest::keyClick(focusButton, Qt::Key_4);
    QTest::keyClick(focusButton, Qt::Key_Return);
    QCOMPARE(display->text(), QStringLiteral("7"));

    QTest::keyClick(focusButton, Qt::Key_Escape);
    QTest::keyClick(focusButton, Qt::Key_5);
    QTest::keyClick(focusButton, Qt::Key_Plus);
    QTest::keyClick(focusButton, Qt::Key_6);
    QTest::keyClick(focusButton, Qt::Key_Equal);
    QCOMPARE(display->text(), QStringLiteral("11"));
}

void InteractionTest::keyboardOperationKeys()
{
    KeypadWidget keypad;
    QPushButton *focusButton = buttonWithText(&keypad, QStringLiteral("7"));
    QVERIFY(focusButton);
    QSignalSpy operationSpy(&keypad, &KeypadWidget::operationPressed);

    const int keys[] = {Qt::Key_Plus, Qt::Key_Minus, Qt::Key_Asterisk, Qt::Key_Slash};
    const QString expected[] = {QStringLiteral("+"), QStringLiteral("-"),
                                QStringLiteral("*"), QStringLiteral("/")};
    for (int index = 0; index < 4; ++index) {
        QTest::keyClick(focusButton, static_cast<Qt::Key>(keys[index]));
        QCOMPARE(operationSpy.takeLast().at(0).toString(), expected[index]);
    }
}

void InteractionTest::keyboardControlKeys()
{
    MainWindow window(&m_plugin);
    QLabel *display = window.findChild<QLabel *>(QStringLiteral("displayValue"));
    QPushButton *focusButton = buttonWithText(&window, QStringLiteral("7"));

    QTest::keyClick(focusButton, Qt::Key_1);
    QTest::keyClick(focusButton, Qt::Key_2);
    QTest::keyClick(focusButton, Qt::Key_Backspace);
    QCOMPARE(display->text(), QStringLiteral("1"));

    QTest::keyClick(focusButton, Qt::Key_Period);
    QTest::keyClick(focusButton, Qt::Key_5);
    QCOMPARE(display->text(), QStringLiteral("1.5"));

    QTest::keyClick(focusButton, Qt::Key_Escape);
    QCOMPARE(display->text(), QStringLiteral("0"));
}

void InteractionTest::localizedDecimalSeparator()
{
    const QLocale previousLocale = QLocale();
    QLocale::setDefault(QLocale(QLocale::German, QLocale::Germany));

    KeypadWidget keypad;
    QPushButton *focusButton = buttonWithText(&keypad, QStringLiteral("7"));
    QVERIFY(focusButton);
    QSignalSpy decimalSpy(&keypad, &KeypadWidget::decimalPointPressed);
    QKeyEvent commaEvent(QEvent::KeyPress, Qt::Key_Comma, Qt::NoModifier,
                         QStringLiteral(","), false, 1);
    QApplication::sendEvent(focusButton, &commaEvent);
    QCOMPARE(decimalSpy.count(), 1);

    QLocale::setDefault(previousLocale);
}

void InteractionTest::spaceActivatesFocusedButton()
{
    KeypadWidget keypad;
    QPushButton *focusButton = buttonWithText(&keypad, QStringLiteral("7"));
    QVERIFY(focusButton);
    QSignalSpy digitSpy(&keypad, &KeypadWidget::digitPressed);

    QTest::keyClick(focusButton, Qt::Key_Space);
    QCOMPARE(digitSpy.count(), 1);
    QCOMPARE(digitSpy.takeFirst().at(0).toInt(), 7);
}

void InteractionTest::keyboardModifierAndRepeatRules()
{
    KeypadWidget keypad;
    QPushButton *focusButton = buttonWithText(&keypad, QStringLiteral("7"));
    QSignalSpy digitSpy(&keypad, &KeypadWidget::digitPressed);
    QSignalSpy operationSpy(&keypad, &KeypadWidget::operationPressed);

    QTest::keyClick(focusButton, Qt::Key_7, Qt::ControlModifier);
    QTest::keyClick(focusButton, Qt::Key_End, Qt::KeypadModifier);
    QCOMPARE(digitSpy.count(), 0);

    QKeyEvent repeatedDigit(QEvent::KeyPress, Qt::Key_5, Qt::NoModifier,
                            QStringLiteral("5"), true, 1);
    QApplication::sendEvent(focusButton, &repeatedDigit);
    QCOMPARE(digitSpy.count(), 1);

    QKeyEvent repeatedOperation(QEvent::KeyPress, Qt::Key_Plus, Qt::NoModifier,
                                QStringLiteral("+"), true, 1);
    QApplication::sendEvent(focusButton, &repeatedOperation);
    QCOMPARE(operationSpy.count(), 0);

    QSignalSpy decimalSpy(&keypad, &KeypadWidget::decimalPointPressed);
    QKeyEvent repeatedDecimal(QEvent::KeyPress, Qt::Key_Period, Qt::NoModifier,
                              QStringLiteral("."), true, 1);
    QApplication::sendEvent(focusButton, &repeatedDecimal);
    QCOMPARE(decimalSpy.count(), 0);
}

QPushButton *InteractionTest::buttonWithText(QWidget *root, const QString &text)
{
    const QList<QPushButton *> buttons = root->findChildren<QPushButton *>();
    for (QPushButton *button : buttons) {
        if (button->text() == text)
            return button;
    }
    return nullptr;
}

QTEST_MAIN(InteractionTest)

#include "test_interaction.moc"
