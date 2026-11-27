#include "CalculatorState.h"

CalculatorState::CalculatorState()
    : m_entry(QStringLiteral("0"))
    , m_accumulator(0.0)
    , m_pendingOperation(NoOperation)
    , m_phase(EnteringValue)
    , m_error(NoError)
{
}

QString CalculatorState::entry() const
{
    return m_entry;
}

double CalculatorState::accumulator() const
{
    return m_accumulator;
}

CalculatorState::Operation CalculatorState::pendingOperation() const
{
    return m_pendingOperation;
}

CalculatorState::Phase CalculatorState::phase() const
{
    return m_phase;
}

CalculatorState::Error CalculatorState::error() const
{
    return m_error;
}
