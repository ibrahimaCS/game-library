// headers/ModGameplay.h
#ifndef MODGAMEPLAY_H
#define MODGAMEPLAY_H

#include "Mod.h"
#include <QJsonObject>
#include <QString>

/**
 * @file  ModGameplay.h
 * @brief Concrete class representing a gameplay mod.
 * @author Jean Francois Ngor Sagne
 */

class ModGameplay : public Mod {
    Q_OBJECT

private:
    QString m_categorie;

public:
    explicit ModGameplay(const QString& titre,
                         const QString& nom = "",
                         const QDate& dateSortie = QDate(),
                         const QString& auteur = "",
                         const QString& source = "",
                         const QString& version = "",
                         const QString& categorie = "",
                         QObject* parent = nullptr);

    ~ModGameplay() override = default;

    /// Getter
    QString categorie() const;

    /// Polymorphic serialisation
    QJsonObject toJson() const override;

public slots:
    void setCategorie(const QString& c);
};

#endif // MODGAMEPLAY_H
