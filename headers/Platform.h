// headers/Platform.h
#ifndef PLATFORM_H
#define PLATFORM_H

#include "MediaItem.h"
#include <QList>

class Game;

/**
 * @file Platform.h
 * @brief A gaming platform (PC, PS5, Switch...) that owns a list of Games.
 * @author Ibrahima DIABY
 */
class Platform : public MediaItem
{
    Q_OBJECT
public:
    explicit Platform(const QString& nom, QObject* parent = nullptr);
    ~Platform() override;

    const QString& fabricant() const {
        return m_fabricant;
    }
    void setFabricant(const QString& f) {
        m_fabricant = f;
    }

    const QList<Game*>& jeux() const {
        return m_jeux;
    }
    void ajouterJeu(Game* jeu);

    QJsonObject toJson() const override;

private:
    QString m_fabricant;
    QList<Game*> m_jeux;
};

#endif

