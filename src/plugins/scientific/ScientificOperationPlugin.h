#ifndef QTCALCULATOR_SCIENTIFICOPERATIONPLUGIN_H
#define QTCALCULATOR_SCIENTIFICOPERATIONPLUGIN_H

#include "IOperationPlugin.h"

#include <QObject>

class ScientificOperationPlugin : public QObject, public IOperationPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QTCALCULATOR_OPERATION_PLUGIN_IID)
    Q_INTERFACES(IOperationPlugin)

public:
    QString pluginId() const override;
    QString pluginName() const override;
    QString pluginVersion() const override;
    QList<OperationDescriptor> operations() const override;
    OperationResult calculate(const QString &operationId,
                              const QList<double> &operands) const override;
};

#endif
