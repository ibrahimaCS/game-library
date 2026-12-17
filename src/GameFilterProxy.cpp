#include "../headers/GameFilterProxy.h"
#include "../headers/MediaItem.h"
#include "../headers/Platform.h"
#include "../headers/Game.h"

#include <QRegularExpression>

GameFilterProxy::GameFilterProxy(QObject* parent)
    : QSortFilterProxyModel(parent),
        m_criteres(Titre),  // par défaut : filtre sur le titre
        m_filtreJoue(false),
        m_modeTri(ParTitre)
{
    // Filtrage récursif : si un Game match, sa Platform parente reste visible.
    setRecursiveFilteringEnabled(true);
    setFilterCaseSensitivity(Qt::CaseInsensitive);
    setSortCaseSensitivity(Qt::CaseInsensitive);
}


GameFilterProxy::Criteres GameFilterProxy::criteres() const
{
    return m_criteres;
}

bool GameFilterProxy::filtreJoue() const
{
    return m_filtreJoue;
}


void GameFilterProxy::setCriteres(Criteres criteres)
{
    if (m_criteres == criteres) return;
    m_criteres = criteres;
    invalidateFilter();   // force la vue à réappliquer filterAcceptsRow() partout
}

void GameFilterProxy::setFiltreJoue(bool joueUniquement)
{
    if (m_filtreJoue == joueUniquement) return;
    m_filtreJoue = joueUniquement;
    invalidateFilter();
}

GameFilterProxy::ModeTri GameFilterProxy::modeTri() const
{
    return m_modeTri;
}

void GameFilterProxy::setModeTri(ModeTri m)
{
    if (m_modeTri == m) return;
    m_modeTri = m;
    invalidate();
}

bool GameFilterProxy::filterAcceptsRow(int sourceRow,
        const QModelIndex& sourceParent) const{
    // Récupérer l'item correspondant à la ligne source
    const QModelIndex idx = sourceModel()->index(sourceRow, 0, sourceParent);
    if (!idx.isValid()) return false;

    MediaItem* item = static_cast<MediaItem*>(idx.internalPointer());
    if (item == nullptr) return true;

    // Filtre "Déjà joués uniquement"
    // Ne s'applique qu'aux Games ; les Platforms et contenus passent.
    if (m_filtreJoue) {
        Game* jeu = qobject_cast<Game*>(item);
        if (jeu != nullptr && !jeu->estJoue())
            return false;
    }

    // Filtre texte (barre de recherche)
    QRegularExpression re = filterRegularExpression();
    re.setPatternOptions(re.patternOptions()
                        | QRegularExpression::CaseInsensitiveOption);

    // Pas de recherche active → tout passe
    if (re.pattern().isEmpty())
        return true;

    // Aucun critère coché → pas de filtre texte
    if (m_criteres == Aucun)
        return true;

    // Combinaison OR entre les critères activés :
    // l'item passe si AU MOINS UN critère coché match le texte
    if (m_criteres.testFlag(Titre)) {
        if (re.match(item->titre()).hasMatch())
            return true;
    }

    if (m_criteres.testFlag(Tags)) {
        for (int i = 0; i < item->tags().size(); ++i) {
            if (re.match(item->tags().at(i)).hasMatch())
                return true;
        }
    }

    if (m_criteres.testFlag(Genre)) {
        // "Genre" → éditeur pour les Games, fabricant pour les Platforms
        Game* jeu = qobject_cast<Game*>(item);
        if (jeu != nullptr && re.match(jeu->editeur()).hasMatch())
            return true;

        Platform* plat = qobject_cast<Platform*>(item);
        if (plat != nullptr && re.match(plat->fabricant()).hasMatch())
            return true;
    }

    // Aucun critère n'a matché → on cache la ligne
    return false;
}


bool GameFilterProxy::lessThan(const QModelIndex& sourceLeft,
        const QModelIndex& sourceRight) const {
    MediaItem* itemLeft  = static_cast<MediaItem*>(sourceLeft.internalPointer());
    MediaItem* itemRight = static_cast<MediaItem*>(sourceRight.internalPointer());

    if (itemLeft == nullptr || itemRight == nullptr)
        return QSortFilterProxyModel::lessThan(sourceLeft, sourceRight);

    // Tris "année" et "note" n'ont de sens que pour des Games.
    // Pour tout le reste (Platforms, contenus), on retombe sur un tri par titre.
    Game* jeuLeft  = qobject_cast<Game*>(itemLeft);
    Game* jeuRight = qobject_cast<Game*>(itemRight);

    if (jeuLeft != nullptr && jeuRight != nullptr) {
        switch (m_modeTri) {
        case ParAnnee:
            if (jeuLeft->annee() != jeuRight->annee())
                return jeuLeft->annee() < jeuRight->annee();
            break;   // égalité -> fallback sur titre
        case ParNote:
            if (jeuLeft->note() != jeuRight->note())
                return jeuLeft->note() < jeuRight->note();  // note décroissante
            break;
        case ParTitre:
        default:
            break;   // on tombe sur le tri par titre ci-dessous
        }
    }

    // Fallback (ParTitre, ou égalité sur année/note, ou items non-Game)
    return itemLeft->titre().compare(itemRight->titre(),
                                    Qt::CaseInsensitive) < 0;
}

