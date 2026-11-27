#ifndef QTCALCULATOR_CALCULATORSTATE_H
#define QTCALCULATOR_CALCULATORSTATE_H

#include <QString>

class CalculatorEngine;

class CalculatorState
{
public:
    enum Operation {
        NoOperation,
        Add,
        Subtract,
        Multiply,
        Divide
    };

    enum Phase {
        EnteringValue,
        OperatorPending,
        ResultShown,
        ErrorState
    };

    enum Error {
        NoError,
        InvalidInput,
        DivisionByZero,
        NegativeSquareRoot,
        DomainError,
        NonFiniteResult
    };

    CalculatorState();

    QString entry() const;
    double accumulator() const;
    Operation pendingOperation() const;
    Phase phase() const;
    Error error() const;

private:
    friend class CalculatorEngine;

    QString m_entry;
    double m_accumulator;
    Operation m_pendingOperation;
    Phase m_phase;
    Error m_error;
};

#endif
