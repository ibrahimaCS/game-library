#ifndef PLATFORM_H
#define PLATFORM_H

#include "MediaItem.h"
#include <QList>

class Game;

/**
 * @file Platform.h
 * @brief A gaming platform (PC, PS5, Switch...) that owns its Games.
 * @author Ibrahima DIABY
 */

/**
 * @class Platform
 * @brief Container node for Games.
 * Owns the Games it holds and deletes them in its destructor.
 */
class Platform : public MediaItem
{
    Q_OBJECT
public:
    /**
     * @brief Build a Platform with its name and optional metadata.
     * @param nom  Platform name used as display title.
     * @param dateAjout Release date of the platform; leave empty if unknown.
     * @param tags  Optional initial tag list.
     * @param parent  Qt parent for ownership.
     */
    explicit Platform(const QString& nom,
                        const QDateTime& dateAjout = {},
                        const QStringList& tags = {},
                        QObject* parent = nullptr);
    ~Platform() override;

    // Manufacturer name (Nintendo, Sony, Microsoft, ...).
    const QString& fabricant() const {
        return m_fabricant;
    }

    void setFabricant(const QString& f) {
        m_fabricant = f;
    }

    // Games attached to this platform.
    const QList<Game*>& jeux() const {
        return m_jeux;
    }

    /**
     * @brief Serialise the platform and its games to JSON.
     */
    QJsonObject toJson() const override;


public slots:
    // Append a Game and take ownership of it (no-op if nullptr).
    void ajouterJeu(Game* jeu);

    // Remove and delete a Game owned by this platform.
    bool retirerJeu(Game* jeu);

private:
    QString m_fabricant;
    QList<Game*> m_jeux;
};

#endif

