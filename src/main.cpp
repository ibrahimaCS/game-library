#include "../headers/mainwindow.h"

#include <QApplication>
#include <QIcon>
#include <QFile>
#include <QLocale>
#include <QDebug>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Metadonnees de l'application
    a.setApplicationName("GameLibrary");
    a.setWindowIcon(QIcon(":/icons/app.png"));

    // Traducteur (fichier fr_FR embarque via CONFIG += embed_translations dans le .pro)
    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "game-library_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }

    // Fenetre principale
    MainWindow w;
    w.show();

    // Priorite au fichier passe en argument de ligne de commande.
    // Sinon, QSettings a deja restaure le dernier fichier ouvert.
    // En dernier recours, on tente le fichier d'exemple s'il existe.
    if (argc > 1) {
        const QString argFichier = QString::fromLocal8Bit(argv[1]);
        if (QFile::exists(argFichier)) {
            w.chargerFichier(argFichier);
        } else {
            qWarning() << "Fichier introuvable :" << argFichier;
        }
    } else {
        const QString fichier = "bibliotheque-exemple.json";
        if (QFile::exists(fichier)) {
            w.chargerFichier(fichier);
        }
    }
    
    return a.exec();
}
