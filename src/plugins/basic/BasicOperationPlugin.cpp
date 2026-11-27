#include "BasicOperationPlugin.h"

#include <cmath>

QString BasicOperationPlugin::pluginId() const
{
    return QStringLiteral("org.qtcalculator.basic");
}

QString BasicOperationPlugin::pluginName() const
{
    return QStringLiteral("Basic Operations");
}

QString BasicOperationPlugin::pluginVersion() const
{
    return QStringLiteral("1.0.0");
}

QList<OperationDescriptor> BasicOperationPlugin::operations() const
{
    return QList<OperationDescriptor>()
            << OperationDescriptor(QStringLiteral("basic.add"), QStringLiteral("Add"), 2)
            << OperationDescriptor(QStringLiteral("basic.subtract"), QStringLiteral("Subtract"), 2)
            << OperationDescriptor(QStringLiteral("basic.multiply"), QStringLiteral("Multiply"), 2)
            << OperationDescriptor(QStringLiteral("basic.divide"), QStringLiteral("Divide"), 2)
            << OperationDescriptor(QStringLiteral("basic.square"), QStringLiteral("Square"), 1)
            << OperationDescriptor(QStringLiteral("basic.squareRoot"), QStringLiteral("Square Root"), 1);
}

OperationResult BasicOperationPlugin::calculate(const QString &operationId,
                                                const QList<double> &operands) const
{
    int expectedOperandCount = 0;
    const QList<OperationDescriptor> descriptors = operations();
    for (const OperationDescriptor &descriptor : descriptors) {
        if (descriptor.id == operationId) {
            expectedOperandCount = descriptor.operandCount;
            break;
        }
    }
    if (expectedOperandCount == 0)
        return OperationResult::failure(OperationResult::UnknownOperation);
    if (operands.size() != expectedOperandCount)
        return OperationResult::failure(OperationResult::InvalidOperandCount);

    double result = 0.0;
    if (operationId == QStringLiteral("basic.add"))
        result = operands.at(0) + operands.at(1);
    else if (operationId == QStringLiteral("basic.subtract"))
        result = operands.at(0) - operands.at(1);
    else if (operationId == QStringLiteral("basic.multiply"))
        result = operands.at(0) * operands.at(1);
    else if (operationId == QStringLiteral("basic.divide")) {
        if (operands.at(1) == 0.0)
            return OperationResult::failure(OperationResult::DivisionByZero);
        result = operands.at(0) / operands.at(1);
    } else if (operationId == QStringLiteral("basic.square")) {
        result = operands.at(0) * operands.at(0);
    } else if (operationId == QStringLiteral("basic.squareRoot")) {
        if (operands.at(0) < 0.0)
            return OperationResult::failure(OperationResult::DomainError);
        result = std::sqrt(operands.at(0));
    }

    if (!std::isfinite(result))
        return OperationResult::failure(OperationResult::NonFiniteResult);
    return OperationResult::success(result);
}
