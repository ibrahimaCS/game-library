// headers/DLC.h
#ifndef DLC_H
#define DLC_H

#include "ContenuAdditionnel.h"
#include <QDate>
#include <QJsonObject>
#include <QList>
#include <QString>

/**
 * @file DLC.h
 * @brief Declaration of the concrete DLC class.
 * @author Jean Francois Ngor Sagne
 */

/**
 * @class DLC
 * @brief Represents official downloadable content (paid or free) attached to a game.
 *
 * Adds disk size, price, and a list of prerequisites referencing other
 * ContenuAdditionnel instances without taking ownership.
 */
class DLC : public ContenuAdditionnel {
    Q_OBJECT

private:
    qint64 m_taille;                        ///< Disk size of the DLC (in bytes).
    double m_prix;                          ///< Price of the DLC (in euros).
    QList<ContenuAdditionnel*> m_prerequis; ///< Required content items (non-owning references).

public:
    /**
     * @brief Constructs a new DLC.
     * @param titre Full display title in the library.
     * @param nom Specific name of the DLC.
     * @param dateSortie Official release date.
     * @param taille Disk size in bytes.
     * @param prix Price in euros.
     * @param parent Optional Qt parent object.
     */
    explicit DLC(const QString& titre,
                 const QString& nom = "",
                 const QDate& dateSortie = QDate(),
                 qint64 taille = 0,
                 double prix = 0.0,
                 QObject* parent = nullptr);

    /**
     * @brief Default destructor (does not delete non-owning prerequisites).
     */
    ~DLC() override = default;

    /**
     * @brief Returns the disk size of the DLC in bytes.
     * @return Size as a 64-bit integer (`qint64`).
     */
    qint64 taille() const;

    /**
     * @brief Returns the price of the DLC.
     * @return Price in euros.
     */
    double prix() const;

    /**
     * @brief Returns the list of prerequisite additional contents.
     * @return List of non-owning pointers to prerequisite items.
     */
    QList<ContenuAdditionnel*> prerequis() const;

    /**
     * @brief Serialises the DLC and its prerequisite names to JSON.
     * @return JSON object containing `"type": "DLC"` and all attributes.
     */
    QJsonObject toJson() const override;

    /**
     * @brief Instantiates a DLC from a JSON object.
     * @param obj Source JSON object.
     * @return Pointer to the newly allocated DLC.
     */
    static DLC* fromJson(const QJsonObject& obj);

public slots:
    /**
     * @brief Sets the DLC disk size and emits contenuModifie().
     * @param t New size in bytes.
     */
    void setTaille(qint64 t);

    /**
     * @brief Sets the DLC price and emits contenuModifie().
     * @param p New price in euros.
     */
    void setPrix(double p);

    /**
     * @brief Adds a prerequisite if it is non-null and not already present.
     * @param c Non-owning pointer to the required content.
     */
    void ajouterPrerequis(ContenuAdditionnel* c);
};

#endif // DLC_H
