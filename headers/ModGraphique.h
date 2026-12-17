// headers/ModGraphique.h
#ifndef MODGRAPHIQUE_H
#define MODGRAPHIQUE_H

#include "Mod.h"
#include <QJsonObject>
#include <QString>

/**
 * @file ModGraphique.h
 * @brief Declaration of the concrete ModGraphique class.
 * @author Jean Francois Ngor Sagne
 */

/**
 * @class ModGraphique
 * @brief Represents a mod enhancing a game's visuals (textures, shaders, lighting).
 */
class ModGraphique : public Mod {
    Q_OBJECT

private:
    QString m_resolution; ///< Target texture resolution (e.g. "4K", "2K").
    QString m_pack;       ///< Name of the graphics or texture pack.

public:
    /**
     * @brief Constructs a graphical mod.
     * @param titre Full display title in the library.
     * @param nom Specific name of the mod.
     * @param dateSortie Publication date of the mod.
     * @param auteur Author of the mod.
     * @param source Download source.
     * @param version Current version string.
     * @param resolution Target texture resolution.
     * @param pack Graphics pack name.
     * @param parent Optional Qt parent object.
     */
    explicit ModGraphique(const QString& titre,
                          const QString& nom = "",
                          const QDate& dateSortie = QDate(),
                          const QString& auteur = "",
                          const QString& source = "",
                          const QString& version = "",
                          const QString& resolution = "",
                          const QString& pack = "",
                          QObject* parent = nullptr);

    /**
     * @brief Default destructor.
     */
    ~ModGraphique() override = default;

    /**
     * @brief Returns the target resolution of the graphical mod.
     * @return Resolution string.
     */
    QString resolution() const;

    /**
     * @brief Returns the graphics pack name.
     * @return Pack name as a QString.
     */
    QString pack() const;

    /**
     * @brief Serialises the graphical mod to JSON.
     * @return JSON object containing `"type": "ModGraphique"`, shared fields, and specific fields.
     */
    QJsonObject toJson() const override;

public slots:
    /**
     * @brief Sets the target resolution and emits contenuModifie().
     * @param r New resolution string.
     */
    void setResolution(const QString& r);

    /**
     * @brief Sets the graphics pack name and emits contenuModifie().
     * @param p New pack name.
     */
    void setPack(const QString& p);
};

#endif // MODGRAPHIQUE_H
