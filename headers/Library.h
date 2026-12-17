#ifndef LIBRARY_H
#define LIBRARY_H

#include <QAbstractItemModel>
#include <QList>
#include <QString>

class MediaItem;
class Platform;
class Game;
class ContenuAdditionnel;

/**
 * @file Library.h
 * @brief Qt tree model holding the user's video game collection.
 * @author Ibrahima DIABY
 */

/**
 * @class Library
 * @brief QAbstractItemModel exposing Platforms, their Games and their contents.
 * Owns the Platforms (which own their Games, which own their contents).
 * Emits libraryModified() on every mutation.
 */
class Library : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit Library(QObject* parent = nullptr);
    ~Library() override;

    // Qt model overrides - see Qt docs for the exact contracts.
    QModelIndex index(int row, int col, const QModelIndex& parent = {}) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& index, const QVariant& value,
                int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    // Root items (the Platforms).
    const QList<MediaItem*>& items() const {
        return m_items;
    }

    // Wipe every root item and reset the model. Used by JsonIO::load().
    void vider();

    // Flatten every Game across every Platform.
    QList<Game*> tousLesJeux() const;

    int nombreDeJeux() const;
    int nombreDeJeuxJoues() const;


public slots:
    // Append a Platform at the root level and take ownership (no-op if nullptr).
    void ajouterPlateforme(Platform* p);

    // Remove a top-level Platform. Returns false on invalid index or non-root.
    bool supprimerElement(const QModelIndex& index);

    // Append a Game to a Platform and notify views.
    void ajouterJeu(Platform* plat, Game* jeu);

    // Append an additional content to a Game and notify views.
    void ajouterContenu(Game* jeu, ContenuAdditionnel* contenu);



signals:
    // Emitted on every mutation (add, remove, in-place edit).
    void libraryModified();

private:
    QList<MediaItem*> m_items;   // roots (Platforms)
    QString m_cheminFichier;
};

#endif
