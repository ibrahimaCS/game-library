#ifndef GAME_H
#define GAME_H

#include "MediaItem.h"
#include <QList>

class ContenuAdditionnel;

/**
 * @file Game.h
 * @brief A video game with its metadata and additional contents.
 * @author Ibrahima DIABY
 */

/**
 * @class Game
 * @brief Owns its DLCs/Mods, references its predecessor/successor weakly.
 * The note is kept in [0, 10]. Predecessor and successor are reflexive,
 * non-owning links serialised by title and re-wired after load.
 */
class Game : public MediaItem
{
    Q_OBJECT
public:
    /**
     * @brief Build a Game with a title and a release year.
     * @param titre  Display title.
     * @param annee  Release year (quick access, redundant with dateAjout).
     * @param dateAjout Full release date; leave empty if only the year is known.
     * @param tags  Optional initial tag list.
     * @param parent  Qt parent for ownership.
     */
    Game(const QString& titre, int annee,
            const QDateTime& dateAjout = {},
            const QStringList& tags = {},
            QObject* parent = nullptr);
    ~Game() override;

    int annee() const {
        return m_annee;
    }

    const QString& editeur() const {
        return m_editeur;
    }

    double note() const {
        return m_note;
    }

    bool estJoue() const {
        return m_joue;
    }

    const QString& jaquette() const {
        return m_jaquette;
    }

    const QList<ContenuAdditionnel*>& contenus() const {
        return m_contenus;
    }

    Game* predecesseur() const {
        return m_predecesseur;
    }

    Game* successeur() const {
        return m_successeur;
    }

    /**
     * @brief Serialise the game, its contents and its neighbours (by title).
     */
    QJsonObject toJson() const override;


public slots:
    void setAnnee(int a) {
        m_annee = a;
    }

    void setEditeur(const QString& e) {
        m_editeur = e;
    }

    void setJaquette(const QString& j) {
        m_jaquette = j;
    }

    void setPredecesseur(Game* g) {
        m_predecesseur = g;
    }

    void setSuccesseur(Game* g) {
        m_successeur = g;
    }

    // Clamp to [0, 10] and emit noteChangee() on real change.
    void setNote(double n);

    // Emit statutJoueChange() on real change.
    void setJoue(bool j);

    // Append an additional content and take ownership (no-op if nullptr).
    void ajouterContenu(ContenuAdditionnel* c);
    // Remove and delete an additional content owned by this game.
    bool retirerContenu(ContenuAdditionnel* c);


signals:
    // Emitted after the note changed (clamped value).
    void noteChangee(double);

    // Emitted after the played status changed.
    void statutJoueChange(bool);

private:
    int m_annee;
    QString m_editeur;
    double m_note;
    bool m_joue;
    QString m_jaquette;
    QList<ContenuAdditionnel*> m_contenus;
    Game* m_predecesseur;   // weak ref
    Game* m_successeur;     // weak ref
};

#endif

