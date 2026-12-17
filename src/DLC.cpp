// src/DLC.cpp
#include "../headers/DLC.h"
#include <QJsonArray>
#include <QJsonObject>

DLC::DLC(const QString& titre,
         const QString& nom,
         const QDate& dateSortie,
         qint64 taille,
         double prix,
         QObject* parent)
    : ContenuAdditionnel(titre, nom, dateSortie, parent),
    m_taille(taille),
    m_prix(prix)
{
}

/// Getters
qint64 DLC::taille() const
{
    return m_taille;
}

double DLC::prix() const
{
    return m_prix;
}

QList<ContenuAdditionnel*> DLC::prerequis() const
{
    return m_prerequis;
}

/// toJson and fromJson
QJsonObject DLC::toJson() const
{
    QJsonArray prerequisArray;
    for (const ContenuAdditionnel* c : m_prerequis) {
        if (c) {
            prerequisArray.append(c->nom());
        }
    }

    QJsonObject obj {
        { "type", "DLC" },
        { "titre", m_titre },
        { "nom", m_nom },
        { "dateSortie", m_dateSortie.toString(Qt::ISODate) },
        { "taille", m_taille },
        { "prix", m_prix },
        { "prerequis", prerequisArray }
    };

    return obj;
}

DLC* DLC::fromJson(const QJsonObject& obj)
{
    const QString titre = obj.value("titre").toString();
    const QString nom = obj.value("nom").toString();
    const QDate dateSortie = QDate::fromString(obj.value("dateSortie").toString(), Qt::ISODate);
    const qint64 taille = obj.value("taille").toVariant().toLongLong();
    const double prix = obj.value("prix").toDouble();

    return new DLC(titre, nom, dateSortie, taille, prix);
}

/// Slots
void DLC::setTaille(qint64 t)
{
    if (m_taille != t) {
        m_taille = t;
        emit contenuModifie();
    }
}

void DLC::setPrix(double p)
{
    if (m_prix != p) {
        m_prix = p;
        emit contenuModifie();
    }
}

void DLC::ajouterPrerequis(ContenuAdditionnel* c)
{
    if (c && !m_prerequis.contains(c)) {
        m_prerequis.append(c);
        emit contenuModifie();
    }
}
