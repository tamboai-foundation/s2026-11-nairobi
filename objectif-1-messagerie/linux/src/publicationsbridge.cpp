#include "publicationsbridge.h"

#include "models.h"

#include <QCryptographicHash>
#include <QDateTime>

#include <algorithm>

namespace {

bool activeUser(Utilisateur &user)
{
    return user.isCreated() && !user.isNull() && !user.deleted.get();
}

std::string currentTimestamp()
{
    return QDateTime::currentDateTimeUtc().toString(Qt::ISODate).toStdString();
}

std::string sqliteText(QString text)
{
    // Le SDK insère les champs texte dans des chaînes SQL littérales.
    text.replace(QLatin1Char('\''), QStringLiteral("''"));
    text.replace(QChar::Null, QChar::ReplacementCharacter);
    return text.toStdString();
}

}

PublicationsBridge::PublicationsBridge(QObject *parent)
    : QObject(parent)
{
}

void PublicationsBridge::setCurrentUserId(int id)
{
    id = std::max(0, id);
    if (id > 0) {
        auto user = Utilisateur::tms.get(id);
        if (!activeUser(user))
            id = 0;
    }
    if (m_currentUserId != id) {
        m_currentUserId = id;
        emit currentUserIdChanged();
    }
    clearError();
}

int PublicationsBridge::openDemoSession(const QString &identifier, const QString &name)
{
    // L'écran d'authentification de départ simule une session. Ses auteurs
    // restent distincts des futurs comptes authentifiés.
    const auto digest = QCryptographicHash::hash(identifier.trimmed().toCaseFolded().toUtf8(),
                                                QCryptographicHash::Sha256).toHex();
    Utilisateur author;
    const auto key = "demo:" + digest.toStdString();
    auto matches = Utilisateur::tms.with(author).filter(author.identifier == key);
    if (matches.empty()) {
        author.identifier = key;
        author.name = sqliteText(name);
        author.joinedAt.setValue(currentTimestamp());
        if (author.create() <= 0) {
            setCurrentUserId(0);
            fail(tr("Impossible d’enregistrer l’auteur de démonstration."));
            return 0;
        }
    } else {
        author = matches.front();
        if (!activeUser(author)) {
            setCurrentUserId(0);
            fail(tr("Cet auteur n’est plus disponible."));
            return 0;
        }
    }
    setCurrentUserId(author.key().get());
    return m_currentUserId;
}

void PublicationsBridge::clearError()
{
    if (m_error.isEmpty())
        return;
    m_error.clear();
    emit errorChanged();
}

bool PublicationsBridge::fail(const QString &message)
{
    if (m_error != message) {
        m_error = message;
        emit errorChanged();
    }
    return false;
}
