#include <QDir>
#include <QTemporaryDir>
#include <QTest>

#include "models.h"
#include "publicationsbridge.h"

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
};

QTEST_GUILESS_MAIN(TestPublications)
#include "test_publications.moc"
