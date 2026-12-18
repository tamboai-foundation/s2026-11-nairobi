#ifndef VIEWMODELS_H
#define VIEWMODELS_H

#include <QAbstractListModel>
#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include "models.h"

#include "TVM.hpp"

class UtilisateurItem : public TItem<Utilisateur>
{
    Q_OBJECT
    TM_QML_ITEM
};

class UtilisateurViewModel : public TViewModel<Utilisateur>
{
    Q_OBJECT
    TM_QML_VM(Utilisateur, UtilisateurItem)
};

class ConversationItem : public TItem<Conversation>
{
    Q_OBJECT
    TM_QML_ITEM
};

class ConversationViewModel : public TViewModel<Conversation>
{
    Q_OBJECT
    TM_QML_VM(Conversation, ConversationItem)
};

class MessageItem : public TItem<Message>
{
    Q_OBJECT
    TM_QML_ITEM
};

class MessageViewModel : public TViewModel<Message>
{
    Q_OBJECT
    TM_QML_VM(Message, MessageItem)
};

// Pont QML <-> TModeler : expose les opérations de messagerie à l'interface sans exposer les modèles internes.
class MessagingBridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList conversations READ conversations NOTIFY conversationsChanged)

public:
    explicit MessagingBridge(QObject *parent = nullptr);

    QVariantList conversations() const;

    Q_INVOKABLE QVariantMap login(const QString &identifier);
    Q_INVOKABLE QVariantMap registerUser(const QString &name, const QString &identifier);
    Q_INVOKABLE QVariantMap restoreSession();
    Q_INVOKABLE void logout();
    Q_INVOKABLE QVariantMap currentUser() const;
    Q_INVOKABLE QVariantMap updateProfile(const QString &name, const QString &bio);
    Q_INVOKABLE QVariantMap deleteAccount();

    Q_INVOKABLE QVariantList users(const QString &query = QString()) const;
    Q_INVOKABLE QVariantMap userById(int id) const;
    Q_INVOKABLE QString authorName(int id) const;

    Q_INVOKABLE int createConversation(const QString &title, int participantId = 0);
    Q_INVOKABLE QVariantList participants(int conversationId) const;
    Q_INVOKABLE void setPinned(int conversationId, bool pinned);
    Q_INVOKABLE void setMuted(int conversationId, bool muted);
    Q_INVOKABLE void setArchived(int conversationId, bool archived);

    Q_INVOKABLE QVariantList messagesOf(int conversationId) const;
    Q_INVOKABLE QVariantMap lastMessage(int conversationId) const;
    Q_INVOKABLE bool send(int conversationId, const QString &text, int replyToId = 0);
    Q_INVOKABLE bool edit(int messageId, const QString &text);
    Q_INVOKABLE bool remove(int messageId);
    Q_INVOKABLE bool isMine(int authorId) const;
    Q_INVOKABLE QString timeAgo(qint64 timestamp) const;

signals:
    void conversationsChanged();
    void messagesChanged();

private:
    // Identifiant de l'utilisateur actuellement connecté dans la base TModeler.
    int m_currentUserId = 0;
    void ensureSeedData();
};

#endif // VIEWMODELS_H
