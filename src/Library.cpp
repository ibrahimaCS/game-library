#include "../headers/Library.h"
#include "../headers/MediaItem.h"
#include "../headers/Platform.h"
#include "../headers/Game.h"
#include "../headers/ContenuAdditionnel.h"
#include "../headers/DLC.h"
#include "../headers/Mod.h"
#include <QIcon>

Library::Library(QObject* parent)
    : QAbstractItemModel(parent)
{
}

Library::~Library()
{
    qDeleteAll(m_items);
}

QModelIndex Library::index(int row, int col, const QModelIndex& parent) const
{
    if (!hasIndex(row, col, parent))
        return QModelIndex();

    if (!parent.isValid()) {
        if (row < m_items.size())
            return createIndex(row, col, m_items.at(row));
        return QModelIndex();
    }

    auto* parentItem = static_cast<MediaItem*>(parent.internalPointer());

    if (auto* plat = qobject_cast<Platform*>(parentItem)) {
        if (row < plat->jeux().size())
            return createIndex(row, col, plat->jeux().at(row));
        return QModelIndex();
    }

    if (auto* jeu = qobject_cast<Game*>(parentItem)) {
        if (row < jeu->contenus().size())
            return createIndex(row, col, jeu->contenus().at(row));
    }

    return QModelIndex();
}

QModelIndex Library::parent(const QModelIndex& child) const
{
    if (!child.isValid())
        return QModelIndex();

    auto* item = static_cast<MediaItem*>(child.internalPointer());
    if (item == nullptr)
        return QModelIndex();

    QObject* parentObj = item->parent();
    if (parentObj == nullptr || parentObj == this)
        return QModelIndex();

    // Parent = Platform -> ligne dans m_items
    if (auto* plat = qobject_cast<Platform*>(parentObj)) {
        const int row = m_items.indexOf(plat);
        return row >= 0 ? createIndex(row, 0, plat) : QModelIndex();
    }

    // Parent = Game -> ligne dans sa Platform parente
    if (auto* jeu = qobject_cast<Game*>(parentObj)) {
        auto* grandParent = qobject_cast<Platform*>(jeu->parent());
        if (!grandParent) return QModelIndex();
        const int row = grandParent->jeux().indexOf(jeu);
        return row >= 0 ? createIndex(row, 0, jeu) : QModelIndex();
    }

    return QModelIndex();
}

int Library::rowCount(const QModelIndex& parent) const
{
    if (!parent.isValid())
        return m_items.size();

    auto* item = static_cast<MediaItem*>(parent.internalPointer());

    if (auto* plat = qobject_cast<Platform*>(item))
        return plat->jeux().size();

    if (auto* jeu = qobject_cast<Game*>(item))
        return jeu->contenus().size();

    return 0;
}

int Library::columnCount(const QModelIndex&) const
{
    return 1;
}

QVariant Library::data(const QModelIndex& index, int role) const
{
    if (!index.isValid())
        return QVariant();

    auto* item = static_cast<MediaItem*>(index.internalPointer());
    if (item == nullptr)
        return QVariant();

    if (role == Qt::DisplayRole || role == Qt::EditRole)
        return item->titre();

    if (role == Qt::DecorationRole) {
        if (qobject_cast<Platform*>(item) != nullptr)
            return QIcon(":/icons/platform.svg");
        if (qobject_cast<Game*>(item) != nullptr)
            return QIcon(":/icons/game.svg");
        if (qobject_cast<DLC*>(item) != nullptr)
            return QIcon(":/icons/dlc.svg");
        if (qobject_cast<Mod*>(item) != nullptr)
            return QIcon(":/icons/mod.svg");
    }

    return QVariant();
}

bool Library::setData(const QModelIndex& index, const QVariant& value, int role)
{
    if (!index.isValid() || role != Qt::EditRole)
        return false;

    auto* item = static_cast<MediaItem*>(index.internalPointer());
    if (item == nullptr)
        return false;

    item->setTitre(value.toString());

    const QVector<int> roles = {Qt::DisplayRole, Qt::EditRole};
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

    const int row = m_items.size();
    beginInsertRows(QModelIndex(), row, row);
    p->setParent(this);
    m_items.append(p);
    endInsertRows();
    emit libraryModified();
}

void Library::ajouterJeu(Platform* plat, Game* jeu)
{
    if (!plat || !jeu)
        return;

    const int platRow = m_items.indexOf(plat);
    if (platRow < 0)
        return;

    const QModelIndex parentIdx = createIndex(platRow, 0, plat);
    const int row = plat->jeux().size();
    beginInsertRows(parentIdx, row, row);
    plat->ajouterJeu(jeu);
    endInsertRows();
    emit libraryModified();
}

void Library::ajouterContenu(Game* jeu, ContenuAdditionnel* contenu)
{
    if (!jeu || !contenu)
        return;

    auto* plat = qobject_cast<Platform*>(jeu->parent());
    if (!plat)
        return;

    const int jeuRow = plat->jeux().indexOf(jeu);
    if (jeuRow < 0)
        return;

    const QModelIndex parentIdx = createIndex(jeuRow, 0, jeu);
    const int row = jeu->contenus().size();
    beginInsertRows(parentIdx, row, row);
    jeu->ajouterContenu(contenu);
    endInsertRows();
    emit libraryModified();
}

bool Library::supprimerElement(const QModelIndex& index)
{
    if (!index.isValid())
        return false;

    auto* item = static_cast<MediaItem*>(index.internalPointer());
    if (item == nullptr)
        return false;

    // 1. Plateforme racine
    if (auto* plat = qobject_cast<Platform*>(item)) {
        const int row = m_items.indexOf(plat);
        if (row < 0) return false;

        const QList<Game*> jeuxSupprimes = plat->jeux();
        for (Game* autre : tousLesJeux()) {
            if (jeuxSupprimes.contains(autre->predecesseur()))
                autre->setPredecesseur(nullptr);
            if (jeuxSupprimes.contains(autre->successeur()))
                autre->setSuccesseur(nullptr);
        }

        beginRemoveRows(QModelIndex(), row, row);
        delete m_items.takeAt(row);
        endRemoveRows();
        emit libraryModified();
        return true;
    }

    // 2. Jeu
    if (auto* jeu = qobject_cast<Game*>(item)) {
        auto* plat = qobject_cast<Platform*>(jeu->parent());
        if (!plat) return false;
        const int platRow = m_items.indexOf(plat);
        const int row = plat->jeux().indexOf(jeu);
        if (platRow < 0 || row < 0) return false;

        for (Game* autre : tousLesJeux()) {
            if (autre->predecesseur() == jeu) autre->setPredecesseur(nullptr);
            if (autre->successeur() == jeu)   autre->setSuccesseur(nullptr);
        }

        const QModelIndex parentIdx = createIndex(platRow, 0, plat);
        beginRemoveRows(parentIdx, row, row);
        plat->retirerJeu(jeu);
        endRemoveRows();
        emit libraryModified();
        return true;
    }

    // 3. Contenu additionnel (DLC / Mod)
    if (auto* contenu = qobject_cast<ContenuAdditionnel*>(item)) {
        auto* jeu = qobject_cast<Game*>(contenu->parent());
        if (!jeu) return false;
        auto* plat = qobject_cast<Platform*>(jeu->parent());
        if (!plat) return false;
        const int jeuRow = plat->jeux().indexOf(jeu);
        const int row = jeu->contenus().indexOf(contenu);
        if (jeuRow < 0 || row < 0) return false;

        const QModelIndex parentIdx = createIndex(jeuRow, 0, jeu);
        beginRemoveRows(parentIdx, row, row);
        jeu->retirerContenu(contenu);
        endRemoveRows();
        emit libraryModified();
        return true;
    }

    return false;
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
        if (auto* plat = qobject_cast<Platform*>(m_items.at(i)))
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
    const QList<Game*> jeux = tousLesJeux();
    for (int i = 0; i < jeux.size(); ++i) {
        if (jeux.at(i)->estJoue())
            ++n;
    }
    return n;
}
