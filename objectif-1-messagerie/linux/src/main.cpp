#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQuickStyle>

#include "viewmodels.hpp"

int main(int argc, char *argv[])
{
    initTModeler();

    QGuiApplication app(argc, argv);
    app.setWindowIcon(QIcon(":/ngoma.png"));
    QQuickStyle::setStyle("Basic");

    qmlRegisterType<UtilisateurViewModel>("models", 1, 0, "UtilisateurViewModel");
    qmlRegisterType<ConversationViewModel>("models", 1, 0, "ConversationViewModel");
    qmlRegisterType<MessageViewModel>("models", 1, 0, "MessageViewModel");

    // Singleton partagé par tous les écrans QML pour les conversations et les messages réels.
    MessagingBridge messagingBridge;
    qmlRegisterSingletonInstance("models", 1, 0, "MessagingBridge", &messagingBridge);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []()
        { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("ai.tambo.foundation.ngoma", "Main");

    return app.exec();
}
