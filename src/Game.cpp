#include "../headers/Game.h"
#include "../headers/ContenuAdditionnel.h"
#include <QJsonArray>

Game::Game(const QString& titre, int annee,
            const QDateTime& dateAjout,
            const QStringList& tags,
            QObject* parent)
        : MediaItem(titre, dateAjout, tags, parent),
        m_annee(annee), m_note(0.0), m_joue(false),
        m_predecesseur(nullptr), m_successeur(nullptr)
{
}

Game::~Game()
{
    qDeleteAll(m_contenus);
    // predecesseur and successeur are weak refs - don't delete them.
}

void Game::setNote(double n)
{
    // clamp to [0, 10] so a bad GUI input can't put us in an invalid state
    const double clamped = qBound(0.0, n, 10.0);
    if (qFuzzyCompare(m_note, clamped)) return;
    m_note = clamped;
    emit noteChangee(m_note);
}

void Game::setJoue(bool j)
{
    if (m_joue == j) return;
    m_joue = j;
    emit statutJoueChange(m_joue);
}

void Game::ajouterContenu(ContenuAdditionnel* c)
{
    if (!c) return;
    c->setParent(this);
    m_contenus.append(c);
}

bool Game::retirerContenu(ContenuAdditionnel* c)
{
    if (!c) return false;
    const int idx = m_contenus.indexOf(c);
    if (idx < 0) return false;
    delete m_contenus.takeAt(idx);
    return true;
}

QJsonObject Game::toJson() const
{
    QJsonObject obj;
    obj["type"] = metaObject()->className();   // Qt gives us the real class name
    obj["titre"] = m_titre;
    obj["annee"] = m_annee;
    obj["editeur"]  = m_editeur;
    obj["note"] = m_note;
    obj["joue"] = m_joue;
    obj["jaquette"] = m_jaquette;
    obj["tags"]  = QJsonArray::fromStringList(m_tags);
    if (m_dateAjout.isValid())
        obj["dateAjout"] = m_dateAjout.toString(Qt::ISODate);

    // polymorphic dispatch: each child writes itself
    QJsonArray contenus;
    for (auto* c : m_contenus)
        contenus.append(c->toJson());
    obj["contenus"] = contenus;

    // store neighbours by title (actual pointers rewired after load)
    if (m_predecesseur) obj["predecesseur"] = m_predecesseur->titre();
    if (m_successeur) obj["successeur"] = m_successeur->titre();

    return obj;
}
