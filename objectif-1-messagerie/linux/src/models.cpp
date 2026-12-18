#include "models.h"
#include "viewmodels.hpp"

#include <QDateTime>
#include <QString>
#include <QChar>
#include <QDir>
#include <QStandardPaths>
#include <any>
#include <chrono>
#include <string>
#include <vector>

TM_MANAGER(Utilisateur)
TM_MANAGER(Conversation)
TM_MANAGER(Message)
TM_MANAGER(Publication)
TM_MANAGER(Commentaire)
TM_MANAGER(MentionJaime)
TM_MANAGER(Reaction)

// Helpers : conversion des modèles TModeler vers des données utilisables directement par QML.
namespace
{
// Lit un champ texte sans exception quand la valeur est vide (std::any vide).
QString safeText(const BaseField &field)
{
    const auto value = field.getValue();
    const auto *text = std::any_cast<std::string>(&value);
    return text ? QString::fromStdString(*text) : QString{};
}

std::string sqliteText(QString text)
{
    text.replace(QLatin1Char('\''), QStringLiteral("''"));
    text.replace(QChar::Null, QChar::ReplacementCharacter);
    return text.toStdString();
}

qint64 timeMs(const TimeField &field)
{
    const auto time = field.time();
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               time.time_since_epoch())
        .count();
}

QVariantMap userMap(Utilisateur &user)
{
    QVariantMap map;
    map["id"] = user.key().get();
    map["name"] = safeText(user.name);
    map["identifier"] = safeText(user.identifier);
    map["bio"] = safeText(user.bio);
    map["joinedAt"] = timeMs(user.joinedAt);
    return map;
}

QVariantMap conversationMap(Conversation &conversation)
{
    QVariantMap map;
    map["id"] = conversation.key().get();
    map["title"] = safeText(conversation.title);
    map["pinned"] = conversation.pinned.get();
    map["muted"] = conversation.muted.get();
    map["archived"] = conversation.archived.get();
    map["updatedAt"] = timeMs(conversation.updatedAt);
    map["unread"] = 0;
    return map;
}

QVariantMap messageMap(Message &message)
{
    QVariantMap map;
    map["id"] = message.key().get();
    map["conversationId"] = message.conversation.ref();
    map["authorId"] = message.author.ref();
    map["text"] = safeText(message.text);
    const auto replyToValue = message.replyTo.getValue();
    map["replyToId"] = replyToValue.has_value()
                           ? message.replyTo.ref()
                           : 0;
    map["time"] = timeMs(message.sentAt);
    map["edited"] = message.edited.get();
    map["deleted"] = message.deleted.get();
    map["reactions"] = QVariantMap();
    return map;
}
}

// Pont unique entre l'interface QML et les données persistantes TModeler.
MessagingBridge::MessagingBridge(QObject *parent)
    : QObject(parent)
{
    ensureSeedData();
}

// Initialise uniquement les données de démonstration lors du premier démarrage.
void MessagingBridge::ensureSeedData()
{
    if (!Utilisateur::tms.all().empty())
        return;

    Utilisateur me;
    me.name = "Moi";
    me.identifier = "moi";
    me.bio = "Compte NGoma";
    me.joinedAt = std::chrono::system_clock::now();
    me.deleted = false;
    me.create();

    Utilisateur awa;
    awa.name = "Awa Traoré";
    awa.identifier = "awa";
    awa.bio = "Développeuse mobile, Bamako.";
    awa.joinedAt = std::chrono::system_clock::now();
    awa.deleted = false;
    awa.create();

    Utilisateur kofi;
    kofi.name = "Kofi Mensah";
    kofi.identifier = "kofi";
    kofi.bio = "Design et vidéo, Accra.";
    kofi.joinedAt = std::chrono::system_clock::now();
    kofi.deleted = false;
    kofi.create();

    Utilisateur fatou;
    fatou.name = "Fatou Diop";
    fatou.identifier = "fatou";
    fatou.bio = "Étudiante en informatique, Dakar.";
    fatou.joinedAt = std::chrono::system_clock::now();
    fatou.deleted = false;
    fatou.create();

    auto *participantsAwA = new std::vector<Utilisateur *>{&me, &awa};
    Conversation awaConversation;
    awaConversation.title = "Awa Traoré";
    awaConversation.participants = *participantsAwA;
    awaConversation.updatedAt = std::chrono::system_clock::now();
    awaConversation.create();
    delete participantsAwA;

    Message first;
    first.conversation = awaConversation;
    first.author = awa;
    first.text = "Salut ! Tu as vu le nouveau projet ?";
    first.sentAt = std::chrono::system_clock::now();
    first.edited = false;
    first.deleted = false;
    first.create();

    Conversation team;
    team.title = "Équipe NGoma";
    std::vector<Utilisateur *> teamParticipants{&me, &awa, &kofi};
    team.participants = teamParticipants;
    team.updatedAt = std::chrono::system_clock::now();
    team.create();

    Message welcome;
    welcome.conversation = team;
    welcome.author = kofi;
    welcome.text = sqliteText(QStringLiteral("Bienvenue dans l'équipe NGoma."));
    welcome.sentAt = std::chrono::system_clock::now();
    welcome.edited = false;
    welcome.deleted = false;
    welcome.create();
}

// Ne retourne que les conversations auxquelles l'utilisateur connecté participe.
QVariantList MessagingBridge::conversations() const
{
    QVariantList result;
    if (!m_currentUserId)
        return result;

    for (Conversation &conversation : Conversation::tms.all())
    {
        bool participant = false;
        for (Utilisateur &user : conversation.participants.list())
        {
            if (user.key().get() == m_currentUserId)
            {
                participant = true;
                break;
            }
        }
        if (participant)
            result.append(conversationMap(conversation));
    }
    return result;
}

// Authentification locale de démonstration ; remplacer par une API sécurisée en production.
QVariantMap MessagingBridge::login(const QString &identifier)
{
    logout();
    const QString normalized = identifier.trimmed();
    if (normalized.isEmpty() || normalized.contains(QChar::Null))
        return {{"success", false}, {"error", QStringLiteral("Identifiant invalide.")}};

    for (Utilisateur &user : Utilisateur::tms.all())
    {
        if (safeText(user.identifier) != normalized)
            continue;
        if (user.deleted.get())
            return {{"success", false}, {"error", QStringLiteral("Ce compte a été supprimé.")}};
        m_currentUserId = user.key().get();
        emit conversationsChanged();
        QVariantMap result = userMap(user);
        result["success"] = true;
        return result;
    }
    return {{"success", false}, {"error", QStringLiteral("Compte introuvable. Veuillez vous inscrire.")}};
}

// Crée un utilisateur TModeler après validation des informations.
QVariantMap MessagingBridge::registerUser(const QString &name, const QString &identifier)
{
    const QString trimmedName = name.trimmed();
    const QString trimmedIdentifier = identifier.trimmed();

    if (trimmedName.isEmpty())
        return {{"success", false}, {"error", QStringLiteral("Le nom est obligatoire.")}};

    if (trimmedIdentifier.isEmpty())
        return {{"success", false}, {"error", QStringLiteral("L'identifiant est obligatoire.")}};

    if (trimmedName.contains(QChar::Null) || trimmedIdentifier.contains(QChar::Null))
        return {{"success", false}, {"error", QStringLiteral("Les informations contiennent un caractère invalide.")}};

    for (Utilisateur &existingUser : Utilisateur::tms.all())
    {
        if (safeText(existingUser.identifier) == trimmedIdentifier)
            return {{"success", false}, {"error", QStringLiteral("Cet identifiant est déjà utilisé.")}};
    }

    Utilisateur user;
    user.name = sqliteText(trimmedName);
    user.identifier = sqliteText(trimmedIdentifier);
    user.bio = "";
    user.joinedAt = std::chrono::system_clock::now();
    user.deleted = false;

    if (user.create() <= 0)
        return {{"success", false}, {"error", QStringLiteral("Impossible de créer le compte.")}};

    m_currentUserId = user.key().get();
    emit conversationsChanged();

    QVariantMap result = userMap(user);
    result["success"] = true;
    result["error"] = QString();
    return result;
}

QVariantMap MessagingBridge::restoreSession()
{
    if (!m_currentUserId)
        return {};
    return currentUser();
}

void MessagingBridge::logout()
{
    m_currentUserId = 0;
    emit conversationsChanged();
}

QVariantMap MessagingBridge::currentUser() const
{
    if (!m_currentUserId)
        return {};
    Utilisateur user = Utilisateur::tms.get(m_currentUserId);
    return (user.empty() || user.deleted.get()) ? QVariantMap() : userMap(user);
}

// Modifie uniquement le profil de l'utilisateur courant.
QVariantMap MessagingBridge::updateProfile(const QString &name, const QString &bio)
{
    if (!m_currentUserId)
        return {{"success", false}, {"error", QStringLiteral("Aucune session utilisateur active.")}};
    Utilisateur user = Utilisateur::tms.get(m_currentUserId);
    if (user.empty() || user.deleted.get())
        return {{"success", false}, {"error", QStringLiteral("Compte indisponible.")}};
    if (name.trimmed().isEmpty())
        return {{"success", false}, {"error", QStringLiteral("Le nom est obligatoire.")}};
    if (name.contains(QChar::Null) || bio.contains(QChar::Null))
        return {{"success", false}, {"error", QStringLiteral("Caractère invalide.")}};
    user.name = sqliteText(name.trimmed());
    user.bio = sqliteText(bio.trimmed());
    if (!user.save())
        return {{"success", false}, {"error", QStringLiteral("Impossible d'enregistrer le profil.")}};
    QVariantMap result = userMap(user);
    result["success"] = true;
    return result;
}

// Suppression logique : conserve les relations existantes.
QVariantMap MessagingBridge::deleteAccount()
{
    if (!m_currentUserId)
        return {{"success", false}, {"error", QStringLiteral("Aucune session utilisateur active.")}};
    Utilisateur user = Utilisateur::tms.get(m_currentUserId);
    if (user.empty() || user.deleted.get())
        return {{"success", false}, {"error", QStringLiteral("Compte indisponible.")}};
    user.deleted = true;
    if (!user.save())
        return {{"success", false}, {"error", QStringLiteral("Impossible de supprimer le compte.")}};
    logout();
    return {{"success", true}};
}

QVariantList MessagingBridge::users(const QString &query) const
{
    QVariantList result;
    const QString normalized = query.trimmed().toLower();
    for (Utilisateur &user : Utilisateur::tms.all())
    {
        if (user.deleted.get())
            continue;
        const QString name = safeText(user.name);
        const QString bio = safeText(user.bio);
        if (!normalized.isEmpty() && !name.toLower().contains(normalized) && !bio.toLower().contains(normalized))
            continue;
        result.append(userMap(user));
    }
    return result;
}

QVariantMap MessagingBridge::userById(int id) const
{
    Utilisateur user = Utilisateur::tms.get(id);
    return (user.empty() || user.deleted.get()) ? QVariantMap() : userMap(user);
}

QString MessagingBridge::authorName(int id) const
{
    QVariantMap user = userById(id);
    return user.value("name", "Utilisateur").toString();
}

// Crée une conversation et ajoute automatiquement l'utilisateur courant comme participant.
int MessagingBridge::createConversation(const QString &title, int participantId)
{
    if (!m_currentUserId || title.trimmed().isEmpty())
        return 0;

    Utilisateur current = Utilisateur::tms.get(m_currentUserId);
    Utilisateur invitedParticipant;
    std::vector<Utilisateur *> participants;
    participants.push_back(&current);

    if (participantId)
    {
        invitedParticipant = Utilisateur::tms.get(participantId);
        if (!invitedParticipant.empty())
            participants.push_back(&invitedParticipant);
    }

    Conversation conversation;
    conversation.title = sqliteText(title.trimmed());
    conversation.participants = participants;
    conversation.pinned = false;
    conversation.muted = false;
    conversation.archived = false;
    conversation.updatedAt = std::chrono::system_clock::now();
    if (!conversation.create())
        return 0;

    emit conversationsChanged();
    return conversation.key().get();
}

QVariantList MessagingBridge::participants(int conversationId) const
{
    QVariantList result;
    Conversation conversation = Conversation::tms.get(conversationId);
    if (conversation.empty())
        return result;

    for (Utilisateur &user : conversation.participants.list())
        result.append(userMap(user));
    return result;
}

// Met à jour les options locales de la conversation dans TModeler.
void MessagingBridge::setPinned(int conversationId, bool pinned)
{
    Conversation conversation = Conversation::tms.get(conversationId);
    if (conversation.empty())
        return;
    conversation.pinned = pinned;
    conversation.save();
    emit conversationsChanged();
}

// Active ou désactive les notifications pour cette conversation.
void MessagingBridge::setMuted(int conversationId, bool muted)
{
    Conversation conversation = Conversation::tms.get(conversationId);
    if (conversation.empty())
        return;
    conversation.muted = muted;
    conversation.save();
    emit conversationsChanged();
}

// Archive ou restaure la conversation sans supprimer ses messages.
void MessagingBridge::setArchived(int conversationId, bool archived)
{
    Conversation conversation = Conversation::tms.get(conversationId);
    if (conversation.empty())
        return;
    conversation.archived = archived;
    conversation.save();
    emit conversationsChanged();
}

// Charge les messages associés à une conversation, dans l'ordre enregistré par TModeler.
QVariantList MessagingBridge::messagesOf(int conversationId) const
{
    QVariantList result;
    for (Message &message : Message::tms.all())
    {
        if (message.conversation.ref() == conversationId)
            result.append(messageMap(message));
    }
    return result;
}

QVariantMap MessagingBridge::lastMessage(int conversationId) const
{
    QVariantMap last;
    qint64 lastTime = -1;
    for (Message &message : Message::tms.all())
    {
        if (message.conversation.ref() != conversationId || message.deleted.get())
            continue;
        const qint64 timestamp = timeMs(message.sentAt);
        if (timestamp >= lastTime)
        {
            lastTime = timestamp;
            last = messageMap(message);
        }
    }
    return last;
}

// Envoie un message uniquement si un auteur connecté, une conversation et du texte sont valides.
bool MessagingBridge::send(int conversationId, const QString &text, int replyToId)
{
    if (!m_currentUserId || text.trimmed().isEmpty())
        return false;

    Conversation conversation = Conversation::tms.get(conversationId);
    Utilisateur author = Utilisateur::tms.get(m_currentUserId);
    if (conversation.empty() || author.empty())
        return false;

    const QVariantList conversationMembers = participants(conversationId);
    bool isParticipant = false;
    for (const QVariant &member : conversationMembers)
    {
        if (member.toMap().value("id").toInt() == m_currentUserId)
        {
            isParticipant = true;
            break;
        }
    }
    if (!isParticipant)
        return false;

    Message message;
    message.conversation = conversation;
    message.author = author;
    message.text = sqliteText(text.trimmed());
    message.sentAt = std::chrono::system_clock::now();
    message.edited = false;
    message.deleted = false;
    if (replyToId)
    {
        Message reply = Message::tms.get(replyToId);
        if (reply.empty()
            || reply.conversation.ref() != conversationId
            || reply.deleted.get())
            return false;

        message.replyTo = reply;
    }
    if (!message.create())
        return false;

    conversation.updatedAt = std::chrono::system_clock::now();
    conversation.save();
    emit messagesChanged();
    emit conversationsChanged();
    return true;
}

// Contrôle d'autorisation : seul l'auteur du message peut le modifier.
bool MessagingBridge::edit(int messageId, const QString &text)
{
    if (text.trimmed().isEmpty())
        return false;

    Message message = Message::tms.get(messageId);
    if (message.empty() || message.deleted.get() || message.author.ref() != m_currentUserId)
        return false;

    message.text = sqliteText(text.trimmed());
    message.edited = true;
    if (!message.save())
        return false;

    emit messagesChanged();
    return true;
}

// Suppression logique : l'auteur seul peut masquer le contenu tout en conservant la relation du message.
bool MessagingBridge::remove(int messageId)
{
    Message message = Message::tms.get(messageId);
    if (message.empty() || message.author.ref() != m_currentUserId)
        return false;

    message.deleted = true;
    message.text = "";
    if (!message.save())
        return false;

    emit messagesChanged();
    emit conversationsChanged();
    return true;
}

bool MessagingBridge::isMine(int authorId) const
{
    return authorId == m_currentUserId;
}

QString MessagingBridge::timeAgo(qint64 timestamp) const
{
    const qint64 seconds = (QDateTime::currentMSecsSinceEpoch() - timestamp) / 1000;
    if (seconds < 60)
        return "à l'instant";
    if (seconds < 3600)
        return QString("il y a %1 min").arg(seconds / 60);
    if (seconds < 86400)
        return QString("il y a %1 h").arg(seconds / 3600);
    return QString("il y a %1 j").arg(seconds / 86400);
}

QString publicationMediaDirectory()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/medias";
}

void initTModeler()
{
    const QString name = QStringLiteral("ngoma-%1.db").arg(NGOMA_DB_VERSION);
    const QDir dataDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    QString database = dataDir.filePath("db/" + name);
    const QString previousDatabase = QDir::current().filePath(name);
    // Le pilote SQLite du SDK ouvre directement le nom fourni.
    if (!QFileInfo::exists(database) && QFileInfo::exists(previousDatabase))
        database = previousDatabase;
    QDir().mkpath(QFileInfo(database).absolutePath());

    auto &modeler = TModeler::start()
                        .init(Tdb::Builder()
                                  .type(Tdb::Type::SQLITE)
                                  .dbName(database.toStdString())
                                  .mediaDir(publicationMediaDirectory().toStdString())
                                  .accept("ngoma.models")
                                  .get());
    modeler.geTdb(Publication::tms.dbId(), true).executeSQL("PRAGMA foreign_keys = ON");
}
