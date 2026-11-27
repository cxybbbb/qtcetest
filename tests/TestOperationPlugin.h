#ifndef QTCALCULATOR_TESTOPERATIONPLUGIN_H
#define QTCALCULATOR_TESTOPERATIONPLUGIN_H

#include "IOperationPlugin.h"

#include <cmath>

class TestOperationPlugin : public IOperationPlugin
{
public:
    QString pluginId() const override { return QStringLiteral("test.basic"); }
    QString pluginName() const override { return QStringLiteral("Test Basic Operations"); }
    QString pluginVersion() const override { return QStringLiteral("1.0.0"); }
    QList<OperationDescriptor> operations() const override
    {
        return QList<OperationDescriptor>()
                << OperationDescriptor(QStringLiteral("basic.add"), QStringLiteral("Add"), 2)
                << OperationDescriptor(QStringLiteral("basic.subtract"), QStringLiteral("Subtract"), 2)
                << OperationDescriptor(QStringLiteral("basic.multiply"), QStringLiteral("Multiply"), 2)
                << OperationDescriptor(QStringLiteral("basic.divide"), QStringLiteral("Divide"), 2)
                << OperationDescriptor(QStringLiteral("basic.square"), QStringLiteral("Square"), 1)
                << OperationDescriptor(QStringLiteral("basic.squareRoot"), QStringLiteral("Square Root"), 1)
                << OperationDescriptor(QStringLiteral("scientific.pi"), QStringLiteral("\u03c0"), 0)
                << OperationDescriptor(QStringLiteral("scientific.e"), QStringLiteral("e"), 0)
                << OperationDescriptor(QStringLiteral("scientific.sin"), QStringLiteral("sin"), 1)
                << OperationDescriptor(QStringLiteral("scientific.ln"), QStringLiteral("ln"), 1);
    }
    OperationResult calculate(const QString &id, const QList<double> &operands) const override
    {
        const bool constant = id == QStringLiteral("scientific.pi")
                || id == QStringLiteral("scientific.e");
        const bool unary = id == QStringLiteral("basic.square")
                || id == QStringLiteral("basic.squareRoot")
                || id == QStringLiteral("scientific.sin")
                || id == QStringLiteral("scientific.ln");
        const int expectedOperandCount = constant ? 0 : (unary ? 1 : 2);
        if (operands.size() != expectedOperandCount)
            return OperationResult::failure(OperationResult::InvalidOperandCount);
        if (id == QStringLiteral("scientific.pi"))
            return OperationResult::success(3.14159265358979323846);
        if (id == QStringLiteral("scientific.e"))
            return OperationResult::success(2.71828182845904523536);
        double value = 0.0;
        if (id == QStringLiteral("basic.add")) value = operands.at(0) + operands.at(1);
        else if (id == QStringLiteral("basic.subtract")) value = operands.at(0) - operands.at(1);
        else if (id == QStringLiteral("basic.multiply")) value = operands.at(0) * operands.at(1);
        else if (id == QStringLiteral("basic.divide")) {
            if (operands.at(1) == 0.0)
                return OperationResult::failure(OperationResult::DivisionByZero);
            value = operands.at(0) / operands.at(1);
        } else if (id == QStringLiteral("basic.square")) value = operands.at(0) * operands.at(0);
        else if (id == QStringLiteral("basic.squareRoot")) {
            if (operands.at(0) < 0.0)
                return OperationResult::failure(OperationResult::DomainError);
            value = std::sqrt(operands.at(0));
        } else if (id == QStringLiteral("scientific.sin")) value = std::sin(operands.at(0));
        else if (id == QStringLiteral("scientific.ln")) {
            if (operands.at(0) <= 0.0)
                return OperationResult::failure(OperationResult::DomainError);
            value = std::log(operands.at(0));
        } else return OperationResult::failure(OperationResult::UnknownOperation);
        if (!std::isfinite(value))
            return OperationResult::failure(OperationResult::NonFiniteResult);
        return OperationResult::success(value);
    }
};

#endif
