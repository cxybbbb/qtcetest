#ifndef QTCALCULATOR_CALCULATORCONTROLLER_H
#define QTCALCULATOR_CALCULATORCONTROLLER_H

#include "CalculatorEngine.h"

#include <QList>
#include <QObject>
#include <QString>

class IOperationPlugin;

class CalculatorController : public QObject
{
    Q_OBJECT

public:
    explicit CalculatorController(IOperationPlugin *operationPlugin,
                                  QObject *parent = nullptr);
    explicit CalculatorController(const QList<IOperationPlugin *> &operationPlugins,
                                  QObject *parent = nullptr);

public slots:
    void refresh();
    void inputDigit(int digit);
    void inputOperation(const QString &operation);
    void inputDecimalPoint();
    void calculate();
    void square();
    void squareRoot();
    void inputConstant(const QString &operationId, const QString &displayName);
    void applyScientificOperation(const QString &operationId,
                                  const QString &displayName);
    void toggleSign();
    void clear();
    void backspace();

signals:
    void displayChanged(const QString &value);
    void statusChanged(const QString &status);
    void historyEntryAdded(const QString &expression, const QString &result);

private:
    void publish(const QString &successStatus = QString());
    void publishCompletedBinaryOperation(const CalculatorState &previousState);
    QString errorText() const;
    static QString operationText(CalculatorState::Operation operation);

    CalculatorEngine m_engine;
};

#endif
