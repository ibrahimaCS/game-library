#include "../headers/JsonIO.h"
#include "../headers/Library.h"
#include "../headers/Platform.h"
#include "../headers/Game.h"
#include "../headers/MediaItem.h"
#include "../headers/ContenuAdditionnel.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QHash>


bool JsonIO::save(const Library* lib, const QString& chemin)
{
    QFile f(chemin);
    if (!f.open(QIODevice::WriteOnly)) return false;

    QJsonArray racines;
    for (auto* item : lib->items())
        racines.append(item->toJson());   // polymorphic

    QJsonObject root;
    root["version"] = 1;
    root["items"]   = racines;

    f.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    return true;
}


bool JsonIO::load(Library* lib, const QString& chemin)
{
    QFile f(chemin);
    if (!f.open(QIODevice::ReadOnly)) return false;

    const auto doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject()) return false;

    lib->vider();

    const QJsonArray racines = doc.object().value("items").toArray();
    for (const auto& v : racines) {
        if (auto* item = MediaItem::fromJson(v.toObject())) {
            if (auto* p = qobject_cast<Platform*>(item))
                lib->ajouterPlateforme(p);
        }
    }

    // 2e passe : reconnecter les pointeurs faibles predecesseur / successeur par titre
    QHash<QString, Game*> parTitre;
    for (Game* g : lib->tousLesJeux()) {
        if (g) parTitre.insert(g->titre(), g);
    }

    for (const auto& v : racines) {
        const QJsonArray jeuxArr = v.toObject().value("jeux").toArray();
        for (const auto& jv : jeuxArr) {
            const QJsonObject jObj = jv.toObject();
            Game* g = parTitre.value(jObj.value("titre").toString(), nullptr);
            if (!g) continue;

            const QString pred = jObj.value("predecesseur").toString();
            const QString succ = jObj.value("successeur").toString();
            if (!pred.isEmpty()) g->setPredecesseur(parTitre.value(pred, nullptr));
            if (!succ.isEmpty()) g->setSuccesseur(parTitre.value(succ, nullptr));
        }
    }

    return true;
}
