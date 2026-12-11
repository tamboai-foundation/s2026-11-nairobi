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
