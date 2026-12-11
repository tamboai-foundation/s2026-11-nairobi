#include "models.h"

#include <QDir>
#include <QStandardPaths>
#include <string>

TM_MANAGER(Utilisateur)
TM_MANAGER(Conversation)
TM_MANAGER(Message)
TM_MANAGER(Publication)
TM_MANAGER(Commentaire)
TM_MANAGER(MentionJaime)

void initTModeler()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/db";
    QDir().mkpath(dir);

    TModeler::start()
        .init(Tdb::Builder()
                  .type(Tdb::Type::SQLITE)
                  .dbDir(dir.toStdString())
                  .dbName("ngoma-" + std::to_string(NGOMA_DB_VERSION) + ".db")
                  .accept("ngoma.models")
                  .get());
}
