#include "CalculatorController.h"

CalculatorController::CalculatorController(IOperationPlugin *operationPlugin, QObject *parent)
    : QObject(parent)
    , m_engine(operationPlugin)
{
}

CalculatorController::CalculatorController(const QList<IOperationPlugin *> &operationPlugins,
                                           QObject *parent)
    : QObject(parent)
    , m_engine(operationPlugins)
{
}

void CalculatorController::refresh()
{
    publish();
}

void CalculatorController::inputDigit(int digit)
{
    m_engine.inputDigit(digit);
    publish();
}

void CalculatorController::inputOperation(const QString &operation)
{
    const CalculatorState previousState = m_engine.state();
    CalculatorState::Operation mappedOperation = CalculatorState::NoOperation;
    if (operation == QStringLiteral("+"))
        mappedOperation = CalculatorState::Add;
    else if (operation == QStringLiteral("-"))
        mappedOperation = CalculatorState::Subtract;
    else if (operation == QStringLiteral("*"))
        mappedOperation = CalculatorState::Multiply;
    else if (operation == QStringLiteral("/"))
        mappedOperation = CalculatorState::Divide;

    m_engine.inputOperation(mappedOperation);
    publish(QStringLiteral("\u5f85\u6267\u884c\uff1a%1").arg(operation));
    publishCompletedBinaryOperation(previousState);
}

void CalculatorController::inputDecimalPoint()
{
    m_engine.inputDecimalPoint();
    publish();
}

void CalculatorController::calculate()
{
    const CalculatorState previousState = m_engine.state();
    m_engine.calculate();
    publish(QStringLiteral("\u7ed3\u679c"));
    publishCompletedBinaryOperation(previousState);
}

void CalculatorController::square()
{
    const QString operand = m_engine.displayValue();
    m_engine.square();
    publish(QStringLiteral("\u5e73\u65b9"));
    if (!m_engine.hasError())
        emit historyEntryAdded(operand + QStringLiteral("\u00b2"), m_engine.displayValue());
}

void CalculatorController::squareRoot()
{
    const QString operand = m_engine.displayValue();
    m_engine.squareRoot();
    publish(QStringLiteral("\u5f00\u65b9"));
    if (!m_engine.hasError())
        emit historyEntryAdded(QStringLiteral("\u221a%1").arg(operand), m_engine.displayValue());
}

void CalculatorController::inputConstant(const QString &operationId,
                                         const QString &displayName)
{
    m_engine.inputConstant(operationId);
    publish(QStringLiteral("\u5e38\u91cf\uff1a%1").arg(displayName));
}

void CalculatorController::applyScientificOperation(const QString &operationId,
                                                    const QString &displayName)
{
    const QString operand = m_engine.displayValue();
    m_engine.applyUnaryOperation(operationId);
    publish(displayName);
    if (!m_engine.hasError()) {
        emit historyEntryAdded(QStringLiteral("%1(%2)").arg(displayName, operand),
                               m_engine.displayValue());
    }
}

void CalculatorController::toggleSign()
{
    m_engine.toggleSign();
    publish();
}

void CalculatorController::clear()
{
    m_engine.clear();
    publish();
}

void CalculatorController::backspace()
{
    m_engine.backspace();
    publish();
}

void CalculatorController::publish(const QString &successStatus)
{
    emit displayChanged(m_engine.displayValue());
    emit statusChanged(m_engine.hasError() ? errorText() : successStatus);
}

void CalculatorController::publishCompletedBinaryOperation(const CalculatorState &previousState)
{
    if (m_engine.hasError()
            || previousState.pendingOperation() == CalculatorState::NoOperation
            || previousState.phase() == CalculatorState::OperatorPending)
        return;

    const QString expression = QStringLiteral("%1 %2 %3")
            .arg(QString::number(previousState.accumulator(), 'g', 15),
                 operationText(previousState.pendingOperation()),
                 previousState.entry());
    emit historyEntryAdded(expression, m_engine.displayValue());
}

QString CalculatorController::errorText() const
{
    switch (m_engine.error()) {
    case CalculatorState::InvalidInput:
        return QStringLiteral("\u65e0\u6548\u8f93\u5165");
    case CalculatorState::DivisionByZero:
        return QStringLiteral("\u4e0d\u80fd\u9664\u4ee5\u96f6");
    case CalculatorState::NegativeSquareRoot:
        return QStringLiteral("\u8d1f\u6570\u4e0d\u80fd\u5f00\u65b9");
    case CalculatorState::DomainError:
        return QStringLiteral("\u8f93\u5165\u8d85\u51fa\u51fd\u6570\u5b9a\u4e49\u57df");
    case CalculatorState::NonFiniteResult:
        return QStringLiteral("\u7ed3\u679c\u8d85\u51fa\u8303\u56f4");
    case CalculatorState::NoError:
        return QString();
    }
    return QStringLiteral("\u672a\u77e5\u9519\u8bef");
}

QString CalculatorController::operationText(CalculatorState::Operation operation)
{
    switch (operation) {
    case CalculatorState::Add:
        return QStringLiteral("+");
    case CalculatorState::Subtract:
        return QStringLiteral("-");
    case CalculatorState::Multiply:
        return QStringLiteral("\u00d7");
    case CalculatorState::Divide:
        return QStringLiteral("\u00f7");
    case CalculatorState::NoOperation:
        return QString();
    }
    return QString();
}
