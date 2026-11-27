#ifndef QTCALCULATOR_CALCULATORENGINE_H
#define QTCALCULATOR_CALCULATORENGINE_H

#include "CalculatorState.h"

#include <QList>
#include <QString>

class IOperationPlugin;

class CalculatorEngine
{
public:
    explicit CalculatorEngine(IOperationPlugin *operationPlugin);
    explicit CalculatorEngine(const QList<IOperationPlugin *> &operationPlugins);

    void inputDigit(int digit);
    void inputDecimalPoint();
    void inputOperation(CalculatorState::Operation operation);
    void calculate();
    void square();
    void squareRoot();
    void inputConstant(const QString &operationId);
    void applyUnaryOperation(const QString &operationId);
    void toggleSign();
    void backspace();
    void clear();

    QString displayValue() const;
    bool hasError() const;
    CalculatorState::Error error() const;
    const CalculatorState &state() const;

private:
    bool readEntry(double *value) const;
    bool applyPendingOperation(double rightOperand);
    bool applyPluginOperation(const QString &operationId,
                              const QList<double> &operands,
                              double *result);
    IOperationPlugin *pluginForOperation(const QString &operationId) const;
    void setEntryValue(double value);
    void setError(CalculatorState::Error error);
    static QString formatValue(double value);

    CalculatorState m_state;
    QList<IOperationPlugin *> m_operationPlugins;
};

#endif
