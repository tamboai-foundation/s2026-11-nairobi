#ifndef PUBLICATIONSBRIDGE_H
#define PUBLICATIONSBRIDGE_H

#include <QObject>
#include <QUrl>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

class Commentaire;
class Publication;

class PublicationsBridge final : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Publications)
    QML_SINGLETON

    Q_PROPERTY(int currentUserId READ currentUserId WRITE setCurrentUserId NOTIFY currentUserIdChanged)
    Q_PROPERTY(QVariantList posts READ posts NOTIFY postsChanged)
    Q_PROPERTY(QVariantList comments READ comments NOTIFY commentsChanged)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)

public:
    explicit PublicationsBridge(QObject *parent = nullptr);

    int currentUserId() const { return m_currentUserId; }
    void setCurrentUserId(int id);
    QVariantList posts() const { return m_posts; }
    QVariantList comments() const { return m_comments; }
    QString error() const { return m_error; }

    Q_INVOKABLE int openDemoSession(const QString &identifier, const QString &name);
    Q_INVOKABLE void clearError();
    Q_INVOKABLE bool publish(const QString &caption, const QUrl &media);
    Q_INVOKABLE bool editPost(int id, const QString &caption);
    Q_INVOKABLE bool removePost(int id);
    Q_INVOKABLE bool toggleLike(int id);
    Q_INVOKABLE bool addComment(int postId, const QString &text, int parentId);
    Q_INVOKABLE bool editComment(int id, const QString &text);
    Q_INVOKABLE bool removeComment(int id);
    Q_INVOKABLE bool toggleCommentLike(int id);

signals:
    void currentUserIdChanged();
    void postsChanged();
    void commentsChanged();
    void errorChanged();

private:
    bool fail(const QString &message);
    bool saved();
    void reload();
    bool toggleLike(Publication &publication, Commentaire *comment = nullptr);

    int m_currentUserId = 0;
    QVariantList m_posts;
    QVariantList m_comments;
    QString m_error;
};

#endif
