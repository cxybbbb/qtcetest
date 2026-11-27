#include "ScientificOperationPlugin.h"

#include <cmath>

QString ScientificOperationPlugin::pluginId() const
{
    return QStringLiteral("org.qtcalculator.scientific");
}

QString ScientificOperationPlugin::pluginName() const
{
    return QStringLiteral("Scientific Operations");
}

QString ScientificOperationPlugin::pluginVersion() const
{
    return QStringLiteral("1.0.0");
}

QList<OperationDescriptor> ScientificOperationPlugin::operations() const
{
    return QList<OperationDescriptor>()
            << OperationDescriptor(QStringLiteral("scientific.pi"), QStringLiteral("\u03c0"), 0)
            << OperationDescriptor(QStringLiteral("scientific.e"), QStringLiteral("e"), 0)
            << OperationDescriptor(QStringLiteral("scientific.sin"), QStringLiteral("sin"), 1)
            << OperationDescriptor(QStringLiteral("scientific.cos"), QStringLiteral("cos"), 1)
            << OperationDescriptor(QStringLiteral("scientific.tan"), QStringLiteral("tan"), 1)
            << OperationDescriptor(QStringLiteral("scientific.ln"), QStringLiteral("ln"), 1);
}

OperationResult ScientificOperationPlugin::calculate(const QString &operationId,
                                                     const QList<double> &operands) const
{
    bool knownOperation = false;
    const QList<OperationDescriptor> descriptors = operations();
    for (const OperationDescriptor &descriptor : descriptors) {
        if (descriptor.id == operationId) {
            knownOperation = true;
            break;
        }
    }
    if (!knownOperation)
        return OperationResult::failure(OperationResult::UnknownOperation);
    int expectedOperandCount = 1;
    if (operationId == QStringLiteral("scientific.pi")
            || operationId == QStringLiteral("scientific.e"))
        expectedOperandCount = 0;
    if (operands.size() != expectedOperandCount)
        return OperationResult::failure(OperationResult::InvalidOperandCount);

    if (operationId == QStringLiteral("scientific.pi"))
        return OperationResult::success(3.14159265358979323846);
    if (operationId == QStringLiteral("scientific.e"))
        return OperationResult::success(2.71828182845904523536);

    const double operand = operands.first();
    if (!std::isfinite(operand))
        return OperationResult::failure(OperationResult::InvalidOperand);

    double result = 0.0;
    if (operationId == QStringLiteral("scientific.sin"))
        result = std::sin(operand);
    else if (operationId == QStringLiteral("scientific.cos"))
        result = std::cos(operand);
    else if (operationId == QStringLiteral("scientific.tan")) {
        if (std::fabs(std::cos(operand)) < 1e-15)
            return OperationResult::failure(OperationResult::DomainError);
        result = std::tan(operand);
    } else if (operationId == QStringLiteral("scientific.ln")) {
        if (operand <= 0.0)
            return OperationResult::failure(OperationResult::DomainError);
        result = std::log(operand);
    }

    if (!std::isfinite(result))
        return OperationResult::failure(OperationResult::NonFiniteResult);
    return OperationResult::success(result);
}
