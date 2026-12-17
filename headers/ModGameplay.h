// headers/ModGameplay.h
#ifndef MODGAMEPLAY_H
#define MODGAMEPLAY_H

#include "Mod.h"
#include <QJsonObject>
#include <QString>

/**
 * @file ModGameplay.h
 * @brief Declaration of the concrete ModGameplay class.
 * @author Jean Francois Ngor Sagne
 */

/**
 * @class ModGameplay
 * @brief Represents a mod altering game mechanics (combat, balancing, quests, AI).
 */
class ModGameplay : public Mod {
    Q_OBJECT

private:
    QString m_categorie; ///< Gameplay category affected (e.g. "Combat", "Economy", "AI").

public:
    /**
     * @brief Constructs a gameplay mod.
     * @param titre Full display title in the library.
     * @param nom Specific name of the mod.
     * @param dateSortie Publication date of the mod.
     * @param auteur Author of the mod.
     * @param source Download source.
     * @param version Current version string.
     * @param categorie Gameplay category.
     * @param parent Optional Qt parent object.
     */
    explicit ModGameplay(const QString& titre,
                         const QString& nom = "",
                         const QDate& dateSortie = QDate(),
                         const QString& auteur = "",
                         const QString& source = "",
                         const QString& version = "",
                         const QString& categorie = "",
                         QObject* parent = nullptr);

    /**
     * @brief Default destructor.
     */
    ~ModGameplay() override = default;

    /**
     * @brief Returns the gameplay category of the mod.
     * @return Category as a QString.
     */
    QString categorie() const;

    /**
     * @brief Serialises the gameplay mod to JSON.
     * @return JSON object containing `"type": "ModGameplay"`, shared fields, and category.
     */
    QJsonObject toJson() const override;

public slots:
    /**
     * @brief Sets the gameplay category and emits contenuModifie().
     * @param c New category.
     */
    void setCategorie(const QString& c);
};

#endif // MODGAMEPLAY_H
