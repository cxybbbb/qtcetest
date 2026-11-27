#include "CalculatorEngine.h"
#include "IOperationPlugin.h"

#include <cmath>

CalculatorEngine::CalculatorEngine(IOperationPlugin *operationPlugin)
{
    if (operationPlugin)
        m_operationPlugins.append(operationPlugin);
}

CalculatorEngine::CalculatorEngine(const QList<IOperationPlugin *> &operationPlugins)
    : m_operationPlugins(operationPlugins)
{
}

void CalculatorEngine::inputDigit(int digit)
{
    if (hasError())
        return;
    if (digit < 0 || digit > 9) {
        setError(CalculatorState::InvalidInput);
        return;
    }

    const QString digitText = QString::number(digit);
    if (m_state.m_phase == CalculatorState::OperatorPending
            || m_state.m_phase == CalculatorState::ResultShown) {
        m_state.m_entry = digitText;
        m_state.m_phase = CalculatorState::EnteringValue;
        return;
    }

    if (m_state.m_entry == QStringLiteral("0"))
        m_state.m_entry = digitText;
    else if (m_state.m_entry == QStringLiteral("-0"))
        m_state.m_entry = QStringLiteral("-") + digitText;
    else
        m_state.m_entry += digitText;
}

void CalculatorEngine::inputDecimalPoint()
{
    if (hasError())
        return;

    if (m_state.m_phase == CalculatorState::OperatorPending
            || m_state.m_phase == CalculatorState::ResultShown) {
        m_state.m_entry = QStringLiteral("0.");
        m_state.m_phase = CalculatorState::EnteringValue;
    } else if (!m_state.m_entry.contains(QLatin1Char('.'))) {
        m_state.m_entry += QLatin1Char('.');
    }
}

void CalculatorEngine::inputOperation(CalculatorState::Operation operation)
{
    if (hasError())
        return;
    if (operation == CalculatorState::NoOperation) {
        setError(CalculatorState::InvalidInput);
        return;
    }

    if (m_state.m_phase == CalculatorState::OperatorPending) {
        m_state.m_pendingOperation = operation;
        return;
    }

    double value = 0.0;
    if (!readEntry(&value)) {
        setError(CalculatorState::InvalidInput);
        return;
    }

    if (m_state.m_pendingOperation != CalculatorState::NoOperation) {
        if (!applyPendingOperation(value))
            return;
    } else {
        m_state.m_accumulator = value;
    }

    m_state.m_entry = formatValue(m_state.m_accumulator);
    m_state.m_pendingOperation = operation;
    m_state.m_phase = CalculatorState::OperatorPending;
}

void CalculatorEngine::calculate()
{
    if (hasError())
        return;
    if (m_state.m_pendingOperation == CalculatorState::NoOperation) {
        m_state.m_phase = CalculatorState::ResultShown;
        return;
    }
    if (m_state.m_phase == CalculatorState::OperatorPending)
        return;

    double rightOperand = 0.0;
    if (!readEntry(&rightOperand)) {
        setError(CalculatorState::InvalidInput);
        return;
    }
    if (!applyPendingOperation(rightOperand))
        return;

    m_state.m_entry = formatValue(m_state.m_accumulator);
    m_state.m_pendingOperation = CalculatorState::NoOperation;
    m_state.m_phase = CalculatorState::ResultShown;
}

void CalculatorEngine::square()
{
    if (hasError())
        return;

    double value = 0.0;
    if (!readEntry(&value)) {
        setError(CalculatorState::InvalidInput);
        return;
    }

    double result = 0.0;
    if (!applyPluginOperation(QStringLiteral("basic.square"),
                              QList<double>() << value, &result))
        return;
    setEntryValue(result);
}

void CalculatorEngine::squareRoot()
{
    if (hasError())
        return;

    double value = 0.0;
    if (!readEntry(&value)) {
        setError(CalculatorState::InvalidInput);
        return;
    }
    double result = 0.0;
    if (!applyPluginOperation(QStringLiteral("basic.squareRoot"),
                              QList<double>() << value, &result))
        return;
    setEntryValue(result);
}

void CalculatorEngine::inputConstant(const QString &operationId)
{
    if (hasError())
        return;

    double result = 0.0;
    if (!applyPluginOperation(operationId, QList<double>(), &result))
        return;
    setEntryValue(result);
}

void CalculatorEngine::applyUnaryOperation(const QString &operationId)
{
    if (hasError())
        return;

    double value = 0.0;
    if (!readEntry(&value)) {
        setError(CalculatorState::InvalidInput);
        return;
    }

    double result = 0.0;
    if (!applyPluginOperation(operationId, QList<double>() << value, &result))
        return;
    setEntryValue(result);
}

void CalculatorEngine::toggleSign()
{
    if (hasError())
        return;

    if (m_state.m_phase == CalculatorState::OperatorPending) {
        m_state.m_entry = QStringLiteral("-0");
        m_state.m_phase = CalculatorState::EnteringValue;
        return;
    }

    if (m_state.m_entry.startsWith(QLatin1Char('-')))
        m_state.m_entry.remove(0, 1);
    else
        m_state.m_entry.prepend(QLatin1Char('-'));

    if (m_state.m_phase == CalculatorState::ResultShown
            && m_state.m_pendingOperation == CalculatorState::NoOperation) {
        double value = 0.0;
        if (!readEntry(&value)) {
            setError(CalculatorState::InvalidInput);
            return;
        }
        m_state.m_accumulator = value;
    }
}

void CalculatorEngine::backspace()
{
    if (hasError() || m_state.m_phase != CalculatorState::EnteringValue)
        return;

    m_state.m_entry.chop(1);
    if (m_state.m_entry.isEmpty() || m_state.m_entry == QStringLiteral("-"))
        m_state.m_entry = QStringLiteral("0");
}

void CalculatorEngine::clear()
{
    m_state = CalculatorState();
}

QString CalculatorEngine::displayValue() const
{
    return hasError() ? QStringLiteral("Error") : m_state.m_entry;
}

bool CalculatorEngine::hasError() const
{
    return m_state.m_error != CalculatorState::NoError;
}

CalculatorState::Error CalculatorEngine::error() const
{
    return m_state.m_error;
}

const CalculatorState &CalculatorEngine::state() const
{
    return m_state;
}

bool CalculatorEngine::readEntry(double *value) const
{
    bool ok = false;
    const double parsedValue = m_state.m_entry.toDouble(&ok);
    if (!ok || !std::isfinite(parsedValue))
        return false;
    *value = parsedValue;
    return true;
}

bool CalculatorEngine::applyPendingOperation(double rightOperand)
{
    QString operationId;
    switch (m_state.m_pendingOperation) {
    case CalculatorState::Add:
        operationId = QStringLiteral("basic.add");
        break;
    case CalculatorState::Subtract:
        operationId = QStringLiteral("basic.subtract");
        break;
    case CalculatorState::Multiply:
        operationId = QStringLiteral("basic.multiply");
        break;
    case CalculatorState::Divide:
        operationId = QStringLiteral("basic.divide");
        break;
    case CalculatorState::NoOperation:
        setError(CalculatorState::InvalidInput);
        return false;
    }

    double result = 0.0;
    if (!applyPluginOperation(operationId,
                              QList<double>() << m_state.m_accumulator << rightOperand,
                              &result))
        return false;
    m_state.m_accumulator = result;
    return true;
}

bool CalculatorEngine::applyPluginOperation(const QString &operationId,
                                            const QList<double> &operands,
                                            double *result)
{
    IOperationPlugin *operationPlugin = pluginForOperation(operationId);
    if (!operationPlugin) {
        setError(CalculatorState::InvalidInput);
        return false;
    }

    const OperationResult operationResult = operationPlugin->calculate(operationId, operands);
    if (operationResult.succeeded()) {
        *result = operationResult.value;
        return true;
    }

    switch (operationResult.error) {
    case OperationResult::DivisionByZero:
        setError(CalculatorState::DivisionByZero);
        break;
    case OperationResult::DomainError:
        setError(operationId == QStringLiteral("basic.squareRoot")
                 ? CalculatorState::NegativeSquareRoot
                 : CalculatorState::DomainError);
        break;
    case OperationResult::NonFiniteResult:
        setError(CalculatorState::NonFiniteResult);
        break;
    default:
        setError(CalculatorState::InvalidInput);
        break;
    }
    return false;
}

IOperationPlugin *CalculatorEngine::pluginForOperation(const QString &operationId) const
{
    for (IOperationPlugin *plugin : m_operationPlugins) {
        if (!plugin)
            continue;
        const QList<OperationDescriptor> descriptors = plugin->operations();
        for (const OperationDescriptor &descriptor : descriptors) {
            if (descriptor.id == operationId)
                return plugin;
        }
    }
    return nullptr;
}

void CalculatorEngine::setEntryValue(double value)
{
    m_state.m_entry = formatValue(value);
    if (m_state.m_pendingOperation == CalculatorState::NoOperation)
        m_state.m_accumulator = value;
    m_state.m_phase = CalculatorState::ResultShown;
}

void CalculatorEngine::setError(CalculatorState::Error error)
{
    m_state.m_error = error;
    m_state.m_phase = CalculatorState::ErrorState;
}

QString CalculatorEngine::formatValue(double value)
{
    if (value == 0.0)
        return QStringLiteral("0");
    return QString::number(value, 'g', 15);
}
