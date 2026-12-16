// headers/GameFilterProxy.h
#ifndef GAMEFILTERPROXY_H
#define GAMEFILTERPROXY_H

#include <QFlags>
#include <QSortFilterProxyModel>

/**
 * @file  GameFilterProxy.h
 * @brief Proxy model handling multi-criteria filtering and sorting on Library.
 * @author Jean Francois Ngor Sagne
 */

class GameFilterProxy : public QSortFilterProxyModel {
    Q_OBJECT

public:
    enum Critere {
        Aucun = 0x0,
        Titre = 0x1,
        Genre = 0x2,
        Tags  = 0x4
    };
    Q_DECLARE_FLAGS(Criteres, Critere)

    explicit GameFilterProxy(QObject* parent = nullptr);
    ~GameFilterProxy() override = default;

    Criteres criteres() const;
    bool filtreJoue() const;

public slots:
    void setCriteres(Criteres criteres);
    void setFiltreJoue(bool joueUniquement);

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex& sourceParent) const override;
    bool lessThan(const QModelIndex& sourceLeft, const QModelIndex& sourceRight) const override;

private:
    Criteres m_criteres;
    bool m_filtreJoue;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(GameFilterProxy::Criteres)

#endif // GAMEFILTERPROXY_H
