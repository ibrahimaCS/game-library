#include "../headers/Platform.h"
#include "../headers/Game.h"
#include <QJsonArray>

Platform::Platform(const QString& nom,
                    const QDateTime& dateAjout,
                    const QStringList& tags,
                    QObject* parent)
    : MediaItem(nom, dateAjout, tags, parent)
{
}

Platform::~Platform()
{
    // the Platform owns its Games (and transitively their contents)
    qDeleteAll(m_jeux);
}

void Platform::ajouterJeu(Game* jeu)
{
    if (!jeu) return;
    jeu->setParent(this);
    m_jeux.append(jeu);
}

bool Platform::retirerJeu(Game* jeu)
{
    if (!jeu) return false;
    const int idx = m_jeux.indexOf(jeu);
    if (idx < 0) return false;
    delete m_jeux.takeAt(idx);
    return true;
}

QJsonObject Platform::toJson() const
{
    QJsonObject obj;
    obj["type"] = metaObject()->className();
    obj["titre"]  = m_titre;
    obj["fabricant"] = m_fabricant;
    obj["tags"] = QJsonArray::fromStringList(m_tags);
    if (m_dateAjout.isValid())
        obj["dateAjout"] = m_dateAjout.toString(Qt::ISODate);

    QJsonArray jeux;
    for (auto* g : m_jeux)
        jeux.append(g->toJson());
    obj["jeux"] = jeux;

    return obj;
}

