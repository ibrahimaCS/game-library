// headers/ContenuAdditionnel.h
#ifndef CONTENUADDITIONNEL_H
#define CONTENUADDITIONNEL_H

#include "MediaItem.h"
#include <QDate>
#include <QJsonObject>
#include <QString>

/**
 * @file  ContenuAdditionnel.h
 * @brief Abstract base for additional content (DLC and Mods).
 * @author Jean Francois Ngor Sagne
 */

/**
 * @class ContenuAdditionnel
 * @brief Common interface for DLC and Mod.
 *
 * Carries shared attributes (nom, dateSortie) and the virtual
 * contract every child must honour: toJson() for persistence and a
 * static factory fromJson() for polymorphic loading.
 */
class ContenuAdditionnel : public MediaItem {
    Q_OBJECT

protected:
    QString m_nom;
    QDate m_dateSortie;

public:
    /// Constructor
    explicit ContenuAdditionnel(const QString& titre,
                                const QString& nom = "",
                                const QDate& dateSortie = QDate(),
                                QObject* parent = nullptr);

    /// Destructor
    ~ContenuAdditionnel() override = default;

    /// Getters
    QString nom() const;
    QDate dateSortie() const;

    /// Polymorphic serialisation. Each subclass writes its own shape.
    QJsonObject toJson() const override = 0;

    /// Factory dispatching on obj["type"] -> DLC, ModGraphique or ModGameplay.
    static ContenuAdditionnel* fromJson(const QJsonObject& obj);

public slots:
    void setNom(const QString& nom);
    void setDateSortie(const QDate& d);

signals:
    void contenuModifie();
};

#endif // CONTENUADDITIONNEL_H
