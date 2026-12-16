// headers/DLC.h
#ifndef DLC_H
#define DLC_H

#include "ContenuAdditionnel.h"
#include <QDate>
#include <QJsonObject>
#include <QList>
#include <QString>

/**
 * @file  DLC.h
 * @brief Concrete class representing a downloadable content (DLC).
 * @author Jean Francois Ngor Sagne
 */

class DLC : public ContenuAdditionnel {
    Q_OBJECT

private:
    qint64 m_taille;
    double m_prix;
    QList<ContenuAdditionnel*> m_prerequis; // références non-propriétaires

public:
    /// Constructor
    explicit DLC(const QString& titre,
                 const QString& nom = "",
                 const QDate& dateSortie = QDate(),
                 qint64 taille = 0,
                 double prix = 0.0,
                 QObject* parent = nullptr);

    /// Destructor
    ~DLC() override = default;

    /// Getters
    qint64 taille() const;
    double prix() const;
    QList<ContenuAdditionnel*> prerequis() const;

    /// Polymorphic serialisation
    QJsonObject toJson() const override;

    /// Optional helper to build a DLC from JSON
    static DLC* fromJson(const QJsonObject& obj);

public slots:
    void setTaille(qint64 t);
    void setPrix(double p);
    void ajouterPrerequis(ContenuAdditionnel* c);
};

#endif // DLC_H
