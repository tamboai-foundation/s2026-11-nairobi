#ifndef MODELS_H
#define MODELS_H

#include <QObject>

#include <model/TModel.hpp>

class Utilisateur : public TModel<Utilisateur>
{
    TM_SCHEMA(Utilisateur, "ngoma.models",
              TF(name), TF(identifier), TF(bio), TF(joinedAt), TF(deleted))

    TextField name;
    TextField identifier;
    TextField bio;
    TimeField joinedAt = init<TimeField>().format(TF::DATE_TIME);
    BoolField deleted = init<BoolField>().defaults(false);
};

class Conversation : public TModel<Conversation>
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

class Message : public TModel<Message>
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

// Incrémenter pour repartir d'une base vide.
constexpr int NGOMA_DB_VERSION = 2;

void initTModeler();

#endif // MODELS_H
#ifndef MODELS_H
#define MODELS_H

#include <QObject>

#include <model/TModel.hpp>

// Modèle d'exemple TModeler.
class Note : public TModel<Note> {
    TM_SCHEMA(Note, "ngoma.models", TF(title), TF(content))

    TextField title;
    TextField content;
};

// Incrémenter pour repartir d'une base vide.
constexpr int NGOMA_DB_VERSION = 1;

void initTModeler();

#endif // MODELS_H
