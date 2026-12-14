#include "models.h"

#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>

TM_MANAGER(Utilisateur)
TM_MANAGER(Conversation)
TM_MANAGER(Message)
TM_MANAGER(Publication)
TM_MANAGER(Commentaire)
TM_MANAGER(MentionJaime)
TM_MANAGER(Reaction)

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
