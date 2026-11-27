#ifndef QTCALCULATOR_KEYPADWIDGET_H
#define QTCALCULATOR_KEYPADWIDGET_H

#include <QWidget>
#include <QString>

class QEvent;
class QKeyEvent;

class KeypadWidget : public QWidget
{
    Q_OBJECT

public:
    explicit KeypadWidget(QWidget *parent = nullptr);

signals:
    void digitPressed(int digit);
    void operationPressed(const QString &operation);
    void decimalPointPressed();
    void squarePressed();
    void squareRootPressed();
    void constantPressed(const QString &operationId, const QString &displayName);
    void scientificOperationPressed(const QString &operationId,
                                    const QString &displayName);
    void signTogglePressed();
    void clearPressed();
    void backspacePressed();
    void equalPressed();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    bool handleKeyPress(QKeyEvent *event);
};

#endif
