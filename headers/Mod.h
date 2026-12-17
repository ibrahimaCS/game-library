// headers/Mod.h
#ifndef MOD_H
#define MOD_H

#include "ContenuAdditionnel.h"
#include <QDate>
#include <QString>

/**
 * @file Mod.h
 * @brief Intermediate abstract base class for community mods.
 * @author Jean Francois Ngor Sagne
 */

/**
 * @class Mod
 * @brief Holds metadata shared by all mods (author, source, version).
 *
 * Remains abstract: `toJson()` is delegated to concrete subclasses
 * (`ModGraphique` and `ModGameplay`).
 */
class Mod : public ContenuAdditionnel {
    Q_OBJECT

protected:
    QString m_auteur;  ///< Name or handle of the mod author.
    QString m_source;  ///< Hosting platform or URL (e.g. NexusMods, Steam Workshop).
    QString m_version; ///< Current mod version string (e.g. "1.4.2").

public:
    /**
     * @brief Constructs a community mod.
     * @param titre Full display title in the library.
     * @param nom Specific name of the mod.
     * @param dateSortie Publication date of the mod.
     * @param auteur Author of the mod.
     * @param source Download source or platform.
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
     * @brief Returns the mod author.
     * @return Author name as a QString.
     */
    QString auteur() const;

    /**
     * @brief Returns the mod download source.
     * @return Source as a QString.
     */
    QString source() const;

    /**
     * @brief Returns the mod version.
     * @return Version string as a QString.
     */
    QString version() const;

public slots:
    /**
     * @brief Sets the mod author and emits contenuModifie().
     * @param a New author name.
     */
    void setAuteur(const QString& a);

    /**
     * @brief Sets the mod source and emits contenuModifie().
     * @param s New source.
     */
    void setSource(const QString& s);

    /**
     * @brief Sets the mod version and emits contenuModifie().
     * @param v New version string.
     */
    void setVersion(const QString& v);
};

#endif // MOD_H
