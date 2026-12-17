#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QModelIndex>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class Library;
class JsonIO;
class CsvExporter;
class GameFilterProxy;
class MediaItem;
class Game;
class Platform;
class DLC;
class ModGraphique;
class ModGameplay;
class QLabel;

/**
 * @file mainwindow.h
 * @brief Main window wiring the Library model, filter proxy and GUI together.
 * @author Jean Francois Ngor SAGNE
 * @author Ibrahima DIABY
 */

/**
 * @class MainWindow
 * @brief Top-level window of the application.
 * Owns the Library and the JSON / CSV I/O backends, routes user actions
 * from the menus and toolbar, and drives the QStackedWidget to show the
 * right details page depending on the item selected in the tree view.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Build the main window, instantiate the model layer and wire the UI.
     * @param parent Qt parent for ownership.
     */
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    /**
     * @brief Load a JSON library file and populate the tree.
     * @param chemin Absolute or relative path to the .json file.
     *
     * Shows a warning dialog if the file cannot be read or parsed.
     */
    void chargerFichier(const QString& chemin);

private slots:
    // Called when the user clicks another item in the tree view.
    void onItemSelectionne(const QModelIndex& current, const QModelIndex& previous);

    // File menu actions.
    void onOuvrir();
    void onEnregistrer();
    void onEnregistrerSous();
    void onExporterCSV();

    // Edit menu action.
    void onSupprimer();

    // Updates proxy flags from the three checkboxes (Titre/Genre/Tags).
    void onCriteresChanged();

    // Updates the sort mode of the proxy from the combo box.
    void onTriChanged(int index);

    // Opens a file dialog to pick a new cover art for the current Game.
    void onParcourirJaquette();

    // Saves edits made in the right-hand details panel back into the current item.
    void onDetailModifie();

    // Refreshes the three status bar labels (jeux, joues, fichier).
    void rafraichirStatusBar();

private:
    /**
     * @brief Fill the "Jeu" page with the selected Game's attributes.
     * @param jeu Game currently selected; also stored as m_jeuCourant.
     */
    void afficherJeu(Game* jeu);

    /**
     * @brief Fill the "Platform" page with the selected Platform's attributes.
     * @param plat Platform currently selected.
     */
    void afficherPlatform(Platform* plat);

    /**
     * @brief Fill the "DLC" page with the selected DLC's attributes.
     * @param dlc DLC currently selected.
     */
    void afficherDLC(DLC* dlc);

    /**
     * @brief Fill the "ModGraphique" page with the selected mod's attributes.
     * @param mg ModGraphique currently selected.
     */
    void afficherModGraphique(ModGraphique* mg);

    /**
     * @brief Fill the "ModGameplay" page with the selected mod's attributes.
     * @param mgp ModGameplay currently selected.
     */
    void afficherModGameplay(ModGameplay* mgp);

    Ui::MainWindow *ui;

    Library* m_library;
    JsonIO* m_jsonIO;
    CsvExporter* m_csvExporter;
    GameFilterProxy* m_proxy;

    MediaItem* m_itemCourant;
    Game* m_jeuCourant;
    QModelIndex m_indexCourant;
    bool m_chargementEnCours;
    QString m_cheminFichier;

    QLabel* m_statNbJeux;
    QLabel* m_statNbJoues;
    QLabel* m_statFichier;
};

#endif // MAINWINDOW_H
