// headers/GameFilterProxy.h
#ifndef GAMEFILTERPROXY_H
#define GAMEFILTERPROXY_H

#include <QFlags>
#include <QSortFilterProxyModel>

/**
 * @file GameFilterProxy.h
 * @brief Proxy model providing multi-criteria filtering and sorting over Library.
 * @author Jean Francois Ngor Sagne
 */

/**
 * @class GameFilterProxy
 * @brief Wraps the Library model to filter items by combined criteria and sort columns.
 */
class GameFilterProxy : public QSortFilterProxyModel {
    Q_OBJECT

public:
    /**
     * @enum Critere
     * @brief Bit flags specifying which fields are matched during text search.
     */
    enum Critere {
        Aucun = 0x0, ///< No text filter criterion active.
        Titre = 0x1, ///< Filter on item title.
        Genre = 0x2, ///< Filter on genre / publisher.
        Tags  = 0x4  ///< Filter on associated tags.
    };
    /**
     * @enum ModeTri
     * @brief Critère sur lequel le tri est effectué.
     */
    enum ModeTri {
        ParTitre,  ///< Tri alphabétique sur le titre.
        ParAnnee,  ///< Tri numérique sur l'année (Game uniquement).
        ParNote    ///< Tri numérique sur la note (Game uniquement).
    };
    Q_DECLARE_FLAGS(Criteres, Critere)

    /**
     * @brief Constructs the proxy model with recursive filtering enabled.
     * @param parent Optional Qt parent object.
     */
    explicit GameFilterProxy(QObject* parent = nullptr);

    /**
     * @brief Default destructor.
     */
    ~GameFilterProxy() override = default;

    /**
     * @brief Returns the currently active filter criteria.
     * @return Combination of Critere flags.
     */
    Criteres criteres() const;

    /**
     * @brief Indicates whether the "Played only" filter is enabled.
     * @return `true` if only played games are shown.
     */
    bool filtreJoue() const;

    ModeTri modeTri() const;

public slots:
    /**
     * @brief Updates the active filter criteria and invalidates the filter.
     * @param criteres New combination of Critere flags.
     */
    void setCriteres(Criteres criteres);

    void setModeTri(ModeTri m);

    /**
     * @brief Enables or disables the "Played only" filter.
     * @param joueUniquement `true` to display only played games.
     */
    void setFiltreJoue(bool joueUniquement);

protected:
    /**
     * @brief Determines whether a source model row matches all active filters (logical AND).
     * @param sourceRow Row index in the source model.
     * @param sourceParent Parent index in the source model.
     * @return `true` if the row should be displayed.
     */
    bool filterAcceptsRow(int sourceRow, const QModelIndex& sourceParent) const override;

    /**
     * @brief Compares two source model items for column sorting.
     * @param sourceLeft Index of the first item.
     * @param sourceRight Index of the second item.
     * @return `true` if sourceLeft should appear before sourceRight.
     */
    bool lessThan(const QModelIndex& sourceLeft, const QModelIndex& sourceRight) const override;

private:
    Criteres m_criteres; ///< Active text search criteria flags.
    bool m_filtreJoue;   ///< State of the "Played only" filter.
    ModeTri m_modeTri;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(GameFilterProxy::Criteres)

#endif // GAMEFILTERPROXY_H
