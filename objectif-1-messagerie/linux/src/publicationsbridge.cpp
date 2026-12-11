#include "publicationsbridge.h"

#include "models.h"

#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QMimeDatabase>
#include <QSet>
#include <QUuid>

#include <algorithm>
#include <any>
#include <functional>
#include <utility>

namespace {

bool activeUser(Utilisateur &user)
{
    return user.isCreated() && !user.isNull() && !user.deleted.get();
}

QString mediaPath(const QString &name)
{
    if (name.isEmpty() || name == "." || name == ".." || QFileInfo(name).fileName() != name)
        return {};
    return QDir(publicationMediaDirectory()).filePath(name);
}

QString fieldText(const BaseField &field)
{
    const auto value = field.getValue();
    const auto *text = std::any_cast<std::string>(&value);
    return text ? QString::fromStdString(*text) : QString{};
}

qint64 timestamp(const TimeField &date)
{
    return QDateTime::fromString(fieldText(date), Qt::ISODate).toMSecsSinceEpoch();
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
    reload();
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
    reload();
}

int PublicationsBridge::openDemoSession(const QString &identifier, const QString &name)
{
    // L'écran d'authentification de départ simule une session. Ses auteurs
    // restent distincts des futurs comptes authentifiés.
    const QString normalized = identifier.trimmed().toCaseFolded();
    if (normalized.isEmpty()) {
        setCurrentUserId(0);
        fail(tr("Saisissez un téléphone ou une adresse e-mail."));
        return 0;
    }
    const auto digest = QCryptographicHash::hash(normalized.toUtf8(),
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

bool PublicationsBridge::saved()
{
    clearError();
    reload();
    return true;
}

bool PublicationsBridge::publish(const QString &caption, const QUrl &media)
{
    auto author = Utilisateur::tms.get(m_currentUserId);
    if (!activeUser(author))
        return fail(tr("Connectez-vous pour publier."));

    const QString text = caption.trimmed();
    if (text.isEmpty() && media.isEmpty())
        return fail(tr("Ajoutez une légende, une photo ou une vidéo."));

    QString fileName;
    QString mediaType;
    if (!media.isEmpty()) {
        const QFileInfo source(media.toLocalFile());
        if (!media.isLocalFile() || !source.isFile() || !source.isReadable())
            return fail(tr("Le fichier sélectionné est inaccessible."));

        const QMimeType mime = QMimeDatabase().mimeTypeForFile(source, QMimeDatabase::MatchContent);
        if (mime.name().startsWith("image/"))
            mediaType = "image";
        else if (mime.name().startsWith("video/"))
            mediaType = "video";
        else
            return fail(tr("Choisissez une photo ou une vidéo."));

        fileName = QUuid::createUuid().toString(QUuid::WithoutBraces) + "." + mime.preferredSuffix();
        if (!QDir().mkpath(publicationMediaDirectory()) || !QFile::copy(source.filePath(), mediaPath(fileName)))
            return fail(tr("Impossible d’enregistrer le média de la publication."));
    }

    Publication post;
    post.auteur = author;
    post.legende = sqliteText(text);
    post.fichier = fileName.toStdString();
    post.typeMedia = mediaType.toStdString();
    post.datePublication.setValue(currentTimestamp());
    if (post.create() <= 0) {
        if (!fileName.isEmpty())
            QFile::remove(mediaPath(fileName));
        return fail(tr("Impossible d’enregistrer la publication."));
    }
    return saved();
}

bool PublicationsBridge::editPost(int id, const QString &caption)
{
    auto post = Publication::tms.get(id);
    auto author = Utilisateur::tms.get(m_currentUserId);
    if (!post.isCreated() || !activeUser(author) || post.auteur.ref() != m_currentUserId)
        return fail(tr("Seul l’auteur peut modifier cette publication."));

    const QString text = caption.trimmed();
    if (text.isEmpty() && fieldText(post.fichier).isEmpty())
        return fail(tr("Ajoutez une légende à cette publication."));

    post.legende = sqliteText(text);
    post.modifiee = true;
    if (post.update() <= 0)
        return fail(tr("Impossible de modifier la publication."));
    return saved();
}

bool PublicationsBridge::removePost(int id)
{
    auto post = Publication::tms.get(id);
    auto author = Utilisateur::tms.get(m_currentUserId);
    if (!post.isCreated() || !activeUser(author) || post.auteur.ref() != m_currentUserId)
        return fail(tr("Seul l’auteur peut supprimer cette publication."));

    const QString file = mediaPath(fieldText(post.fichier));
    if (post.del() <= 0)
        return fail(tr("Impossible de supprimer la publication."));
    if (!file.isEmpty())
        QFile::remove(file);
    return saved();
}

bool PublicationsBridge::toggleLike(int id)
{
    auto post = Publication::tms.get(id);
    return toggleLike(post);
}

bool PublicationsBridge::toggleCommentLike(int id)
{
    auto comment = Commentaire::tms.get(id);
    if (!comment.isCreated() || comment.supprime.get())
        return fail(tr("Ce commentaire n’est plus disponible."));
    auto post = Publication::tms.get(comment.publication.ref());
    return toggleLike(post, &comment);
}

bool PublicationsBridge::toggleLike(Publication &publication, Commentaire *comment)
{
    auto author = Utilisateur::tms.get(m_currentUserId);
    if (!publication.isCreated() || !activeUser(author))
        return fail(tr("Cette réaction ne peut pas être enregistrée."));

    const int parentId = comment ? comment->key().get() : 0;
    const auto key = QStringLiteral("%1:%2:%3").arg(m_currentUserId).arg(publication.key().get()).arg(parentId);
    MentionJaime like;
    auto matches = MentionJaime::tms.with(like).filter(like.cle == key.toStdString());
    if (matches.empty()) {
        like.cle = key.toStdString();
        like.auteur = author;
        like.publication = publication;
        if (comment)
            like.commentaire = *comment;
        if (like.create() <= 0)
            return fail(tr("Impossible d’ajouter la réaction."));
    } else if (matches.front().del() <= 0) {
        return fail(tr("Impossible de retirer la réaction."));
    }
    return saved();
}

bool PublicationsBridge::addComment(int postId, const QString &text, int parentId)
{
    auto post = Publication::tms.get(postId);
    auto author = Utilisateur::tms.get(m_currentUserId);
    const QString body = text.trimmed();
    if (!post.isCreated() || !activeUser(author) || body.isEmpty())
        return fail(tr("Impossible d’ajouter ce commentaire."));

    Commentaire comment;
    if (parentId != 0) {
        auto parent = Commentaire::tms.get(parentId);
        if (!parent.isCreated() || parent.supprime.get() || parent.publication.ref() != postId)
            return fail(tr("Ce commentaire n’est plus disponible pour une réponse."));

        // Le panneau présente un seul niveau de réponses par discussion.
        if (!parent.parent.empty())
            parent = Commentaire::tms.get(parent.parent.ref());
        comment.parent = parent;
    }
    comment.publication = post;
    comment.auteur = author;
    comment.texte = sqliteText(body);
    comment.datePublication.setValue(currentTimestamp());
    if (comment.create() <= 0)
        return fail(tr("Impossible d’enregistrer le commentaire."));
    return saved();
}

bool PublicationsBridge::editComment(int id, const QString &text)
{
    auto comment = Commentaire::tms.get(id);
    auto author = Utilisateur::tms.get(m_currentUserId);
    if (!comment.isCreated() || comment.supprime.get() || !activeUser(author)
        || comment.auteur.ref() != m_currentUserId) {
        return fail(tr("Seul l’auteur peut modifier ce commentaire."));
    }
    const QString body = text.trimmed();
    if (body.isEmpty())
        return fail(tr("Saisissez un commentaire."));

    comment.texte = sqliteText(body);
    comment.modifie = true;
    if (comment.update() <= 0)
        return fail(tr("Impossible de modifier le commentaire."));
    return saved();
}

bool PublicationsBridge::removeComment(int id)
{
    auto comment = Commentaire::tms.get(id);
    auto author = Utilisateur::tms.get(m_currentUserId);
    if (!comment.isCreated() || comment.supprime.get() || !activeUser(author)
        || comment.auteur.ref() != m_currentUserId) {
        return fail(tr("Seul l’auteur peut supprimer ce commentaire."));
    }
    comment.texte = std::string{};
    comment.supprime = true;
    if (comment.update() <= 0)
        return fail(tr("Impossible de supprimer le commentaire."));
    return saved();
}

void PublicationsBridge::reload()
{
    QHash<int, QString> names;
    for (auto &user : Utilisateur::tms.all()) {
        if (activeUser(user))
            names.insert(user.key().get(), fieldText(user.name));
    }
    const QString unknownAuthor = tr("Utilisateur");

    QHash<int, int> postLikes;
    QHash<int, int> commentLikes;
    QSet<int> likedPosts;
    QSet<int> likedComments;
    for (auto &like : MentionJaime::tms.all()) {
        if (like.commentaire.empty()) {
            const int id = like.publication.ref();
            ++postLikes[id];
            if (like.auteur.ref() == m_currentUserId)
                likedPosts.insert(id);
        } else {
            const int id = like.commentaire.ref();
            ++commentLikes[id];
            if (like.auteur.ref() == m_currentUserId)
                likedComments.insert(id);
        }
    }

    QHash<int, int> commentCounts;
    QVariantList comments;
    auto storedComments = Commentaire::tms.all();
    std::ranges::sort(storedComments, {}, [](const Commentaire &comment) { return comment.key().get(); });
    for (auto &comment : storedComments) {
        const int id = comment.key().get();
        const int postId = comment.publication.ref();
        if (!comment.supprime.get())
            ++commentCounts[postId];
        comments.append(QVariantMap{
            {"id", id},
            {"postId", postId},
            {"parentId", comment.parent.empty() ? 0 : comment.parent.ref()},
            {"authorId", comment.auteur.ref()},
            {"authorName", names.value(comment.auteur.ref(), unknownAuthor)},
            {"text", fieldText(comment.texte)},
            {"time", timestamp(comment.datePublication)},
            {"edited", comment.modifie.get()},
            {"deleted", comment.supprime.get()},
            {"likeCount", commentLikes.value(id)},
            {"liked", likedComments.contains(id)},
        });
    }

    QVariantList posts;
    auto storedPosts = Publication::tms.all();
    std::ranges::sort(storedPosts, std::greater{}, [](const Publication &post) { return post.key().get(); });
    for (auto &post : storedPosts) {
        const int id = post.key().get();
        const QString path = mediaPath(fieldText(post.fichier));
        posts.append(QVariantMap{
            {"id", id},
            {"authorId", post.auteur.ref()},
            {"authorName", names.value(post.auteur.ref(), unknownAuthor)},
            {"caption", fieldText(post.legende)},
            {"mediaPath", path.isEmpty() ? QString{} : QUrl::fromLocalFile(path).toString()},
            {"mediaType", fieldText(post.typeMedia)},
            {"time", timestamp(post.datePublication)},
            {"edited", post.modifiee.get()},
            {"likeCount", postLikes.value(id)},
            {"liked", likedPosts.contains(id)},
            {"commentCount", commentCounts.value(id)},
        });
    }

    if (m_posts != posts) {
        m_posts = std::move(posts);
        emit postsChanged();
    }
    if (m_comments != comments) {
        m_comments = std::move(comments);
        emit commentsChanged();
    }
}
