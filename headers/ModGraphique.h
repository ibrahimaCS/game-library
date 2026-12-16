// headers/ModGraphique.h
#ifndef MODGRAPHIQUE_H
#define MODGRAPHIQUE_H

#include "Mod.h"
#include <QJsonObject>
#include <QString>

/**
 * @file  ModGraphique.h
 * @brief Concrete class representing a graphical mod.
 * @author Jean Francois Ngor Sagne
 */

class ModGraphique : public Mod {
    Q_OBJECT

private:
    QString m_resolution;
    QString m_pack;

public:
    explicit ModGraphique(const QString& titre,
                          const QString& nom = "",
                          const QDate& dateSortie = QDate(),
                          const QString& auteur = "",
                          const QString& source = "",
                          const QString& version = "",
                          const QString& resolution = "",
                          const QString& pack = "",
                          QObject* parent = nullptr);

    ~ModGraphique() override = default;

    /// Getters
    QString resolution() const;
    QString pack() const;

    /// Polymorphic serialisation
    QJsonObject toJson() const override;

public slots:
    void setResolution(const QString& r);
    void setPack(const QString& p);
};

#endif // MODGRAPHIQUE_H
