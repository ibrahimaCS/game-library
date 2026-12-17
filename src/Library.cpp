#include "../headers/Library.h"
#include "../headers/MediaItem.h"
#include "../headers/Platform.h"
#include "../headers/Game.h"
#include "../headers/ContenuAdditionnel.h"
#include <QIcon>

Library::Library(QObject* parent)
    : QAbstractItemModel(parent)
{
}

Library::~Library()
{
    // cascade delete: platforms -> games -> additional contents
    qDeleteAll(m_items);
}

// We stuff the MediaItem* right into QModelIndex::internalPointer(),
// which saves us from tracking parents separately.
QModelIndex Library::index(int row, int col, const QModelIndex& parent) const
{
    if (!hasIndex(row, col, parent))
        return QModelIndex();

    if (!parent.isValid()) {
        if (row < m_items.size())
            return createIndex(row, col, m_items.at(row));
        return QModelIndex();
    }

    MediaItem* parentItem = static_cast<MediaItem*>(parent.internalPointer());

    Platform* plat = qobject_cast<Platform*>(parentItem);
    if (plat != nullptr) {
        if (row < plat->jeux().size())
            return createIndex(row, col, plat->jeux().at(row));
        return QModelIndex();
    }

    Game* jeu = qobject_cast<Game*>(parentItem);
    if (jeu != nullptr) {
        if (row < jeu->contenus().size())
            return createIndex(row, col, jeu->contenus().at(row));
    }

    return QModelIndex();
}


QModelIndex Library::parent(const QModelIndex& child) const
{
    if (!child.isValid())
        return QModelIndex();

    QObject* item = static_cast<QObject*>(child.internalPointer());
    if (item == nullptr)
        return QModelIndex();

    QObject* parentObj = item->parent();
    if (parentObj == nullptr || parentObj == this)
        return QModelIndex();

    // find the row of parentObj inside its own parent
    QObject* grandParent = parentObj->parent();
    if (grandParent == nullptr)
        return QModelIndex();

    QObjectList siblings = grandParent->children();
    int row = siblings.indexOf(parentObj);
    if (row < 0)
        return QModelIndex();

    return createIndex(row, 0, parentObj);
}


int Library::rowCount(const QModelIndex& parent) const
{
    if (!parent.isValid())
        return m_items.size();

    MediaItem* item = static_cast<MediaItem*>(parent.internalPointer());

    Platform* plat = qobject_cast<Platform*>(item);
    if (plat != nullptr)
        return plat->jeux().size();

    Game* jeu = qobject_cast<Game*>(item);
    if (jeu != nullptr)
        return jeu->contenus().size();

    return 0;
}


// single-column tree view: only the title is shown
int Library::columnCount(const QModelIndex&) const
{
    return 1;
}


QVariant Library::data(const QModelIndex& index, int role) const
{
    if (!index.isValid())
        return QVariant();

    MediaItem* item = static_cast<MediaItem*>(index.internalPointer());
    if (item == nullptr)
        return QVariant();

    if (role == Qt::DisplayRole || role == Qt::EditRole)
        return item->titre();

    if (role == Qt::DecorationRole) {
        if (qobject_cast<Platform*>(item) != nullptr)
            return QIcon(":/icons/platform.svg");
        if (qobject_cast<Game*>(item) != nullptr)
            return QIcon(":/icons/game.svg");
    }

    return QVariant();
}


bool Library::setData(const QModelIndex& index, const QVariant& value, int role)
{
    if (!index.isValid() || role != Qt::EditRole)
        return false;

    MediaItem* item = static_cast<MediaItem*>(index.internalPointer());
    if (item == nullptr)
        return false;

    item->setTitre(value.toString());

    QVector<int> roles;
    roles << Qt::DisplayRole << Qt::EditRole;
    emit dataChanged(index, index, roles);
    emit libraryModified();
    return true;
}


Qt::ItemFlags Library::flags(const QModelIndex& index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
}

void Library::ajouterPlateforme(Platform* p)
{
    if (p == nullptr)
        return;

    int row = m_items.size();
    beginInsertRows(QModelIndex(), row, row);
    p->setParent(this);
    m_items.append(p);
    endInsertRows();
    emit libraryModified();
}


bool Library::supprimerElement(const QModelIndex& index)
{
    if (!index.isValid())
        return false;

    MediaItem* item = static_cast<MediaItem*>(index.internalPointer());
    if (item == nullptr)
        return false;

    // only top-level removal is handled here (platforms).
    // removing a Game or a content is done through its parent's own API.
    int row = m_items.indexOf(item);
    if (row < 0)
        return false;

    beginRemoveRows(QModelIndex(), row, row);
    delete m_items.takeAt(row);
    endRemoveRows();
    emit libraryModified();
    return true;
}

void Library::vider()
{
    beginResetModel();
    qDeleteAll(m_items);
    m_items.clear();
    endResetModel();
    emit libraryModified();
}


QList<Game*> Library::tousLesJeux() const
{
    QList<Game*> resultat;
    for (int i = 0; i < m_items.size(); ++i) {
        Platform* plat = qobject_cast<Platform*>(m_items.at(i));
        if (plat != nullptr)
            resultat.append(plat->jeux());
    }
    return resultat;
}

int Library::nombreDeJeux() const
{
    return tousLesJeux().size();
}

int Library::nombreDeJeuxJoues() const
{
    int n = 0;
    QList<Game*> jeux = tousLesJeux();
    for (int i = 0; i < jeux.size(); ++i) {
        if (jeux.at(i)->estJoue())
            ++n;
    }
    return n;
}

