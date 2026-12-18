#include "../headers/mainwindow.h"

#include <QApplication>
#include <QIcon>
#include <QFile>
#include <QDebug>
#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Metadonnees de l'application
    a.setApplicationName("GameLibrary");

    QIcon appIcon(":/icons/app.png");
    appIcon.addFile(":/icons/app.png", QSize(64, 64));
    appIcon.addFile(":/icons/app.png", QSize(128, 128));
    a.setWindowIcon(appIcon);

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


    // Priorite : argument en ligne de commande, puis dernier fichier ouvert (QSettings),
    // puis fichier d'exemple s'il existe a cote de l'executable
    if (argc > 1) {
        const QString argFichier = QString::fromLocal8Bit(argv[1]);
        if (QFile::exists(argFichier)) {
            w.chargerFichier(argFichier);
        } else {
            qWarning() << "Fichier introuvable :" << argFichier;
        }
    }
    // Sinon, QSettings a deja restaure le dernier fichier dans MainWindow
    // Sinon, on tente le fichier d'exemple
    else {
        const QString fichier = "bibliotheque-exemple.json";
        if (QFile::exists(fichier)) {
            w.chargerFichier(fichier);
        }
    }
    
    return a.exec();
}

