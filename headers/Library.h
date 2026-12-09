// headers/Library.h
#ifndef LIBRARY_H
#define LIBRARY_H

#include <QAbstractItemModel>
#include <QList>

class MediaItem;
class Platform;
class Game;

/**
 * @file Library.h
 * @brief Qt tree model holding the user's video game collection.
 * @author Ibrahima DIABY
 */
class Library : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit Library(QObject* parent = nullptr);
    ~Library() override;

    // QAbstractItemModel overrides
    QModelIndex index(int row, int col, const QModelIndex& parent = {}) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& index, const QVariant& value,
                 int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    const QList<MediaItem*>& items() const {
        return m_items;
    }
    void ajouterPlateforme(Platform* p);
    void vider();

    QList<Game*> tousLesJeux() const;
    int nombreDeJeux() const;
    int nombreDeJeuxJoues() const;

signals:
    void libraryModified();

private:
    QList<MediaItem*> m_items;   // roots (Platforms)
};

#endif

