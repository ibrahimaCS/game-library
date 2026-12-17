#include "../headers/MediaItem.h"
#include "../headers/Platform.h"
#include "../headers/Game.h"
#include "../headers/ContenuAdditionnel.h"
#include <QJsonArray>

MediaItem::MediaItem(const QString& titre,
                    const QDateTime& dateAjout,
                    const QStringList& tags,
                    QObject* parent)
    : QObject(parent), m_titre(titre), m_tags(tags), m_dateAjout(dateAjout)
{
}

void MediaItem::setTitre(const QString& titre)
{
    if (titre == m_titre) return;
    m_titre = titre;
    emit titreChange(m_titre);
}

void MediaItem::ajouterTag(const QString& tag)
{
    // skip empty tags and duplicates
    if (tag.isEmpty() || m_tags.contains(tag)) return;
    m_tags.append(tag);
    emit tagsChanges();
}

void MediaItem::retirerTag(const QString& tag)
{
    if (m_tags.removeOne(tag))
        emit tagsChanges();
}



MediaItem* MediaItem::fromJson(const QJsonObject& obj)
{
    const QString type = obj.value("type").toString();
    const QDateTime date = QDateTime::fromString(
        obj.value("dateAjout").toString(), Qt::ISODate);

    // tags live as a JSON array
    QStringList tags;
    for (const auto& t : obj.value("tags").toArray())
        tags.append(t.toString());

    if (type == "Platform") {
        auto* p = new Platform(obj.value("titre").toString(), date, tags);
        p->setFabricant(obj.value("fabricant").toString());

        // recursively rebuild the games of this platform
        for (const auto& j : obj.value("jeux").toArray()) {
            MediaItem* child = MediaItem::fromJson(j.toObject());
            if (auto* game = qobject_cast<Game*>(child))
                p->ajouterJeu(game);
        }
        return p;
    }

    if (type == "Game") {
        auto* g = new Game(obj.value("titre").toString(),
                            obj.value("annee").toInt(),
                            date, tags);
        g->setEditeur(obj.value("editeur").toString());
        g->setNote(obj.value("note").toDouble());
        g->setJoue(obj.value("joue").toBool());
        g->setJaquette(obj.value("jaquette").toString());

        // rebuild additional contents
        for (const auto& c : obj.value("contenus").toArray()) {
            ContenuAdditionnel* cont = ContenuAdditionnel::fromJson(c.toObject());
            if (cont != nullptr)
                g->ajouterContenu(cont);
        }
        return g;
    }

    return nullptr;
}

