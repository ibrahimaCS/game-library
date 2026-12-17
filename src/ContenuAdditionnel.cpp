#include "../headers/ContenuAdditionnel.h"
#include "../headers/DLC.h"
#include "../headers/ModGameplay.h"
#include "../headers/ModGraphique.h"

ContenuAdditionnel::ContenuAdditionnel(const QString& titre,
                                       const QString& nom ,
                                       const QDate& dateSortie ,
                                       QObject* parent) :
    MediaItem(titre,parent),
    m_nom(nom),
    m_dateSortie(dateSortie)

{

}


/// getters
QString ContenuAdditionnel::nom() const {
    return m_nom;
}

QDate ContenuAdditionnel::dateSortie() const{
    return m_dateSortie;
}


 /// Factory dispatching on obj["type"] -> DLC, ModGraphique or ModGameplay.
ContenuAdditionnel* ContenuAdditionnel::fromJson(const QJsonObject& obj) {

    const QString type = obj.value("type").toString();
    const QString titre = obj.value("titre").toString();
    const QString nom = obj.value("nom").toString();
    const QDate dateSortie = QDate::fromString(obj.value("dateSortie").toString(), Qt::ISODate);

    if (type == "DLC") {

        return new DLC(titre ,
                       nom,
                       dateSortie,
                       obj.value("taille").toVariant().toLongLong(),
                       obj.value("prix").toDouble());
    }

    if (type=="ModGraphique"){
        return new ModGraphique(titre,
                                nom,
                                dateSortie,
                                obj.value("auteur").toString(),
                                obj.value("source").toString(),
                                obj.value("version").toString(),
                                obj.value("resolution").toString(),
                                obj.value("pack").toString()) ;
    }
    if (type=="ModGameplay") {
        return new ModGameplay(titre ,
                               nom,
                               dateSortie,
                               obj.value("auteur").toString(),
                               obj.value("source").toString(),
                               obj.value("version").toString(),
                               obj.value("categorie").toString()) ;
    }
    return nullptr ;

}
/// slots
void ContenuAdditionnel::setNom(const QString& nom){
    if (m_nom != nom ){
        m_nom=nom;
        emit contenuModifie();
    }

}

void ContenuAdditionnel::setDateSortie(const QDate& d){
    if (m_dateSortie != d ){
        m_dateSortie=d;
        emit contenuModifie();
    }

}


