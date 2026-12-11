#ifndef PUBLICATIONSBRIDGE_H
#define PUBLICATIONSBRIDGE_H

#include <QObject>
#include <QtQml/qqmlregistration.h>


class PublicationsBridge final : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Publications)
    QML_SINGLETON

    Q_PROPERTY(int currentUserId READ currentUserId WRITE setCurrentUserId NOTIFY currentUserIdChanged)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)

public:
    explicit PublicationsBridge(QObject *parent = nullptr);

    int currentUserId() const { return m_currentUserId; }
    void setCurrentUserId(int id);
    QString error() const { return m_error; }

    Q_INVOKABLE int openDemoSession(const QString &identifier, const QString &name);
    Q_INVOKABLE void clearError();

signals:
    void currentUserIdChanged();
    void errorChanged();

private:
    bool fail(const QString &message);

    int m_currentUserId = 0;
    QString m_error;
};

#endif
