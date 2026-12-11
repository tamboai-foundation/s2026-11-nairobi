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
};

QTEST_GUILESS_MAIN(TestPublications)
#include "test_publications.moc"
