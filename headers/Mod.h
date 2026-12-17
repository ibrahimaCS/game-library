// headers/Mod.h
#ifndef MOD_H
#define MOD_H

#include "ContenuAdditionnel.h"
#include <QDate>
#include <QString>

/**
 * @file Mod.h
 * @brief Declaration of the abstract Mod base class.
 * @author Jean Francois Ngor Sagne
 */

/**
 * @class Mod
 * @brief Abstract intermediate class grouping metadata shared by all community mods.
 *
 * Remains abstract: `toJson()` is left pure virtual and implemented by
 * concrete subclasses (`ModGraphique` and `ModGameplay`).
 */
class Mod : public ContenuAdditionnel {
    Q_OBJECT

protected:
    QString m_auteur;  ///< Name or handle of the mod author.
    QString m_source;  ///< Download platform or URL (e.g. NexusMods, Steam Workshop).
    QString m_version; ///< Mod version string (e.g. "1.4.2").

public:
    /**
     * @brief Constructs a community mod.
     * @param titre Full display title in the library.
     * @param nom Specific name of the mod.
     * @param dateSortie Publication date of the mod.
     * @param auteur Author of the mod.
     * @param source Download source.
     * @param version Current version string.
     * @param parent Optional Qt parent object.
     */
    explicit Mod(const QString& titre,
                 const QString& nom = "",
                 const QDate& dateSortie = QDate(),
                 const QString& auteur = "",
                 const QString& source = "",
                 const QString& version = "",
                 QObject* parent = nullptr);

    /**
     * @brief Default virtual destructor.
     */
    ~Mod() override = default;

    /**
     * @brief Returns the author of the mod.
     * @return Author as a QString.
     */
    QString auteur() const;

    /**
     * @brief Returns the download source of the mod.
     * @return Source as a QString.
     */
    QString source() const;

    /**
     * @brief Returns the version of the mod.
     * @return Version as a QString.
     */
    QString version() const;

public slots:
    /**
     * @brief Sets the mod author and emits contenuModifie().
     * @param a New author.
     */
    void setAuteur(const QString& a);

    /**
     * @brief Sets the download source and emits contenuModifie().
     * @param s New source.
     */
    void setSource(const QString& s);

    /**
     * @brief Sets the mod version and emits contenuModifie().
     * @param v New version.
     */
    void setVersion(const QString& v);
};

#endif // MOD_H
