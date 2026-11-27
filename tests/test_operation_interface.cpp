#include <QtTest>

#include "IOperationPlugin.h"

class ExampleOperationPlugin : public IOperationPlugin
{
public:
    QString pluginId() const override
    {
        return QStringLiteral("test.example");
    }

    QString pluginName() const override
    {
        return QStringLiteral("Example");
    }

    QString pluginVersion() const override
    {
        return QStringLiteral("1.0.0");
    }

    QList<OperationDescriptor> operations() const override
    {
        return QList<OperationDescriptor>()
                << OperationDescriptor(QStringLiteral("test.identity"),
                                       QStringLiteral("Identity"), 1);
    }

    OperationResult calculate(const QString &operationId,
                              const QList<double> &operands) const override
    {
        if (operationId != QStringLiteral("test.identity"))
            return OperationResult::failure(OperationResult::UnknownOperation);
        if (operands.size() != 1)
            return OperationResult::failure(OperationResult::InvalidOperandCount);
        return OperationResult::success(operands.first());
    }
};

class OperationInterfaceTest : public QObject
{
    Q_OBJECT

private slots:
    void interfaceIdentifier();
    void descriptorCarriesOperationMetadata();
    void resultRepresentsSuccessAndFailure();
    void consumerCallsThroughInterface();
};

void OperationInterfaceTest::interfaceIdentifier()
{
    QCOMPARE(QString::fromLatin1(qobject_interface_iid<IOperationPlugin *>()),
             QStringLiteral(QTCALCULATOR_OPERATION_PLUGIN_IID));
}

void OperationInterfaceTest::descriptorCarriesOperationMetadata()
{
    const OperationDescriptor descriptor(QStringLiteral("basic.square"),
                                         QStringLiteral("Square"), 1);
    QCOMPARE(descriptor.id, QStringLiteral("basic.square"));
    QCOMPARE(descriptor.displayName, QStringLiteral("Square"));
    QCOMPARE(descriptor.operandCount, 1);
}

void OperationInterfaceTest::resultRepresentsSuccessAndFailure()
{
    const OperationResult success = OperationResult::success(4.0);
    QVERIFY(success.succeeded());
    QCOMPARE(success.value, 4.0);
    QCOMPARE(success.error, OperationResult::NoError);

    const OperationResult failure = OperationResult::failure(
                OperationResult::DomainError, QStringLiteral("negative input"));
    QVERIFY(!failure.succeeded());
    QCOMPARE(failure.error, OperationResult::DomainError);
    QCOMPARE(failure.errorDetails, QStringLiteral("negative input"));

    const OperationResult invalidFailure = OperationResult::failure(OperationResult::NoError);
    QVERIFY(!invalidFailure.succeeded());
    QCOMPARE(invalidFailure.error, OperationResult::InternalError);
}

void OperationInterfaceTest::consumerCallsThroughInterface()
{
    ExampleOperationPlugin implementation;
    IOperationPlugin *plugin = &implementation;

    QCOMPARE(plugin->pluginId(), QStringLiteral("test.example"));
    QCOMPARE(plugin->operations().first().operandCount, 1);
    const OperationResult result = plugin->calculate(
                QStringLiteral("test.identity"), QList<double>() << 7.0);
    QVERIFY(result.succeeded());
    QCOMPARE(result.value, 7.0);
}

QTEST_APPLESS_MAIN(OperationInterfaceTest)

#include "test_operation_interface.moc"
