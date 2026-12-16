// headers/Mod.h
#ifndef MOD_H
#define MOD_H

#include "ContenuAdditionnel.h"
#include <QDate>
#include <QString>

/**
 * @file  Mod.h
 * @brief Abstract base class for community mods.
 * @author Jean Francois Ngor Sagne
 */

class Mod : public ContenuAdditionnel {
    Q_OBJECT

protected:
    QString m_auteur;
    QString m_source;
    QString m_version;

public:
    explicit Mod(const QString& titre,
                 const QString& nom = "",
                 const QDate& dateSortie = QDate(),
                 const QString& auteur = "",
                 const QString& source = "",
                 const QString& version = "",
                 QObject* parent = nullptr);

    ~Mod() override = default;

    /// Getters
    QString auteur() const;
    QString source() const;
    QString version() const;

    // Classe abstraite : toJson() reste virtuelle pure et est déléguée aux classes filles.

public slots:
    void setAuteur(const QString& a);
    void setSource(const QString& s);
    void setVersion(const QString& v);
};

#endif // MOD_H
