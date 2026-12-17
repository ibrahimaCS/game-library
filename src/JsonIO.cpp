#include "../headers/JsonIO.h"
#include "../headers/Library.h"
#include "../headers/Platform.h"
#include "../headers/Game.h"
#include "../headers/MediaItem.h"
#include "../headers/ContenuAdditionnel.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>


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
        // MediaItem::fromJson handles Platform or Game.
        // ContenuAdditionnel::fromJson is called
        // inside Game's own deserialisation step.
        if (auto* item = MediaItem::fromJson(v.toObject())) {
            if (auto* p = qobject_cast<Platform*>(item))
                lib->ajouterPlateforme(p);
            // (a Game at root level would be a format error)
        }
    }
    return true;
}
