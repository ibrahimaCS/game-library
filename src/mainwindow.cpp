#include "../headers/mainwindow.h"
#include "ui_mainwindow.h"

#include "../headers/Library.h"
#include "../headers/JsonIO.h"
#include "../headers/CsvExporter.h"
#include "../headers/GameFilterProxy.h"
#include "../headers/MediaItem.h"
#include "../headers/Platform.h"
#include "../headers/Game.h"
#include "../headers/ContenuAdditionnel.h"
#include "../headers/DLC.h"
#include "../headers/ModGraphique.h"
#include "../headers/ModGameplay.h"

#include <QSettings>
#include <QSet>
#include <QCloseEvent>
#include <QApplication>
#include <QStyle>
#include <QComboBox>
#include <QDate>
#include <QDateTime>
#include <QFileDialog>
#include <QFileInfo>
#include <QIcon>
#include <QInputDialog>
#include <QItemSelectionModel>
#include <QLabel>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QTime>

namespace {

void appliquerTags(MediaItem* item, const QString& texteTags)
{
    if (!item) return;

    const QStringList anciens = item->tags();
    QStringList nouveaux;
    for (const QString& brut : texteTags.split(',', Qt::SkipEmptyParts)) {
        const QString t = brut.trimmed();
        if (!t.isEmpty() && !nouveaux.contains(t)) {
            nouveaux << t;
        }
    }

    for (const QString& t : anciens) {
        if (!nouveaux.contains(t)) {
            item->retirerTag(t);
        }
    }
    for (const QString& t : nouveaux) {
        if (!anciens.contains(t)) {
            item->ajouterTag(t);
        }
    }
}

void afficherJaquette(QPushButton* btn, const QString& chemin)
{
    QPixmap pix(chemin);
    if (!chemin.isEmpty() && !pix.isNull()) {
        btn->setText(QString());
        btn->setIcon(QIcon(pix));
        btn->setIconSize(btn->size() - QSize(8, 8));
        btn->setProperty("empty", false);
    } else {
        btn->setIcon(QIcon());
        btn->setText(QObject::tr("+ Ajouter\nune jaquette"));
        btn->setProperty("empty", true);
    }
    btn->style()->unpolish(btn);
    btn->style()->polish(btn);
}

// "Aucun" en haut, puis la chaine des predecesseurs (immediat -> plus anciens),
// puis tous les autres jeux de la meme plateforme non dans la chaine.
void remplirComboPredecesseur(QComboBox* combo, Game* jeuCourant)
{
    combo->clear();
    combo->addItem(QObject::tr("Aucun"), QVariant::fromValue<void*>(nullptr));

    if (!jeuCourant) {
        combo->setCurrentIndex(0);
        return;
    }

    int indexSelection = 0;   // "Aucun" par defaut si pas de chaine
    QSet<Game*> dejaAjoutes;

    // 1. Chaine des predecesseurs : immediat en haut, puis antecedents
    QSet<Game*> dejaVus;
    bool premier = true;
    Game* courant = jeuCourant->predecesseur();
    while (courant && !dejaVus.contains(courant)) {
        dejaVus.insert(courant);
        combo->addItem(courant->titre(), QVariant::fromValue<void*>(courant));
        dejaAjoutes.insert(courant);
        if (premier) {
            indexSelection = combo->count() - 1;   // pre-selectionne l'immediat
            premier = false;
        }
        courant = courant->predecesseur();
    }

    // 2. Autres jeux de la meme plateforme, non dans la chaine
    auto* plat = qobject_cast<Platform*>(jeuCourant->parent());
    if (plat) {
        for (Game* g : plat->jeux()) {
            if (!g || g == jeuCourant) continue;
            if (g == jeuCourant->successeur()) continue;   // pas d'auto-contradiction
            if (dejaAjoutes.contains(g)) continue;
            combo->addItem(g->titre(), QVariant::fromValue<void*>(g));
            dejaAjoutes.insert(g);
        }
    }

    combo->setCurrentIndex(indexSelection);
}

void remplirComboSuccesseur(QComboBox* combo, Game* jeuCourant)
{
    combo->clear();
    combo->addItem(QObject::tr("Aucun"), QVariant::fromValue<void*>(nullptr));

    if (!jeuCourant) {
        combo->setCurrentIndex(0);
        return;
    }

    int indexSelection = 0;
    QSet<Game*> dejaAjoutes;

    // 1. Chaine des successeurs : immediat en haut, puis plus recents
    QSet<Game*> dejaVus;
    bool premier = true;
    Game* courant = jeuCourant->successeur();
    while (courant && !dejaVus.contains(courant)) {
        dejaVus.insert(courant);
        combo->addItem(courant->titre(), QVariant::fromValue<void*>(courant));
        dejaAjoutes.insert(courant);
        if (premier) {
            indexSelection = combo->count() - 1;
            premier = false;
        }
        courant = courant->successeur();
    }

    // 2. Autres jeux de la meme plateforme, non dans la chaine
    auto* plat = qobject_cast<Platform*>(jeuCourant->parent());
    if (plat) {
        for (Game* g : plat->jeux()) {
            if (!g || g == jeuCourant) continue;
            if (g == jeuCourant->predecesseur()) continue;   // pas d'auto-contradiction
            if (dejaAjoutes.contains(g)) continue;
            combo->addItem(g->titre(), QVariant::fromValue<void*>(g));
            dejaAjoutes.insert(g);
        }
    }

    combo->setCurrentIndex(indexSelection);
}

QString formaterTaille(qint64 octets)
{
    if (octets >= 1024LL * 1024LL * 1024LL) {
        const double go = static_cast<double>(octets) / (1024.0 * 1024.0 * 1024.0);
        return QObject::tr("≈ %1 Go").arg(go, 0, 'f', 1);
    }
    const double mo = static_cast<double>(octets) / (1024.0 * 1024.0);
    return QObject::tr("≈ %1 Mo").arg(mo, 0, 'f', 1);
}

} // namespace

// -----------------------------------------------------------------------------
// Construction / Destruction
// -----------------------------------------------------------------------------

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_library(new Library(this))
    , m_jsonIO(new JsonIO())
    , m_csvExporter(new CsvExporter())
    , m_proxy(new GameFilterProxy(this))
    , m_itemCourant(nullptr)
    , m_jeuCourant(nullptr)
    , m_indexCourant()
    , m_chargementEnCours(false)
    , m_cheminFichier()
    , m_statNbJeux(new QLabel(this))
    , m_statNbJoues(new QLabel(this))
    , m_statFichier(new QLabel(this))
{
    ui->setupUi(this);

    // 1. Modèle -> Proxy -> TreeView
    m_proxy->setSourceModel(m_library);
    ui->treeView->setModel(m_proxy);
    ui->treeView->setIconSize(QSize(28, 28));
    ui->treeView->setHeaderHidden(true);
    ui->treeView->setSortingEnabled(true);
    ui->splitter->setSizes({350, 750});

    // 2. Réglages initiaux des widgets et contrôle de saisie (QValidator)
    ui->checkTitre->setChecked(true);
    ui->spinBox->setRange(1970, 2100);
    ui->spinNote->setRange(0.0, 10.0);

    auto* versionValidator = new QRegularExpressionValidator(
        QRegularExpression("^[vV]?[0-9]+(\\.[0-9]+)*(-[A-Za-z0-9]+)?$"), this);
    ui->editModGVersion->setValidator(versionValidator);
    ui->editModGpVersion->setValidator(versionValidator);

    ui->labelTypeSelectionne->setText(tr("AUCUN ÉLÉMENT SÉLECTIONNÉ"));
    ui->labelTitreHeader->clear();
    ui->detailBox->setEnabled(false);

    // 3. Barre d'état (3 labels)
    statusBar()->addWidget(m_statNbJeux);
    statusBar()->addWidget(m_statNbJoues);
    statusBar()->addPermanentWidget(m_statFichier);

    // 4. Connexions manuelles (les QAction sont déjà auto-connectées par setupUi)
    connect(ui->treeView->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &MainWindow::onItemSelectionne);

    connect(ui->lineEdit, &QLineEdit::textChanged, this, &MainWindow::onCriteresChanged);
    connect(ui->checkTitre, &QCheckBox::toggled, this, &MainWindow::onCriteresChanged);
    connect(ui->checkGenre, &QCheckBox::toggled, this, &MainWindow::onCriteresChanged);
    connect(ui->checkTags, &QCheckBox::toggled, this, &MainWindow::onCriteresChanged);
    connect(ui->checkJoue, &QCheckBox::toggled, this, &MainWindow::onCriteresChanged);

    connect(ui->comboBox, &QComboBox::currentIndexChanged,
            this, &MainWindow::onTriChanged);

    connect(m_library, &Library::libraryModified,
            this, &MainWindow::rafraichirStatusBar);

    // Édition en direct - Page 0 : Plateforme
    connect(ui->editNomPlat, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->editFabricant, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->editDateSortiePlat, &QDateEdit::dateChanged, this, &MainWindow::onDetailModifie);
    connect(ui->lineEdit_2, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);

    // Édition en direct - Page 1 : Jeu
    connect(ui->btnJaquette, &QPushButton::clicked, this, &MainWindow::onParcourirJaquette);
    connect(ui->editEditeur, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie); // Ligne Titre
    connect(ui->spinBox, &QSpinBox::valueChanged, this, &MainWindow::onDetailModifie);     // Ligne Année
    connect(ui->editTitre, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);   // Ligne Éditeur
    connect(ui->spinNote, &QDoubleSpinBox::valueChanged, this, &MainWindow::onDetailModifie);
    connect(ui->comboSuccesseur, &QComboBox::currentIndexChanged, this, &MainWindow::onDetailModifie);
    // Navigation vers pred/succ quand on clique dans le combo (activated != currentIndexChanged)
    connect(ui->comboPredecesseur, &QComboBox::activated, this, &MainWindow::onNavigerVersPredecesseur);
    connect(ui->comboSuccesseur, &QComboBox::activated, this, &MainWindow::onNavigerVersSuccesseur);
    connect(ui->btnDejaJoue, &QCheckBox::toggled, this, &MainWindow::onDetailModifie);
    connect(ui->editTags, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);

    // Édition en direct - Page 2 : DLC
    connect(ui->editNomDLC, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->dateSortieDLC, &QDateEdit::dateChanged, this, &MainWindow::onDetailModifie);
    connect(ui->spinDLCTaille, &QDoubleSpinBox::valueChanged, this, &MainWindow::onDetailModifie);
    connect(ui->doubleSpinBox, &QDoubleSpinBox::valueChanged, this, &MainWindow::onDetailModifie); // Prix

    // Édition en direct - Page 3 : ModGraphique
    connect(ui->editModGNom, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->editModGAuteur, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->editModGSource, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->editModGVersion, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->dateModGSortie, &QDateEdit::dateChanged, this, &MainWindow::onDetailModifie);
    connect(ui->editResolution, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->editPack, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);

    // Édition en direct - Page 4 : ModGameplay
    connect(ui->editModGpNom, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->editModGpAuteur, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->editModGpSource, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->editModGpVersion, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);
    connect(ui->dateModGpSortie, &QDateEdit::dateChanged, this, &MainWindow::onDetailModifie);
    connect(ui->editCategorie, &QLineEdit::textEdited, this, &MainWindow::onDetailModifie);

    // Menu Aide ajoute programmatiquement (pas de modif UI)
    auto* menuAide = menuBar()->addMenu(tr("&Aide"));
    auto* actionAPropos = menuAide->addAction(tr("À propos..."));
    connect(actionAPropos, &QAction::triggered, this, &MainWindow::onAPropos);

    onTriChanged(ui->comboBox->currentIndex());
    rafraichirStatusBar();
    // Logo app grande taille dans le coin de la menubar
    auto* logoLabel = new QLabel(this);
    logoLabel->setPixmap(QPixmap(":/icons/app.png")
        .scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    logoLabel->setContentsMargins(8, 2, 8, 2);
    menuBar()->setCornerWidget(logoLabel, Qt::TopLeftCorner);
    appliquerThemeNuit();

    // Restaurer la session precedente
    QSettings settings("ENSIIE", "GameLibrary");
    restoreGeometry(settings.value("geometry").toByteArray());
    const QString dernierFichier = settings.value("dernierFichier").toString();
    if (!dernierFichier.isEmpty() && QFile::exists(dernierFichier)) {
        chargerFichier(dernierFichier);
    }

    setWindowIcon(QIcon());
}

MainWindow::~MainWindow()
{
    delete m_jsonIO;
    delete m_csvExporter;
    delete ui;
}

// -----------------------------------------------------------------------------
// Chargement JSON
// -----------------------------------------------------------------------------

void MainWindow::chargerFichier(const QString& chemin)
{
    m_itemCourant = nullptr;
    m_jeuCourant = nullptr;
    m_indexCourant = QPersistentModelIndex();

    if (!m_jsonIO->load(m_library, chemin)) {
        QMessageBox::warning(this, tr("Erreur de chargement"),
                             tr("Impossible de charger le fichier :\n%1").arg(chemin));
        return;
    }

    m_cheminFichier = chemin;
    ui->labelTypeSelectionne->setText(tr("AUCUN ÉLÉMENT SÉLECTIONNÉ"));
    ui->labelTitreHeader->clear();
    ui->detailBox->setEnabled(false);
    ui->treeView->expandAll();
    rafraichirStatusBar();
}

// -----------------------------------------------------------------------------
// Slots auto-connectés générés par Qt Designer (on_action..._triggered)
// -----------------------------------------------------------------------------

void MainWindow::on_actionNouveau_triggered()
{
    m_itemCourant = nullptr;
    m_jeuCourant = nullptr;
    m_indexCourant = QPersistentModelIndex();
    m_library->vider();
    m_cheminFichier.clear();
    ui->labelTypeSelectionne->setText(tr("AUCUN ÉLÉMENT SÉLECTIONNÉ"));
    ui->labelTitreHeader->clear();
    ui->detailBox->setEnabled(false);
    rafraichirStatusBar();
}

void MainWindow::on_actionOuvrir_triggered()
{
    onOuvrir();
}

void MainWindow::on_actionEnregistre_triggered()
{
    onEnregistrer();
}

void MainWindow::on_actionEnregistrer_sous_triggered()
{
    onEnregistrerSous();
}

void MainWindow::on_actionImporter_triggered()
{
    const QString chemin = QFileDialog::getOpenFileName(
        this, tr("Importer une bibliothèque"), QString(), tr("Fichiers JSON (*.json)"));
    if (chemin.isEmpty()) return;

    Library tempLib;
    if (!m_jsonIO->load(&tempLib, chemin)) {
        QMessageBox::warning(this, tr("Erreur d'importation"),
                             tr("Impossible d'importer le fichier :\n%1").arg(chemin));
        return;
    }

    for (MediaItem* root : tempLib.items()) {
        if (auto* plat = qobject_cast<Platform*>(root)) {
            auto* copie = qobject_cast<Platform*>(MediaItem::fromJson(plat->toJson()));
            if (copie) {
                m_library->ajouterPlateforme(copie);
            }
        }
    }

    ui->treeView->expandAll();
    rafraichirStatusBar();
    statusBar()->showMessage(tr("Importation terminée."), 3000);
}

void MainWindow::on_actionExporter_en_CSV_triggered()
{
    onExporterCSV();
}

void MainWindow::on_actionQuitter_triggered()
{
    close();
}

void MainWindow::on_actionajouter_triggered()
{
    const QModelIndex currentProxy = ui->treeView->currentIndex();
    const QModelIndex currentSource = currentProxy.isValid()
                                          ? m_proxy->mapToSource(currentProxy)
                                          : QModelIndex();
    auto* selectedItem = currentSource.isValid()
                             ? static_cast<MediaItem*>(currentSource.internalPointer())
                             : nullptr;

    // 1. Rien de sélectionné -> ajouter une Plateforme
    if (!selectedItem) {
        bool ok = false;
        const QString nom = QInputDialog::getText(
            this, tr("Nouvelle plateforme"), tr("Nom de la plateforme :"),
            QLineEdit::Normal, QString(), &ok);
        if (ok && !nom.trimmed().isEmpty()) {
            m_library->ajouterPlateforme(new Platform(nom.trimmed()));
            ui->treeView->expandAll();
        }
        return;
    }

    // 2. Plateforme sélectionnée -> ajouter un Jeu ou une nouvelle Plateforme
    if (auto* plat = qobject_cast<Platform*>(selectedItem)) {
        const QStringList choix = {
            tr("Un jeu dans « %1 »").arg(plat->titre()),
            tr("Une nouvelle plateforme")
        };
        bool ok = false;
        const QString selection = QInputDialog::getItem(
            this, tr("Ajouter"), tr("Que souhaitez-vous ajouter ?"), choix, 0, false, &ok);
        if (!ok) return;

        if (selection == choix[1]) {
            const QString nom = QInputDialog::getText(
                this, tr("Nouvelle plateforme"), tr("Nom :"), QLineEdit::Normal, QString(), &ok);
            if (ok && !nom.trimmed().isEmpty()) {
                m_library->ajouterPlateforme(new Platform(nom.trimmed()));
            }
        } else {
            const QString titre = QInputDialog::getText(
                this, tr("Nouveau jeu"), tr("Titre du jeu :"), QLineEdit::Normal, QString(), &ok);
            if (ok && !titre.trimmed().isEmpty()) {
                m_library->ajouterJeu(plat, new Game(titre.trimmed(), QDate::currentDate().year()));
                if (m_itemCourant == plat) {
                    ui->labelNbJeux->setText(tr("%1 jeu(x) dans cette plateforme").arg(plat->jeux().size()));
                }
            }
        }
        ui->treeView->expandAll();
        return;
    }

    // 3. Jeu (ou contenu additionnel) sélectionné -> ajouter un DLC / Mod
    auto* game = qobject_cast<Game*>(selectedItem);
    if (!game && selectedItem->parent()) {
        game = qobject_cast<Game*>(selectedItem->parent());
    }
    if (!game) return;

    const QStringList typesContenu = {tr("DLC"), tr("Mod Graphique"), tr("Mod Gameplay")};
    bool ok = false;
    const QString typeChoisi = QInputDialog::getItem(
        this, tr("Nouveau contenu pour %1").arg(game->titre()),
        tr("Type de contenu :"), typesContenu, 0, false, &ok);
    if (!ok) return;

    const QString nom = QInputDialog::getText(
        this, typeChoisi, tr("Nom du contenu :"), QLineEdit::Normal, QString(), &ok);
    if (!ok || nom.trimmed().isEmpty()) return;

    const QString titreComplet = QString("%1 : %2").arg(game->titre(), nom.trimmed());
    ContenuAdditionnel* contenu = nullptr;
    if (typeChoisi == typesContenu[0]) {
        contenu = new DLC(titreComplet, nom.trimmed(), QDate::currentDate());
    } else if (typeChoisi == typesContenu[1]) {
        contenu = new ModGraphique(titreComplet, nom.trimmed(), QDate::currentDate());
    } else {
        contenu = new ModGameplay(titreComplet, nom.trimmed(), QDate::currentDate());
    }

    m_library->ajouterContenu(game, contenu);
    ui->treeView->expandAll();
}

void MainWindow::on_actionSupprimer_triggered()
{
    onSupprimer();
}

// -----------------------------------------------------------------------------
// Slots Fichier / Édition
// -----------------------------------------------------------------------------

void MainWindow::onOuvrir()
{
    const QString chemin = QFileDialog::getOpenFileName(
        this, tr("Ouvrir une bibliothèque"), QString(), tr("Fichiers JSON (*.json)"));
    if (!chemin.isEmpty()) {
        chargerFichier(chemin);
    }
}

void MainWindow::onEnregistrer()
{
    if (m_cheminFichier.isEmpty()) {
        onEnregistrerSous();
        return;
    }

    if (!m_jsonIO->save(m_library, m_cheminFichier)) {
        QMessageBox::warning(this, tr("Erreur d'enregistrement"),
                             tr("Impossible d'enregistrer dans :\n%1").arg(m_cheminFichier));
        return;
    }
    statusBar()->showMessage(tr("Bibliothèque enregistrée."), 3000);
    rafraichirStatusBar();
}

void MainWindow::onEnregistrerSous()
{
    QString chemin = QFileDialog::getSaveFileName(
        this, tr("Enregistrer sous"), m_cheminFichier, tr("Fichiers JSON (*.json)"));
    if (chemin.isEmpty()) return;

    if (!chemin.endsWith(".json", Qt::CaseInsensitive)) {
        chemin += ".json";
    }
    m_cheminFichier = chemin;
    onEnregistrer();
}

void MainWindow::onExporterCSV()
{
    QString chemin = QFileDialog::getSaveFileName(
        this, tr("Exporter en CSV"), QString(), tr("Fichiers CSV (*.csv)"));
    if (chemin.isEmpty()) return;

    if (!chemin.endsWith(".csv", Qt::CaseInsensitive)) {
        chemin += ".csv";
    }

    if (!m_csvExporter->save(m_library, chemin)) {
        QMessageBox::warning(this, tr("Erreur d'export"),
                             tr("Impossible d'exporter vers :\n%1").arg(chemin));
        return;
    }
    statusBar()->showMessage(tr("Export CSV réussi : %1").arg(chemin), 4000);
}

void MainWindow::onSupprimer()
{
    const QModelIndex currentProxy = ui->treeView->currentIndex();
    if (!currentProxy.isValid()) return;

    const QModelIndex sourceIdx = m_proxy->mapToSource(currentProxy);
    auto* item = static_cast<MediaItem*>(sourceIdx.internalPointer());
    if (!item) return;

    const auto reponse = QMessageBox::question(
        this, tr("Confirmer la suppression"),
        tr("Supprimer « %1 » ?").arg(item->titre()),
        QMessageBox::Yes | QMessageBox::No);
    if (reponse != QMessageBox::Yes) return;

    // On réinitialise avant la suppression pour éviter tout pointeur pendant
    m_itemCourant = nullptr;
    m_jeuCourant = nullptr;
    m_indexCourant = QPersistentModelIndex();

    if (!m_library->supprimerElement(sourceIdx)) {
        QMessageBox::warning(this, tr("Suppression"),
                             tr("Impossible de supprimer cet élément."));
        return;
    }

    if (!ui->treeView->currentIndex().isValid()) {
        ui->labelTypeSelectionne->setText(tr("AUCUN ÉLÉMENT SÉLECTIONNÉ"));
        ui->labelTitreHeader->clear();
        ui->detailBox->setEnabled(false);
    }
}

// -----------------------------------------------------------------------------
// Sélection et affichage des 5 pages de stackedWidget
// -----------------------------------------------------------------------------

void MainWindow::onItemSelectionne(const QModelIndex& current, const QModelIndex& previous)
{
    Q_UNUSED(previous);

    if (!current.isValid()) {
        m_itemCourant = nullptr;
        m_jeuCourant = nullptr;
        m_indexCourant = QPersistentModelIndex();
        ui->labelTypeSelectionne->setText(tr("AUCUN ÉLÉMENT SÉLECTIONNÉ"));
        ui->labelTitreHeader->clear();
        ui->detailBox->setEnabled(false);
        return;
    }

    const QModelIndex sourceIdx = m_proxy->mapToSource(current);
    m_indexCourant = QPersistentModelIndex(sourceIdx);
    m_itemCourant = static_cast<MediaItem*>(sourceIdx.internalPointer());
    m_jeuCourant = nullptr;

    if (!m_itemCourant) {
        ui->detailBox->setEnabled(false);
        return;
    }

    ui->detailBox->setEnabled(true);
    m_chargementEnCours = true;
    ui->labelTitreHeader->setText(m_itemCourant->titre());

    if (auto* plat = qobject_cast<Platform*>(m_itemCourant)) {
        afficherPlatform(plat);
    } else if (auto* game = qobject_cast<Game*>(m_itemCourant)) {
        afficherJeu(game);
    } else if (auto* dlc = qobject_cast<DLC*>(m_itemCourant)) {
        afficherDLC(dlc);
    } else if (auto* mg = qobject_cast<ModGraphique*>(m_itemCourant)) {
        afficherModGraphique(mg);
    } else if (auto* mgp = qobject_cast<ModGameplay*>(m_itemCourant)) {
        afficherModGameplay(mgp);
    }

    m_chargementEnCours = false;
}

void MainWindow::afficherPlatform(Platform* plat)
{
    ui->labelTypeSelectionne->setText(tr("PLATEFORME SÉLECTIONNÉE"));
    ui->stackedWidget->setCurrentIndex(0);
    ui->editNomPlat->setText(plat->titre());
    ui->editFabricant->setText(plat->fabricant());
    ui->editDateSortiePlat->setDate(plat->dateAjout().isValid()
                                        ? plat->dateAjout().date()
                                        : QDate::currentDate());
    ui->labelNbJeux->setText(tr("%1 jeu(x) dans cette plateforme").arg(plat->jeux().size()));
    ui->lineEdit_2->setText(plat->tags().join(", "));
}

void MainWindow::afficherJeu(Game* jeu)
{
    m_jeuCourant = jeu;
    ui->labelTypeSelectionne->setText(tr("JEU SÉLECTIONNÉ"));
    ui->stackedWidget->setCurrentIndex(1);
    ui->editEditeur->setText(jeu->titre());  // Ligne "Titre :" dans mainwindow.ui
    ui->spinBox->setValue(jeu->annee());     // Ligne "Année :"
    ui->editTitre->setText(jeu->editeur());  // Ligne "Editeur :" dans mainwindow.ui
    ui->spinNote->setValue(jeu->note());
    ui->btnDejaJoue->setChecked(jeu->estJoue());
    ui->btnAJouer->setChecked(!jeu->estJoue());
    ui->editTags->setText(jeu->tags().join(", "));
    remplirComboPredecesseur(ui->comboPredecesseur, jeu);
    remplirComboSuccesseur(ui->comboSuccesseur, jeu);
    afficherJaquette(ui->btnJaquette, jeu->jaquette());
}

void MainWindow::afficherDLC(DLC* dlc)
{
    ui->labelTypeSelectionne->setText(tr("DLC SÉLECTIONNÉ"));
    ui->stackedWidget->setCurrentIndex(2);
    ui->editNomDLC->setText(dlc->titre());
    ui->dateSortieDLC->setDate(dlc->dateSortie().isValid()
                                   ? dlc->dateSortie()
                                   : QDate::currentDate());
    ui->spinDLCTaille->setValue(static_cast<double>(dlc->taille()));
    ui->labelTailleFormatee->setText(formaterTaille(dlc->taille()));
    ui->doubleSpinBox->setValue(dlc->prix()); // Champ Prix dans mainwindow.ui

    QStringList nomsPrerequis;
    for (ContenuAdditionnel* req : dlc->prerequis()) {
        if (req) nomsPrerequis << req->nom();
    }
    ui->spinDLCPrix->setText(nomsPrerequis.isEmpty() ? tr("Aucun")
                                                     : nomsPrerequis.join(", "));
}

void MainWindow::afficherModGraphique(ModGraphique* mg)
{
    ui->labelTypeSelectionne->setText(tr("MOD GRAPHIQUE SÉLECTIONNÉ"));
    ui->stackedWidget->setCurrentIndex(3);
    ui->editModGNom->setText(mg->nom().isEmpty() ? mg->titre() : mg->nom());
    ui->editModGAuteur->setText(mg->auteur());
    ui->editModGSource->setText(mg->source());
    ui->editModGVersion->setText(mg->version());
    ui->dateModGSortie->setDate(mg->dateSortie().isValid()
                                    ? mg->dateSortie()
                                    : QDate::currentDate());
    ui->editResolution->setText(mg->resolution());
    ui->editPack->setText(mg->pack());
}

void MainWindow::afficherModGameplay(ModGameplay* mgp)
{
    ui->labelTypeSelectionne->setText(tr("MOD GAMEPLAY SÉLECTIONNÉ"));
    ui->stackedWidget->setCurrentIndex(4);
    ui->editModGpNom->setText(mgp->nom().isEmpty() ? mgp->titre() : mgp->nom());
    ui->editModGpAuteur->setText(mgp->auteur());
    ui->editModGpSource->setText(mgp->source());
    ui->editModGpVersion->setText(mgp->version());
    ui->dateModGpSortie->setDate(mgp->dateSortie().isValid()
                                     ? mgp->dateSortie()
                                     : QDate::currentDate());
    ui->editCategorie->setText(mgp->categorie());
}

// -----------------------------------------------------------------------------
// Édition en direct (sans boîte de dialogue)
// -----------------------------------------------------------------------------

void MainWindow::onDetailModifie()
{
    if (m_chargementEnCours || !m_itemCourant) return;

    if (auto* plat = qobject_cast<Platform*>(m_itemCourant)) {
        const QString nouveauNom = ui->editNomPlat->text().trimmed();
        if (!nouveauNom.isEmpty() && nouveauNom != plat->titre() && m_indexCourant.isValid()) {
            m_library->setData(m_indexCourant, nouveauNom, Qt::EditRole);
            ui->labelTitreHeader->setText(nouveauNom);
        }
        plat->setFabricant(ui->editFabricant->text().trimmed());
        plat->setDateAjout(QDateTime(ui->editDateSortiePlat->date(), QTime(0, 0)));
        appliquerTags(plat, ui->lineEdit_2->text());
    }
    else if (auto* game = qobject_cast<Game*>(m_itemCourant)) {
        const QString nouveauTitre = ui->editEditeur->text().trimmed(); // Ligne Titre
        if (!nouveauTitre.isEmpty() && nouveauTitre != game->titre() && m_indexCourant.isValid()) {
            m_library->setData(m_indexCourant, nouveauTitre, Qt::EditRole);
            ui->labelTitreHeader->setText(nouveauTitre);
        }
        game->setAnnee(ui->spinBox->value());
        game->setEditeur(ui->editTitre->text().trimmed());              // Ligne Éditeur
        game->setNote(ui->spinNote->value());
        game->setJoue(ui->btnDejaJoue->isChecked());
        appliquerTags(game, ui->editTags->text());

        auto* pred = static_cast<Game*>(ui->comboPredecesseur->currentData().value<void*>());
        if (pred != game->predecesseur()) {
            if (game->predecesseur()) game->predecesseur()->setSuccesseur(nullptr);
            if (pred) pred->setSuccesseur(game);
            game->setPredecesseur(pred);
        }

        auto* succ = static_cast<Game*>(ui->comboSuccesseur->currentData().value<void*>());
        if (succ != game->successeur()) {
            if (game->successeur()) game->successeur()->setPredecesseur(nullptr);
            if (succ) succ->setPredecesseur(game);
            game->setSuccesseur(succ);
        }
    }
    else if (auto* dlc = qobject_cast<DLC*>(m_itemCourant)) {
        const QString nouveauTitre = ui->editNomDLC->text().trimmed();
        if (!nouveauTitre.isEmpty() && nouveauTitre != dlc->titre() && m_indexCourant.isValid()) {
            m_library->setData(m_indexCourant, nouveauTitre, Qt::EditRole);
            dlc->setNom(nouveauTitre);
            ui->labelTitreHeader->setText(nouveauTitre);
        }
        dlc->setDateSortie(ui->dateSortieDLC->date());
        const auto tailleOctets = static_cast<qint64>(ui->spinDLCTaille->value());
        dlc->setTaille(tailleOctets);
        ui->labelTailleFormatee->setText(formaterTaille(tailleOctets));
        dlc->setPrix(ui->doubleSpinBox->value());
    }
    else if (auto* mg = qobject_cast<ModGraphique*>(m_itemCourant)) {
        const QString nouveauNom = ui->editModGNom->text().trimmed();
        if (!nouveauNom.isEmpty() && nouveauNom != mg->nom() && m_indexCourant.isValid()) {
            mg->setNom(nouveauNom);
            m_library->setData(m_indexCourant, nouveauNom, Qt::EditRole);
            ui->labelTitreHeader->setText(nouveauNom);
        }
        mg->setAuteur(ui->editModGAuteur->text().trimmed());
        mg->setSource(ui->editModGSource->text().trimmed());
        mg->setVersion(ui->editModGVersion->text().trimmed());
        mg->setDateSortie(ui->dateModGSortie->date());
        mg->setResolution(ui->editResolution->text().trimmed());
        mg->setPack(ui->editPack->text().trimmed());
    }
    else if (auto* mgp = qobject_cast<ModGameplay*>(m_itemCourant)) {
        const QString nouveauNom = ui->editModGpNom->text().trimmed();
        if (!nouveauNom.isEmpty() && nouveauNom != mgp->nom() && m_indexCourant.isValid()) {
            mgp->setNom(nouveauNom);
            m_library->setData(m_indexCourant, nouveauNom, Qt::EditRole);
            ui->labelTitreHeader->setText(nouveauNom);
        }
        mgp->setAuteur(ui->editModGpAuteur->text().trimmed());
        mgp->setSource(ui->editModGpSource->text().trimmed());
        mgp->setVersion(ui->editModGpVersion->text().trimmed());
        mgp->setDateSortie(ui->dateModGpSortie->date());
        mgp->setCategorie(ui->editCategorie->text().trimmed());
    }

    rafraichirStatusBar();
}

void MainWindow::onParcourirJaquette()
{
    if (!m_jeuCourant) return;

    const QString chemin = QFileDialog::getOpenFileName(
        this, tr("Choisir une jaquette"), QString(),
        tr("Images (*.png *.jpg *.jpeg *.webp *.bmp)"));
    if (chemin.isEmpty()) return;

    m_jeuCourant->setJaquette(chemin);
    afficherJaquette(ui->btnJaquette, chemin);
}

// -----------------------------------------------------------------------------
// Recherche, filtrage, tri et barre d'état
// -----------------------------------------------------------------------------

void MainWindow::onCriteresChanged()
{
    GameFilterProxy::Criteres criteres = GameFilterProxy::Critere::Aucun;
    if (ui->checkTitre->isChecked()) criteres |= GameFilterProxy::Critere::Titre;
    if (ui->checkGenre->isChecked()) criteres |= GameFilterProxy::Critere::Genre;
    if (ui->checkTags->isChecked())  criteres |= GameFilterProxy::Critere::Tags;

    m_proxy->setCriteres(criteres);
    m_proxy->setFiltreJoue(ui->checkJoue->isChecked());
    m_proxy->setFilterFixedString(ui->lineEdit->text());
    ui->treeView->expandAll();
}

void MainWindow::onTriChanged(int index)
{
    switch (index) {
    case 0: // Titre (A-Z)
        m_proxy->setModeTri(GameFilterProxy::ParTitre);
        m_proxy->sort(0, Qt::AscendingOrder);
        break;
    case 1: // Titre (Z-A)
        m_proxy->setModeTri(GameFilterProxy::ParTitre);
        m_proxy->sort(0, Qt::DescendingOrder);
        break;
    case 2: // Année (croissante)
        m_proxy->setModeTri(GameFilterProxy::ParAnnee);
        m_proxy->sort(0, Qt::AscendingOrder);
        break;
    case 3: // Année (décroissante)
        m_proxy->setModeTri(GameFilterProxy::ParAnnee);
        m_proxy->sort(0, Qt::DescendingOrder);
        break;
    case 4: // Note (croissante)
        m_proxy->setModeTri(GameFilterProxy::ParNote);
        m_proxy->sort(0, Qt::AscendingOrder);
        break;
    case 5: // Note (décroissante)
        m_proxy->setModeTri(GameFilterProxy::ParNote);
        m_proxy->sort(0, Qt::DescendingOrder);
        break;
    default:
        break;
    }
}

void MainWindow::rafraichirStatusBar()
{
    m_statNbJeux->setText(tr("Jeux : %1").arg(m_library->nombreDeJeux()));
    m_statNbJoues->setText(tr("Joués : %1").arg(m_library->nombreDeJeuxJoues()));
    m_statFichier->setText(m_cheminFichier.isEmpty()
                                ? tr("Sans titre")
                                : QFileInfo(m_cheminFichier).fileName());
}

void MainWindow::onAPropos()
{
    QMessageBox::about(this, tr("À propos de GameLibrary"),
        tr("<h2>GameLibrary 1.0</h2>"
            "<p>Gestionnaire hierarchique de bibliotheque de jeux video.</p>"
            "<p><b>Projet LAOA23</b> - ENSIIE 2026-2027</p>"
            "<p>Developpe par :<br>"
            "- Ibrahima DIABY<br>"
            "- Jean Francois Ngor SAGNE</p>"
            "<p>Code en C++17 avec Qt 6.</p>"));
}

// Theme Nuit stellaire
void MainWindow::appliquerThemeNuit()
{
    qApp->setStyleSheet(R"(
        QWidget { font-size: 12pt; }
        QMenuBar { font-size: 12pt; }
        QMenu { font-size: 12pt; }
        QTreeView, QListView { font-size: 12pt; }
        QGroupBox { font-size: 12pt; }
        QLabel#labelTitreHeader { font-size: 18pt; font-weight: bold; }
        QLabel#labelTypeSelectionne { font-size: 11pt; font-weight: bold; }


        /* Taille de police globale */
        QWidget { font-size: 12pt; }

        /* Entetes plus grands pour marquer la hierarchie */
        QLabel#labelTypeSelectionne { font-size: 11pt; font-weight: bold; }
        QLabel#labelTitreHeader { font-size: 17pt; font-weight: bold; }

        /* Menubar un peu plus visible */
        QMenuBar { font-size: 11pt; }
        QMenu { font-size: 12pt; }

        /* Arbre : items a 12pt pour la lisibilite */
        QTreeView, QListView { font-size: 12pt; }

        /* GroupBox titles */
        QGroupBox { font-size: 13pt; }


                /* Toolbar : Ajouter / Supprimer */
        QToolBar {
            background-color: #252b4a;
            border-bottom: 1px solid #d4af37;
            spacing: 10px;
            padding: 6px;
        }
        QToolButton {
            background-color: #3a4269;
            color: #e8e8f0;
            border: 1px solid #d4af37;
            border-radius: 4px;
            padding: 8px 16px;
            font-size: 11pt;
            font-weight: bold;
            min-width: 100px;
        }
        QToolButton:hover {
            background-color: #d4af37;
            color: #1a1f3a;
        }
        QToolButton:pressed {
            background-color: #ffe067;
            color: #1a1f3a;
        }


        /* ===== Dialogs (QFileDialog, QMessageBox, QInputDialog) ===== */
        QDialog { background-color: #1a1f3a; color: #e8e8f0; }
        QDialog QLabel { color: #e8e8f0; font-size: 11pt; }

        /* File dialog : liste et arborescence des fichiers */
        QFileDialog QListView, QFileDialog QTreeView {
            background-color: #4a5582;
            alternate-background-color: #525d8c;
            color: #ffffff;
            border: 1px solid #d4af37;
            font-size: 11pt;
        }
        QFileDialog QListView::item:selected,
        QFileDialog QTreeView::item:selected {
            background-color: #d4af37;
            color: #1a1f3a;
        }
        QFileDialog QListView::item:hover,
        QFileDialog QTreeView::item:hover {
            background-color: #5f6ba0;
        }

        /* File dialog : barre d'outils (fleches, dossier parent, etc) */
        QFileDialog QToolButton {
            background-color: #3a4269;
            color: #ffffff;
            border: 1px solid #4a5fc1;
            border-radius: 3px;
            padding: 4px 8px;
            min-width: 20px;
        }
        QFileDialog QToolButton:hover {
            background-color: #d4af37;
            color: #1a1f3a;
            border: 1px solid #d4af37;
        }

        /* File dialog : champs de saisie et combos */
        QFileDialog QLineEdit, QFileDialog QComboBox {
            background-color: #0f1226;
            color: #ffffff;
            border: 1px solid #d4af37;
            padding: 4px;
            font-size: 11pt;
        }

        /* File dialog : panneau lateral (favoris, Home, etc) */
        QFileDialog QSidebarWidget, QFileDialog QListView[uniformItemSizes="true"] {
            background-color: #252b4a;
            color: #ffffff;
        }


        /* File dialog : entetes de colonnes (Name, Size, Type, Date) */
        QFileDialog QHeaderView {
            background-color: #1a1f3a;
        }
        QFileDialog QHeaderView::section {
            background-color: #1a1f3a;
            color: #d4af37;
            padding: 6px 8px;
            border: none;
            border-right: 1px solid #d4af37;
            border-bottom: 2px solid #d4af37;
            font-weight: bold;
            font-size: 11pt;
        }
        QFileDialog QHeaderView::section:hover {
            background-color: #252b4a;
            color: #ffe067;
        }

        /* File dialog : liste principale -- texte des fichiers en blanc visible */
        QFileDialog QListView::item,
        QFileDialog QTreeView::item {
            color: #ffffff;
            padding: 4px;
        }

        /* File dialog : panneau lateral gauche (favoris, dossiers) */
        QFileDialog QListView {
            color: #ffffff;
        }
        QFileDialog QFrame {
            background-color: #252b4a;
            color: #ffffff;
        }

        /* Boutons Open / Cancel du dialogue : deja stylees par QPushButton,
           mais on force la lisibilite */
        QFileDialog QPushButton {
            min-width: 90px;
            padding: 6px 14px;
            font-size: 11pt;
        }

        /* QMessageBox */
        QMessageBox { background-color: #1a1f3a; }
        QMessageBox QLabel { color: #e8e8f0; font-size: 11pt; }
        QMessageBox QPushButton { min-width: 80px; }

        /* QInputDialog */
        QInputDialog { background-color: #1a1f3a; }
        QInputDialog QLabel { color: #e8e8f0; font-size: 11pt; }


        /* Fond principal */
        QMainWindow, QDialog { background-color: #1a1f3a; }
        QWidget { color: #e8e8f0; }
        QStackedWidget > QWidget { background-color: #1a1f3a; }

        /* Groupes */
        QGroupBox {
            background-color: #252b4a;
            border: 1px solid #3a4269;
            border-radius: 6px;
            margin-top: 12px;
            padding-top: 8px;
        }
        QGroupBox::title {
            color: #d4af37;
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 5px;
            font-weight: bold;
        }

        /* Champs de saisie */
        QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QDateEdit, QTextEdit {
            background-color: #0f1226;
            color: #e8e8f0;
            border: 1px solid #3a4269;
            border-radius: 3px;
            padding: 4px;
            selection-background-color: #d4af37;
            selection-color: #1a1f3a;
        }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus,
        QDoubleSpinBox:focus, QDateEdit:focus {
            border: 1px solid #d4af37;
        }

        /* Arborescence */
                /* Arborescence - fond clair pour voir les icones noires */
        QTreeView, QListView {
            background-color: #4a5582;
            alternate-background-color: #525d8c;
            color: #ffffff;
            border: 1px solid #d4af37;
            padding: 4px;
        }
        QTreeView::item {
            padding: 3px;
            min-height: 22px;
        }
        QTreeView::item:selected, QListView::item:selected {
            background-color: #d4af37;
            color: #1a1f3a;
            border-left: 3px solid #ffe067;
        }
        QTreeView::item:hover, QListView::item:hover {
            background-color: #5f6ba0;
        }

        /* Menus */
        QMenuBar {
            background-color: #0f1226;
            color: #e8e8f0;
            border-bottom: 1px solid #d4af37;
        }
        QMenuBar::item:selected { background-color: #d4af37; color: #1a1f3a; }
        QMenu {
            background-color: #252b4a;
            color: #e8e8f0;
            border: 1px solid #d4af37;
        }
        QMenu::item:selected { background-color: #d4af37; color: #1a1f3a; }

        /* Boutons */
        QPushButton {
            background-color: #3a4269;
            color: #e8e8f0;
            border: 1px solid #4a5fc1;
            border-radius: 4px;
            padding: 5px 14px;
        }
        QPushButton:hover {
            background-color: #4a5fc1;
            border: 1px solid #d4af37;
        }
        QPushButton:pressed { background-color: #d4af37; color: #1a1f3a; }

        /* Zone jaquette : drop zone doree quand vide */
        QPushButton#btnJaquette[empty="true"] {
            background-color: #0f1226;
            color: #d4af37;
            border: 2px dashed #d4af37;
            border-radius: 8px;
            font-size: 13px;
            font-weight: bold;
        }
        QPushButton#btnJaquette[empty="true"]:hover {
            background-color: #15193a;
            border: 2px dashed #ffe067;
            color: #ffe067;
        }
        QPushButton#btnJaquette[empty="false"] {
            background-color: #252b4a;
            border: 1px solid #d4af37;
            border-radius: 4px;
            padding: 2px;
        }

        /* Status bar */
        QStatusBar {
            background-color: #0f1226;
            color: #d4af37;
            border-top: 1px solid #d4af37;
        }
        QStatusBar QLabel { color: #d4af37; }

        /* Barre de defilement */
        QScrollBar:vertical { background-color: #0f1226; width: 10px; }
        QScrollBar::handle:vertical {
            background-color: #3a4269;
            border-radius: 5px;
            min-height: 20px;
        }
        QScrollBar::handle:vertical:hover { background-color: #d4af37; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }

        /* Cases a cocher */
        QCheckBox, QRadioButton { color: #e8e8f0; }
        QCheckBox::indicator:checked, QRadioButton::indicator:checked {
            background-color: #d4af37;
            border: 1px solid #d4af37;
        }

        /* Labels d'en-tete en dore */
        QLabel#labelTypeSelectionne, QLabel#labelTitreHeader {
            color: #d4af37;
            font-weight: bold;
        }

        /* Splitter */
        QSplitter::handle { background-color: #3a4269; }
    )");
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    QSettings settings("ENSIIE", "GameLibrary");
    settings.setValue("geometry", saveGeometry());
    settings.setValue("dernierFichier", m_cheminFichier);
    QMainWindow::closeEvent(event);
}

// Navigation vers un autre jeu via les combos pred/succ
void MainWindow::onNavigerVersPredecesseur()
{
    naviguerVersJeu(static_cast<Game*>(
        ui->comboPredecesseur->currentData().value<void*>()));
}

void MainWindow::onNavigerVersSuccesseur()
{
    naviguerVersJeu(static_cast<Game*>(
        ui->comboSuccesseur->currentData().value<void*>()));
}

void MainWindow::naviguerVersJeu(Game* jeu)
{
    if (!jeu) return;

    auto* plat = qobject_cast<Platform*>(jeu->parent());
    if (!plat) return;

    const int platRow = m_library->items().indexOf(plat);
    if (platRow < 0) return;
    const int jeuRow = plat->jeux().indexOf(jeu);
    if (jeuRow < 0) return;

    // Construire l'index source du jeu puis mapper vers le proxy
    const QModelIndex platSrc = m_library->index(platRow, 0, QModelIndex());
    const QModelIndex jeuSrc  = m_library->index(jeuRow, 0, platSrc);
    const QModelIndex jeuProxy = m_proxy->mapFromSource(jeuSrc);

    if (jeuProxy.isValid()) {
        ui->treeView->expand(m_proxy->mapFromSource(platSrc));
        ui->treeView->setCurrentIndex(jeuProxy);
        ui->treeView->scrollTo(jeuProxy);
    }
}