#include "KeypadWidget.h"

#include <QEvent>
#include <QGridLayout>
#include <QKeyEvent>
#include <QLocale>
#include <QPushButton>

KeypadWidget::KeypadWidget(QWidget *parent)
    : QWidget(parent)
{
    QGridLayout *layout = new QGridLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);

    // Keep creation order identical to visual order for native Tab navigation.
    const QString labels[] = {
        QStringLiteral("sin"), QStringLiteral("cos"), QStringLiteral("tan"), QStringLiteral("ln"),
        QStringLiteral("C"), QStringLiteral("\u9000\u683c"),
        QStringLiteral("\u03c0"), QStringLiteral("e"), QStringLiteral("x\u00b2"), QStringLiteral("\u221a"),
        QStringLiteral("7"), QStringLiteral("8"), QStringLiteral("9"), QStringLiteral("\u00f7"),
        QStringLiteral("4"), QStringLiteral("5"), QStringLiteral("6"), QStringLiteral("\u00d7"),
        QStringLiteral("1"), QStringLiteral("2"), QStringLiteral("3"), QStringLiteral("\u2212"),
        QStringLiteral("\u00b1"), QStringLiteral("0"), QStringLiteral("."), QStringLiteral("+"),
        QStringLiteral("=")
    };
    QPushButton *buttons[27];
    for (int index = 0; index < 27; ++index) {
        QPushButton *button = new QPushButton(labels[index], this);
        button->setMinimumSize(56, 40);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        button->setAutoDefault(false);
        if (index < 4)
            layout->addWidget(button, 0, index);
        else if (index < 6)
            layout->addWidget(button, 1, (index - 4) * 2, 1, 2);
        else if (index < 10)
            layout->addWidget(button, 2, index - 6);
        else if (index < 26)
            layout->addWidget(button, 3 + (index - 10) / 4, (index - 10) % 4);
        else
            layout->addWidget(button, 7, 0, 1, 4);
        button->installEventFilter(this);
        buttons[index] = button;
    }
    for (int column = 0; column < 4; ++column)
        layout->setColumnStretch(column, 1);
    for (int row = 0; row < 8; ++row)
        layout->setRowStretch(row, 1);

    const int digitPositions[] = {23, 18, 19, 20, 14, 15, 16, 10, 11, 12};
    for (int digit = 0; digit < 10; ++digit) {
        connect(buttons[digitPositions[digit]], &QPushButton::clicked, this, [this, digit]() {
            emit digitPressed(digit);
        });
    }

    const int operationPositions[] = {13, 17, 21, 25};
    const QString operations[] = {QStringLiteral("/"), QStringLiteral("*"), QStringLiteral("-"), QStringLiteral("+")};
    for (int index = 0; index < 4; ++index) {
        const QString operation = operations[index];
        connect(buttons[operationPositions[index]], &QPushButton::clicked, this, [this, operation]() {
            emit operationPressed(operation);
        });
    }

    const QString scientificIds[] = {
        QStringLiteral("scientific.sin"), QStringLiteral("scientific.cos"),
        QStringLiteral("scientific.tan"), QStringLiteral("scientific.ln")
    };
    for (int index = 0; index < 4; ++index) {
        const QString operationId = scientificIds[index];
        const QString displayName = labels[index];
        connect(buttons[index], &QPushButton::clicked, this,
                [this, operationId, displayName]() {
            emit scientificOperationPressed(operationId, displayName);
        });
    }

    connect(buttons[4], &QPushButton::clicked, this, &KeypadWidget::clearPressed);
    connect(buttons[5], &QPushButton::clicked, this, &KeypadWidget::backspacePressed);
    connect(buttons[6], &QPushButton::clicked, this, [this]() {
        emit constantPressed(QStringLiteral("scientific.pi"), QStringLiteral("\u03c0"));
    });
    connect(buttons[7], &QPushButton::clicked, this, [this]() {
        emit constantPressed(QStringLiteral("scientific.e"), QStringLiteral("e"));
    });
    connect(buttons[8], &QPushButton::clicked, this, &KeypadWidget::squarePressed);
    connect(buttons[9], &QPushButton::clicked, this, &KeypadWidget::squareRootPressed);
    connect(buttons[22], &QPushButton::clicked, this, &KeypadWidget::signTogglePressed);
    connect(buttons[24], &QPushButton::clicked, this, &KeypadWidget::decimalPointPressed);
    connect(buttons[26], &QPushButton::clicked, this, &KeypadWidget::equalPressed);
}

bool KeypadWidget::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::KeyPress
            && handleKeyPress(static_cast<QKeyEvent *>(event)))
        return true;
    return QWidget::eventFilter(watched, event);
}

void KeypadWidget::keyPressEvent(QKeyEvent *event)
{
    if (!handleKeyPress(event))
        QWidget::keyPressEvent(event);
}

bool KeypadWidget::handleKeyPress(QKeyEvent *event)
{
    const Qt::KeyboardModifiers modifiers = event->modifiers();
    if (modifiers.testFlag(Qt::ControlModifier)
            || modifiers.testFlag(Qt::AltModifier)
            || modifiers.testFlag(Qt::MetaModifier))
        return false;

    const int key = event->key();
    if (key >= Qt::Key_0 && key <= Qt::Key_9) {
        emit digitPressed(key - Qt::Key_0);
        return true;
    }

    if (key == Qt::Key_Backspace) {
        emit backspacePressed();
        return true;
    }

    const QString localizedHalf = QLocale().toString(0.5, 'f', 1);
    QString localeDecimal;
    for (const QChar character : localizedHalf) {
        if (!character.isDigit() && character != QLatin1Char('-')
                && character != QLatin1Char('+')) {
            localeDecimal = character;
            break;
        }
    }
    if (key == Qt::Key_Period || event->text() == localeDecimal) {
        if (!event->isAutoRepeat())
            emit decimalPointPressed();
        return true;
    }

    if (event->isAutoRepeat()) {
        if (key == Qt::Key_Plus || key == Qt::Key_Minus
                || key == Qt::Key_Asterisk || key == Qt::Key_Slash
                || key == Qt::Key_Equal || key == Qt::Key_Return
                || key == Qt::Key_Enter || key == Qt::Key_Escape)
            return true;
    }

    switch (key) {
    case Qt::Key_Plus:
        emit operationPressed(QStringLiteral("+"));
        return true;
    case Qt::Key_Minus:
        emit operationPressed(QStringLiteral("-"));
        return true;
    case Qt::Key_Asterisk:
        emit operationPressed(QStringLiteral("*"));
        return true;
    case Qt::Key_Slash:
        emit operationPressed(QStringLiteral("/"));
        return true;
    case Qt::Key_Equal:
    case Qt::Key_Return:
    case Qt::Key_Enter:
        emit equalPressed();
        return true;
    case Qt::Key_Escape:
        emit clearPressed();
        return true;
    default:
        return false;
    }
}
