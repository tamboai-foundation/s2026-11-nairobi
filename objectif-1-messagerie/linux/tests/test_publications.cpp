#include <QDir>
#include <QTemporaryDir>
#include <QTest>

#include "models.h"
#include "publicationsbridge.h"
#include "viewmodels.hpp"

class TestPublications : public QObject
{
    Q_OBJECT

    QTemporaryDir data;
    const QString previousDirectory = QDir::currentPath();

private slots:
    void initTestCase()
    {
        // Isoler aussi les bases des anciennes versions ouvertes depuis le dossier courant.
        QVERIFY(data.isValid());
        QVERIFY(QDir::setCurrent(data.path()));
        QVERIFY(qputenv("XDG_DATA_HOME", data.path().toUtf8()));
        initTModeler();
    }

    void cleanupTestCase()
    {
        QVERIFY(QDir::setCurrent(previousDirectory));
    }

    void cleanup()
    {
        // Une assertion interrompue ne doit pas laisser un fil au test suivant.
        for (auto &post : Publication::tms.all())
            QVERIFY(post.del() > 0);
    }

    void emptyIdentifierClearsSession()
    {
        PublicationsBridge bridge;
        QVERIFY(bridge.openDemoSession("awa@example.test", "Awa") > 0);
        QCOMPARE(bridge.openDemoSession("   ", "Moi"), 0);
        QCOMPARE(bridge.currentUserId(), 0);
        QVERIFY(!bridge.error().isEmpty());
        QVERIFY(!bridge.publish("Sans auteur", {}));
        QVERIFY(bridge.posts().isEmpty());
    }

    void publicationCrudWithStoredAuthor()
    {
        Utilisateur author;
        author.identifier = "jude@example.test";
        author.name = "Jude";
        QVERIFY(author.create() > 0);
        const int authorId = author.key().get();

        PublicationsBridge bridge;
        bridge.setCurrentUserId(authorId);
        QVERIFY(!bridge.publish("   ", {}));
        QVERIFY(bridge.publish("  Nairobi  ", {}));
        QCOMPARE(bridge.posts().size(), 1);
        const auto post = bridge.posts().first().toMap();
        const int id = post.value("id").toInt();
        QCOMPARE(post.value("authorId").toInt(), authorId);
        QCOMPARE(post.value("authorName").toString(), QStringLiteral("Jude"));
        QCOMPARE(post.value("caption").toString(), QStringLiteral("Nairobi"));
        QVERIFY(!bridge.editPost(id, "  "));
        QVERIFY(bridge.editPost(id, "L'équipe Nairobi"));

        PublicationsBridge reader;
        reader.setCurrentUserId(authorId);
        QCOMPARE(reader.posts().size(), 1);
        const auto updated = reader.posts().first().toMap();
        QCOMPARE(updated.value("id").toInt(), id);
        QCOMPARE(updated.value("caption").toString(), QStringLiteral("L'équipe Nairobi"));
        QVERIFY(updated.value("edited").toBool());
        QVERIFY(reader.removePost(id));
        QVERIFY(reader.posts().isEmpty());
        QVERIFY(!bridge.editPost(id, "Publication supprimée"));
        QVERIFY(!bridge.addComment(id, "Trop tard", 0));
        QVERIFY(!bridge.removePost(id));
        QVERIFY(Publication::tms.all().empty());
    }

    void repliesKeepTheirParentAndPublication()
    {
        PublicationsBridge bridge;
        const int jude = bridge.openDemoSession("jude@example.test", "Jude");
        QVERIFY(jude > 0);
        QVERIFY(bridge.publish("Première", {}));
        const int first = bridge.posts().first().toMap().value("id").toInt();
        QVERIFY(bridge.publish("Seconde", {}));
        const int second = bridge.posts().first().toMap().value("id").toInt();
        QVERIFY(!bridge.addComment(first, "  ", 0));
        QVERIFY(bridge.addComment(first, "Question", 0));
        const int root = bridge.comments().last().toMap().value("id").toInt();
        QVERIFY(!bridge.addComment(second, "Mauvaise publication", root));

        const int awa = bridge.openDemoSession("awa@example.test", "Awa");
        QVERIFY(awa > 0 && awa != jude);
        QVERIFY(bridge.addComment(first, "Réponse", root));
        const int reply = bridge.comments().last().toMap().value("id").toInt();
        bridge.setCurrentUserId(jude);
        QVERIFY(!bridge.addComment(second, "Autre fil", reply));
        QVERIFY(bridge.addComment(first, "Merci", reply));

        PublicationsBridge reader;
        QCOMPARE(reader.comments().size(), 3);
        const auto answer = reader.comments().last().toMap();
        QCOMPARE(answer.value("authorId").toInt(), jude);
        QCOMPARE(answer.value("parentId").toInt(), reply);
        QCOMPARE(answer.value("postId").toInt(), first);
        QCOMPARE(answer.value("text").toString(), QStringLiteral("Merci"));
        QCOMPARE(reader.posts().first().toMap().value("commentCount").toInt(), 0);
        QCOMPARE(reader.posts().last().toMap().value("commentCount").toInt(), 3);
        reader.setCurrentUserId(awa);
        QVERIFY(reader.removeComment(reply));
        QVERIFY(!reader.addComment(first, "Trop tard", reply));
        reader.setCurrentUserId(jude);
        QVERIFY(reader.removePost(first));
        QVERIFY(reader.comments().isEmpty());
        QVERIFY(reader.removePost(second));
    }

    void authorPermissionsAndReplies()
    {
        PublicationsBridge bridge;
        const int awa = bridge.openDemoSession("awa@example.test", "Awa");
        QVERIFY(awa > 0);
        QVERIFY(bridge.publish("L'équipe", {}));
        const auto post = bridge.posts().first().toMap();
        QCOMPARE(post.value("caption").toString(), QStringLiteral("L'équipe"));
        const int postId = post.value("id").toInt();
        QVERIFY(bridge.addComment(postId, "Bonjour", 0));
        const int root = bridge.comments().first().toMap().value("id").toInt();

        const int kofi = bridge.openDemoSession("kofi@example.test", "Kofi");
        QVERIFY(kofi > 0 && kofi != awa);
        QVERIFY(!bridge.editPost(postId, "Autre auteur"));
        QVERIFY(!bridge.removePost(postId));
        QVERIFY(!bridge.editComment(root, "Autre auteur"));
        QVERIFY(!bridge.removeComment(root));
        QVERIFY(bridge.toggleLike(postId));
        QVERIFY(bridge.addComment(postId, "Salut", root));

        bridge.setCurrentUserId(awa);
        const auto updated = bridge.posts().first().toMap();
        QCOMPARE(updated.value("likeCount").toInt(), 1);
        QVERIFY(!updated.value("liked").toBool());
        QVERIFY(bridge.removeComment(root));
        QCOMPARE(bridge.comments().size(), 2);
        QVERIFY(bridge.comments().first().toMap().value("deleted").toBool());
        QCOMPARE(bridge.comments().last().toMap().value("parentId").toInt(), root);
        QVERIFY(!bridge.toggleCommentLike(root));
        QVERIFY(bridge.removePost(postId));
        QVERIFY(bridge.comments().isEmpty());
        QVERIFY(MentionJaime::tms.all().empty());
    }
    // ---- F1-16 : réponses aux messages ----

    void replyKeepsLinkToOriginalMessage()
    {
        MessagingBridge bridge;
        const int awa = bridge.login("test-awa").value("id").toInt();
        const int kofi = bridge.login("test-kofi").value("id").toInt();
        QVERIFY(awa > 0 && kofi > 0 && awa != kofi);

        bridge.login("test-awa");
        const int conv = bridge.createConversation("Test réponses", kofi);
        QVERIFY(conv > 0);
        QVERIFY(bridge.send(conv, "Bonjour", 0));
        const int original = bridge.messagesOf(conv).last().toMap().value("id").toInt();

        bridge.login("test-kofi");
        QVERIFY(bridge.send(conv, "Salut Awa", original));
        const auto reply = bridge.messagesOf(conv).last().toMap();
        QCOMPARE(reply.value("replyToId").toInt(), original);
        QCOMPARE(reply.value("authorId").toInt(), kofi);
        QCOMPARE(reply.value("text").toString(), QStringLiteral("Salut Awa"));
    }

    void invalidReplyIsRefused()
    {
        MessagingBridge bridge;
        const int kofi = bridge.login("test-kofi").value("id").toInt();
        bridge.login("test-awa");
        const int convA = bridge.createConversation("Conversation A", kofi);
        const int convB = bridge.createConversation("Conversation B", kofi);
        QVERIFY(bridge.send(convB, "Dans B", 0));
        const int inB = bridge.messagesOf(convB).last().toMap().value("id").toInt();

        QVERIFY(!bridge.send(convA, "Autre conversation", inB));
        QVERIFY(!bridge.send(convA, "Message inexistant", 999999));
        QVERIFY(bridge.messagesOf(convA).isEmpty());
    }

    void deletedOriginalKeepsRepliesButCannotBeAnswered()
    {
        MessagingBridge bridge;
        const int kofi = bridge.login("test-kofi").value("id").toInt();
        bridge.login("test-awa");
        const int conv = bridge.createConversation("Suppression", kofi);
        QVERIFY(bridge.send(conv, "À supprimer", 0));
        const int original = bridge.messagesOf(conv).last().toMap().value("id").toInt();

        bridge.login("test-kofi");
        QVERIFY(bridge.send(conv, "Réponse", original));

        bridge.login("test-awa");
        QVERIFY(bridge.remove(original));
        const auto messages = bridge.messagesOf(conv);
        QCOMPARE(messages.size(), 2);
        QVERIFY(messages.first().toMap().value("deleted").toBool());
        QCOMPARE(messages.last().toMap().value("replyToId").toInt(), original);
        QVERIFY(!bridge.send(conv, "Trop tard", original));
    }

    void onlyParticipantsAndAuthorsCanAct()
    {
        MessagingBridge bridge;
        const int kofi = bridge.login("test-kofi").value("id").toInt();
        bridge.login("test-awa");
        const int conv = bridge.createConversation("Privée", kofi);
        QVERIFY(bridge.send(conv, "Secret", 0));
        const int original = bridge.messagesOf(conv).last().toMap().value("id").toInt();

        bridge.login("test-intrus");
        QVERIFY(!bridge.send(conv, "Je m'incruste", original));
        QVERIFY(!bridge.edit(original, "Piraté"));
        QVERIFY(!bridge.remove(original));

        bridge.login("test-kofi");
        QVERIFY(!bridge.edit(original, "Pas mon message"));
        QVERIFY(!bridge.remove(original));

        bridge.login("test-awa");
        QVERIFY(bridge.edit(original, "Modifié"));
        const auto updated = bridge.messagesOf(conv).last().toMap();
        QCOMPARE(updated.value("text").toString(), QStringLiteral("Modifié"));
        QVERIFY(updated.value("edited").toBool());
    }

    void apostropheIsStoredAsTyped()
    {
        MessagingBridge bridge;
        const int kofi = bridge.login("test-kofi").value("id").toInt();
        bridge.login("test-awa");
        const int conv = bridge.createConversation("Apostrophes", kofi);
        QVERIFY(bridge.send(conv, "Tu peux m'envoyer l'équipe ?", 0));
        QCOMPARE(bridge.messagesOf(conv).last().toMap().value("text").toString(),
                 QStringLiteral("Tu peux m'envoyer l'équipe ?"));
    }
};

QTEST_GUILESS_MAIN(TestPublications)
#include "test_publications.moc"
