#include <QtTest>

#include "CalculatorEngine.h"
#include "TestOperationPlugin.h"

class CalculatorEngineTest : public QObject
{
    Q_OBJECT

private slots:
    void initialState();
    void numberEntry();
    void decimalEntry();
    void basicOperations_data();
    void basicOperations();
    void divisionByZero();
    void squareAndSquareRoot();
    void digitReplacesUnaryResult();
    void negativeSquareRoot();
    void toggleSign();
    void backspace();
    void continuousCalculation();
    void replacePendingOperation();
    void equalsWithoutRightOperand();
    void stateAfterEquals();
    void unaryOperationOnRightOperand();
    void unaryOperationAfterOperator();
    void signTogglePreservesPendingAccumulator();
    void nonFiniteResult();
    void invalidInputAndRecovery();
    void genericScientificOperation();
    void scientificConstants();

private:
    TestOperationPlugin m_plugin;
};

void CalculatorEngineTest::initialState()
{
    CalculatorEngine engine(&m_plugin);
    QCOMPARE(engine.displayValue(), QStringLiteral("0"));
    QCOMPARE(engine.state().phase(), CalculatorState::EnteringValue);
    QCOMPARE(engine.error(), CalculatorState::NoError);
}

void CalculatorEngineTest::numberEntry()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(0);
    engine.inputDigit(0);
    engine.inputDigit(4);
    engine.inputDigit(2);
    QCOMPARE(engine.displayValue(), QStringLiteral("42"));
}

void CalculatorEngineTest::decimalEntry()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDecimalPoint();
    engine.inputDigit(2);
    engine.inputDecimalPoint();
    engine.inputDigit(5);
    QCOMPARE(engine.displayValue(), QStringLiteral("0.25"));
}

void CalculatorEngineTest::basicOperations_data()
{
    QTest::addColumn<CalculatorState::Operation>("operation");
    QTest::addColumn<QString>("expected");

    QTest::newRow("add") << CalculatorState::Add << QStringLiteral("11");
    QTest::newRow("subtract") << CalculatorState::Subtract << QStringLiteral("5");
    QTest::newRow("multiply") << CalculatorState::Multiply << QStringLiteral("24");
    QTest::newRow("divide") << CalculatorState::Divide << QStringLiteral("2.66666666666667");
}

void CalculatorEngineTest::basicOperations()
{
    QFETCH(CalculatorState::Operation, operation);
    QFETCH(QString, expected);

    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(8);
    engine.inputOperation(operation);
    engine.inputDigit(3);
    engine.calculate();
    QCOMPARE(engine.displayValue(), expected);
}

void CalculatorEngineTest::divisionByZero()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(8);
    engine.inputOperation(CalculatorState::Divide);
    engine.inputDigit(0);
    engine.calculate();
    QVERIFY(engine.hasError());
    QCOMPARE(engine.error(), CalculatorState::DivisionByZero);
    QCOMPARE(engine.displayValue(), QStringLiteral("Error"));
}

void CalculatorEngineTest::squareAndSquareRoot()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(9);
    engine.square();
    QCOMPARE(engine.displayValue(), QStringLiteral("81"));
    engine.squareRoot();
    QCOMPARE(engine.displayValue(), QStringLiteral("9"));
}

void CalculatorEngineTest::digitReplacesUnaryResult()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(5);
    engine.square();
    QCOMPARE(engine.displayValue(), QStringLiteral("25"));
    QCOMPARE(engine.state().phase(), CalculatorState::ResultShown);

    engine.inputDigit(7);
    QCOMPARE(engine.displayValue(), QStringLiteral("7"));

    engine.squareRoot();
    QCOMPARE(engine.state().phase(), CalculatorState::ResultShown);
    engine.inputDigit(3);
    QCOMPARE(engine.displayValue(), QStringLiteral("3"));
}

void CalculatorEngineTest::negativeSquareRoot()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(9);
    engine.toggleSign();
    engine.squareRoot();
    QCOMPARE(engine.error(), CalculatorState::NegativeSquareRoot);
    QCOMPARE(engine.displayValue(), QStringLiteral("Error"));
}

void CalculatorEngineTest::toggleSign()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(5);
    engine.toggleSign();
    QCOMPARE(engine.displayValue(), QStringLiteral("-5"));
    engine.toggleSign();
    QCOMPARE(engine.displayValue(), QStringLiteral("5"));

    engine.clear();
    engine.inputDigit(2);
    engine.inputOperation(CalculatorState::Add);
    engine.toggleSign();
    engine.inputDigit(3);
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("-1"));
}

void CalculatorEngineTest::backspace()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(1);
    engine.inputDigit(2);
    engine.inputDecimalPoint();
    engine.inputDigit(3);
    engine.backspace();
    engine.backspace();
    QCOMPARE(engine.displayValue(), QStringLiteral("12"));
    engine.backspace();
    engine.backspace();
    QCOMPARE(engine.displayValue(), QStringLiteral("0"));
}

void CalculatorEngineTest::continuousCalculation()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(2);
    engine.inputOperation(CalculatorState::Add);
    engine.inputDigit(3);
    engine.inputOperation(CalculatorState::Add);
    QCOMPARE(engine.displayValue(), QStringLiteral("5"));
    engine.inputDigit(4);
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("9"));
}

void CalculatorEngineTest::replacePendingOperation()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(8);
    engine.inputOperation(CalculatorState::Add);
    engine.inputOperation(CalculatorState::Multiply);
    engine.inputDigit(2);
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("16"));
}

void CalculatorEngineTest::equalsWithoutRightOperand()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(5);
    engine.inputOperation(CalculatorState::Add);
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("5"));
    QCOMPARE(engine.state().phase(), CalculatorState::OperatorPending);

    engine.inputDigit(2);
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("7"));
}

void CalculatorEngineTest::stateAfterEquals()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(2);
    engine.inputOperation(CalculatorState::Add);
    engine.inputDigit(3);
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("5"));

    engine.inputDigit(7);
    QCOMPARE(engine.displayValue(), QStringLiteral("7"));
    engine.inputOperation(CalculatorState::Add);
    engine.inputDigit(2);
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("9"));
}

void CalculatorEngineTest::unaryOperationOnRightOperand()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(2);
    engine.inputOperation(CalculatorState::Add);
    engine.inputDigit(9);
    engine.squareRoot();
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("5"));
}

void CalculatorEngineTest::unaryOperationAfterOperator()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(3);
    engine.inputOperation(CalculatorState::Add);
    engine.square();
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("12"));
}

void CalculatorEngineTest::signTogglePreservesPendingAccumulator()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(5);
    engine.inputOperation(CalculatorState::Add);
    engine.inputDigit(9);
    engine.squareRoot();
    engine.toggleSign();
    engine.calculate();
    QCOMPARE(engine.displayValue(), QStringLiteral("2"));
}

void CalculatorEngineTest::nonFiniteResult()
{
    CalculatorEngine engine(&m_plugin);
    for (int index = 0; index < 200; ++index)
        engine.inputDigit(9);
    engine.square();
    QCOMPARE(engine.error(), CalculatorState::NonFiniteResult);
    QCOMPARE(engine.displayValue(), QStringLiteral("Error"));
}

void CalculatorEngineTest::invalidInputAndRecovery()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputDigit(10);
    QCOMPARE(engine.error(), CalculatorState::InvalidInput);
    engine.inputDigit(2);
    QCOMPARE(engine.displayValue(), QStringLiteral("Error"));
    engine.clear();
    QCOMPARE(engine.displayValue(), QStringLiteral("0"));
    QCOMPARE(engine.error(), CalculatorState::NoError);
}

void CalculatorEngineTest::genericScientificOperation()
{
    CalculatorEngine engine(&m_plugin);
    engine.applyUnaryOperation(QStringLiteral("scientific.sin"));
    QCOMPARE(engine.displayValue(), QStringLiteral("0"));
    QCOMPARE(engine.state().phase(), CalculatorState::ResultShown);

    engine.inputDigit(1);
    engine.applyUnaryOperation(QStringLiteral("scientific.ln"));
    QCOMPARE(engine.displayValue(), QStringLiteral("0"));

    engine.inputDigit(0);
    engine.applyUnaryOperation(QStringLiteral("scientific.ln"));
    QCOMPARE(engine.error(), CalculatorState::DomainError);
}

void CalculatorEngineTest::scientificConstants()
{
    CalculatorEngine engine(&m_plugin);
    engine.inputConstant(QStringLiteral("scientific.pi"));
    QCOMPARE(engine.displayValue(), QStringLiteral("3.14159265358979"));
    engine.inputDigit(2);
    QCOMPARE(engine.displayValue(), QStringLiteral("2"));

    engine.inputConstant(QStringLiteral("scientific.e"));
    QCOMPARE(engine.displayValue(), QStringLiteral("2.71828182845905"));
}

QTEST_APPLESS_MAIN(CalculatorEngineTest)

#include "test_calculator.moc"
