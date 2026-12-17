// src/ModGameplay.cpp
#include "../headers/ModGameplay.h"
#include <QJsonObject>

ModGameplay::ModGameplay(const QString& titre,
                         const QString& nom,
                         const QDate& dateSortie,
                         const QString& auteur,
                         const QString& source,
                         const QString& version,
                         const QString& categorie,
                         QObject* parent)
    : Mod(titre, nom, dateSortie, auteur, source, version, parent),
    m_categorie(categorie)
{
}

/// Getter
QString ModGameplay::categorie() const
{
    return m_categorie;
}

/// Polymorphic serialisation
QJsonObject ModGameplay::toJson() const
{
    QJsonObject obj {
        { "type", "ModGameplay" },
        { "titre", m_titre },
        { "nom", m_nom },
        { "dateSortie", m_dateSortie.toString(Qt::ISODate) },
        { "auteur", m_auteur },
        { "source", m_source },
        { "version", m_version },
        { "categorie", m_categorie }
    };

    return obj;
}

/// Slot
void ModGameplay::setCategorie(const QString& c)
{
    if (m_categorie != c) {
        m_categorie = c;
        emit contenuModifie();
    }
}
