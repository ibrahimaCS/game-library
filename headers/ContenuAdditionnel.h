// headers/ContenuAdditionnel.h
#ifndef CONTENUADDITIONNEL_H
#define CONTENUADDITIONNEL_H

#include "MediaItem.h"
#include <QDate>
#include <QJsonObject>
#include <QString>

/**
 * @file ContenuAdditionnel.h
 * @brief Abstract base class for additional content (DLC and Mods).
 * @author Jean Francois Ngor Sagne
 */

/**
 * @class ContenuAdditionnel
 * @brief Common interface for all additional content attached to a Game.
 *
 * Carries shared attributes (name and release date), the modification
 * signal, and the polymorphic serialisation/deserialisation contract
 * (`toJson()` and the static factory `fromJson()`).
 */
class ContenuAdditionnel : public MediaItem {
    Q_OBJECT

protected:
    QString m_nom;      ///< Specific name of the additional content.
    QDate m_dateSortie; ///< Official release date of the content.

public:
    /**
     * @brief Constructs an additional content item.
     * @param titre Full display title in the library (inherited from MediaItem).
     * @param nom Specific name of the additional content.
     * @param dateSortie Official release date.
     * @param parent Qt parent object (typically the owning Game).
     */
    explicit ContenuAdditionnel(const QString& titre,
                                const QString& nom = "",
                                const QDate& dateSortie = QDate(),
                                QObject* parent = nullptr);

    /**
     * @brief Default virtual destructor.
     */
    ~ContenuAdditionnel() override = default;

    /**
     * @brief Returns the name of the additional content.
     * @return The content name as a QString.
     */
    QString nom() const;

    /**
     * @brief Returns the release date of the additional content.
     * @return The release date as a QDate.
     */
    QDate dateSortie() const;

    /**
     * @brief Polymorphic JSON serialisation (pure virtual).
     * @return JSON object representing the concrete subclass state.
     */
    QJsonObject toJson() const override = 0;

    /**
     * @brief Polymorphic factory instantiating a DLC, ModGraphique, or ModGameplay.
     * @param obj JSON object containing at least the `"type"` field.
     * @return Newly allocated ContenuAdditionnel pointer, or `nullptr` if the type is unknown.
     */
    static ContenuAdditionnel* fromJson(const QJsonObject& obj);

public slots:
    /**
     * @brief Sets the content name and emits contenuModifie() if changed.
     * @param nom New name to assign.
     */
    void setNom(const QString& nom);

    /**
     * @brief Sets the release date and emits contenuModifie() if changed.
     * @param d New release date.
     */
    void setDateSortie(const QDate& d);

signals:
    /**
     * @brief Emitted whenever any attribute of the content is modified.
     */
    void contenuModifie();
};

#endif // CONTENUADDITIONNEL_H
