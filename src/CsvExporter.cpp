#include "../headers/CsvExporter.h"
#include "../headers/Library.h"
#include "../headers/Platform.h"
#include "../headers/Game.h"

#include <QFile>
#include <QTextStream>
#include <QTextCodec>

bool CsvExporter::save(const Library* lib, const QString& chemin)
{
    QFile f(chemin);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&f);
    out.setCodec("UTF-8");

    // header row - kept close to what a spreadsheet user would expect
    out << "Platform;Game;Year;Publisher;Note;Played;Tags\n";

    for (auto* g : lib->tousLesJeux()) {
        const QString plat = qobject_cast<Platform*>(g->parent())
                            ? qobject_cast<Platform*>(g->parent())->titre()
                            : QString();
        
        out << plat << ';'
            << g->titre() << ';'
            << g->annee()  << ';'
            << g->editeur()  << ';'
            << g->note()  << ';'
            << (g->estJoue() ? "yes" : "no") << ';'
            << g->tags().join('|') << '\n';
    }
    return true;
}

