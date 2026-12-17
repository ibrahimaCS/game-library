// src/ModGraphique.cpp
#include "../headers/ModGraphique.h"
#include <QJsonObject>

ModGraphique::ModGraphique(const QString& titre,
                           const QString& nom,
                           const QDate& dateSortie,
                           const QString& auteur,
                           const QString& source,
                           const QString& version,
                           const QString& resolution,
                           const QString& pack,
                           QObject* parent)
    : Mod(titre, nom, dateSortie, auteur, source, version, parent),
    m_resolution(resolution),
    m_pack(pack)
{
}

/// Getters
QString ModGraphique::resolution() const
{
    return m_resolution;
}

QString ModGraphique::pack() const
{
    return m_pack;
}

/// Polymorphic serialisation
QJsonObject ModGraphique::toJson() const
{
    QJsonObject obj {
        { "type", "ModGraphique" },
        { "titre", m_titre },
        { "nom", m_nom },
        { "dateSortie", m_dateSortie.toString(Qt::ISODate) },
        { "auteur", m_auteur },
        { "source", m_source },
        { "version", m_version },
        { "resolution", m_resolution },
        { "pack", m_pack }
    };

    return obj;
}

/// Slots
void ModGraphique::setResolution(const QString& r)
{
    if (m_resolution != r) {
        m_resolution = r;
        emit contenuModifie();
    }
}

void ModGraphique::setPack(const QString& p)
{
    if (m_pack != p) {
        m_pack = p;
        emit contenuModifie();
    }
}
