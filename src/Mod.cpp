// src/Mod.cpp
#include "../headers/Mod.h"

Mod::Mod(const QString& titre,
         const QString& nom,
         const QDate& dateSortie,
         const QString& auteur,
         const QString& source,
         const QString& version,
         QObject* parent)
    : ContenuAdditionnel(titre, nom, dateSortie, parent),
    m_auteur(auteur),
    m_source(source),
    m_version(version)
{
}

/// Getters
QString Mod::auteur() const
{
    return m_auteur;
}

QString Mod::source() const
{
    return m_source;
}

QString Mod::version() const
{
    return m_version;
}

/// Slots
void Mod::setAuteur(const QString& a)
{
    if (m_auteur != a) {
        m_auteur = a;
        emit contenuModifie();
    }
}

void Mod::setSource(const QString& s)
{
    if (m_source != s) {
        m_source = s;
        emit contenuModifie();
    }
}

void Mod::setVersion(const QString& v)
{
    if (m_version != v) {
        m_version = v;
        emit contenuModifie();
    }
}


