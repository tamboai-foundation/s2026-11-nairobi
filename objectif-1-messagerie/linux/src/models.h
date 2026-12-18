#ifndef MODELS_H
#define MODELS_H

#include <QString>

#include <model/TModel.hpp>

// TModeler C++ (Eclipse) : mêmes packages qu'en Kotlin (ai.tambo.tmodeler.*)
using namespace ai::tambo::tmodeler;

template<typename Model>
class NgomaModel : public TModel<Model>
{
public:
    Tclass *clazz3() override
    {
        // Le SDK utilise cette description pour nommer la table référencée par un ModelField.
        return &Tob::clazz3()->package("ngoma.models");
    }
};

class Utilisateur : public NgomaModel<Utilisateur>
{
    TM_SCHEMA(Utilisateur, "ngoma.models",
              TF(name), TF(identifier), TF(bio), TF(joinedAt), TF(deleted))

    TextField name;
    TextField identifier;
    TextField bio;
    TimeField joinedAt = init<TimeField>().format(TF::DATE_TIME);
    BoolField deleted = init<BoolField>().defaults(false);
};

class Conversation : public NgomaModel<Conversation>
{
    TM_SCHEMA(Conversation, "ngoma.models",
              TF(title), TF(participants), TF(pinned), TF(muted), TF(archived), TF(updatedAt))

    TextField title;
    ListField<Utilisateur> participants;
    BoolField pinned = init<BoolField>().defaults(false);
    BoolField muted = init<BoolField>().defaults(false);
    BoolField archived = init<BoolField>().defaults(false);
    TimeField updatedAt = init<TimeField>().format(TF::DATE_TIME);
};

class Message : public NgomaModel<Message>
{
    TM_SCHEMA(Message, "ngoma.models",
              TF(conversation), TF(author), TF(text), TF(replyTo), TF(sentAt), TF(edited), TF(deleted))

    ModelField<Conversation> conversation;
    ModelField<Utilisateur> author;
    TextField text;
    ModelField<Message> replyTo = init<ModelField<Message>>().onDelete(TF::SET_NULL);
    TimeField sentAt = init<TimeField>().format(TF::DATE_TIME);
    BoolField edited = init<BoolField>().defaults(false);
    BoolField deleted = init<BoolField>().defaults(false);
};



class Reaction : public NgomaModel<Reaction>
{
    TM_SCHEMA(Reaction, "ngoma.models", TF(auteur), TF(message), TF(emoji), TF(cle))
    ModelField<Utilisateur> auteur = init<ModelField<Utilisateur>>().notNull().onDelete(TF::CASCADE);
    ModelField<Message> message = init<ModelField<Message>>().notNull().onDelete(TF::CASCADE);
    TextField emoji;
    // une reaction par auteur, message et emoji
    TextField cle = init<TextField>().notNull().unique();
};


class Publication : public NgomaModel<Publication>
{
    TM_SCHEMA(Publication, "ngoma.models",
              TF(auteur), TF(legende), TF(fichier), TF(typeMedia), TF(datePublication), TF(modifiee))

    ModelField<Utilisateur> auteur = init<ModelField<Utilisateur>>().notNull().onDelete(TF::CASCADE);
    TextField legende;
    TextField fichier;
    TextField typeMedia;
    TimeField datePublication = init<TimeField>().format(TF::DATE_TIME);
    BoolField modifiee = init<BoolField>().defaults(false);
};

class Commentaire : public NgomaModel<Commentaire>
{
    TM_SCHEMA(Commentaire, "ngoma.models",
              TF(publication), TF(auteur), TF(parent), TF(texte), TF(datePublication), TF(modifie), TF(supprime))

    ModelField<Publication> publication = init<ModelField<Publication>>().notNull().onDelete(TF::CASCADE);
    ModelField<Utilisateur> auteur = init<ModelField<Utilisateur>>().notNull().onDelete(TF::CASCADE);
    ModelField<Commentaire> parent = init<ModelField<Commentaire>>().onDelete(TF::CASCADE);
    TextField texte;
    TimeField datePublication = init<TimeField>().format(TF::DATE_TIME);
    BoolField modifie = init<BoolField>().defaults(false);
    BoolField supprime = init<BoolField>().defaults(false);
};

class MentionJaime : public NgomaModel<MentionJaime>
{
    TM_SCHEMA(MentionJaime, "ngoma.models", TF(auteur), TF(publication), TF(commentaire), TF(cle))

    ModelField<Utilisateur> auteur = init<ModelField<Utilisateur>>().notNull().onDelete(TF::CASCADE);
    ModelField<Publication> publication = init<ModelField<Publication>>().notNull().onDelete(TF::CASCADE);
    ModelField<Commentaire> commentaire = init<ModelField<Commentaire>>().onDelete(TF::CASCADE);
    // Une réaction par auteur et par cible, même si deux insertions arrivent en même temps.
    TextField cle = init<TextField>().notNull().unique();
};

constexpr int NGOMA_DB_VERSION = 3;

QString publicationMediaDirectory();
void initTModeler();

#endif // MODELS_H
