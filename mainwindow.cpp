#include "arduino.h"
#include "stock.h"
#include <QTableView>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QObject>
#include <QIntValidator>
#include <QLabel>
#include <QStandardItemModel>
#include <QDebug>
#include <QtWidgets/QVBoxLayout>
#include <QTimer>



MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
        ui->setupUi(this);
        ui->le_id->setValidator(new QIntValidator(100, 9999999, this));
        ui->le_id_modif->setValidator(new QIntValidator(100, 9999999, this));
        ui->le_id_supp ->setValidator(new QIntValidator(100, 9999999, this));
        ui->le_id_recherche ->setValidator(new QIntValidator(100, 9999999, this));
        ui->tab_stock->setModel(S.afficher());

        ui->tab_chercher->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tab_chercher->setSelectionMode(QAbstractItemView::SingleSelection);
        ui->tab_chercher->setEditTriggers(QAbstractItemView::NoEditTriggers);

        //Methodes suivi

        // Initialiser le minuteur
        ui->tab_list_produit->setModel(S.afficher());
        ui->tab_list_produit->update();
        connect(ui->pb_demarrer_suivi, SIGNAL(clicked()), this, SLOT(on_pb_demarrerSuivi_clicked()));
        connect(ui->pb_arreter_suivi, SIGNAL(clicked()), this, SLOT(on_pb_arreterSuivi_clicked()));
            suiviEnTempsReelTimer = new QTimer(this);

            // Connecter le timeout du minuteur à la méthode SuiviEnTempsReel
                connect(suiviEnTempsReelTimer, SIGNAL(timeout()), this, SLOT(suivreEnTempsReel()));

                // Définir l'intervalle du minuteur (par exemple, toutes les 5 minutes)
                suiviEnTempsReelTimer->start(300000); // 300,000 millisecondes = 5 minutes

    // Arduino----------------------------------------------

               int ret=A.connect_arduino(); // Lancer la connexion à arduino
               switch(ret){
               case(0):qDebug() << "Arduino is available and connected to : "<< A.getarduino_port_name();
                   break;
               case(1):qDebug() << "Arduino is available but not connected to : "<< A.getarduino_port_name();
                   break;
               case(-1):qDebug() << "Arduino is not available";
                   break;
               }
               QObject::connect(A.getserial(),SIGNAL(readyRead()),this,SLOT(update_label())); // Permet de lancer
               // le slot update_label suite à la réception du signal readyRead (Reception de données).
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pb_ajouter_clicked()
{
    int id = ui->le_id->text().toInt();
    int quantiteStock = ui->le_quantite->text().toInt();
    int alerteStock = ui->le_alerte->text().toInt();
    float coutUnitaire = ui->le_cout->text().toFloat();
    QString fournisseur = ui->le_fournisseur->text();
    QString emplacement = ui->le_emplacement->text();
    QString nomProduit = ui->le_nomProduit->text();
    QDate dateAjout = ui->le_date->date();

    if (S.rechercherId(id)) {
        QMessageBox::critical(nullptr, QObject::tr("Not OK"),
            QObject::tr("Cet identifiant existe déjà.\n"
                "Click Cancel to exit."), QMessageBox::Cancel);
    } else {
        bool test = S.ajouter(id, quantiteStock, alerteStock, coutUnitaire, fournisseur, emplacement, nomProduit, dateAjout);

        if (test) {
            QMessageBox::information(nullptr, QObject::tr("OK"),
                QObject::tr("Ajout effectué avec succès.\n"
                    "Click Cancel to exit."), QMessageBox::Cancel);
            ui->tab_stock->setModel(S.afficher());
        } else {
            QMessageBox::critical(nullptr, QObject::tr("Not OK"),
                QObject::tr("Ajout non effectué.\n"
                    "Click Cancel to exit."), QMessageBox::Cancel);
        }
    }
}
void MainWindow::on_pb_supprimer_clicked()
{
    int id = ui->le_id_supp->text().toInt();

    // Vérifiez d'abord si l'identifiant existe
    if (S1.idExiste(id)) {
        // Si l'identifiant existe, procédez à la suppression
        bool test = S1.supprimer(id);

        if (test) {
            QMessageBox::information(nullptr, QObject::tr("OK"),
                        QObject::tr("Suppression effectuée avec succès.\n"
                                    "Click Cancel to exit."), QMessageBox::Cancel);
            ui->tab_stock->setModel(S.afficher());
        } else {
            QMessageBox::critical(nullptr, QObject::tr("Not OK"),
                        QObject::tr("Suppression non effectuée.\n"
                            "Click Cancel to exit."), QMessageBox::Cancel);
        }
    } else {
        // Si l'identifiant n'existe pas, affichez une alerte
        QMessageBox::critical(nullptr, QObject::tr("Not OK"),
                    QObject::tr("Ce produit n'existe pas.\n"
                        "Click Cancel to exit."), QMessageBox::Cancel);
    }
}

void MainWindow::on_pb_modifier_clicked()
{
    int id = ui->le_id_modif->text().toInt();
    int nouvelleQuantite = ui->le_quantite_modif->text().toInt();
    int nouvelleAlerteStock = ui->le_alerte_modif->text().toInt();
    float nouveauCoutUnitaire = ui->le_cout_modif->text().toFloat();
    QString nouveauFournisseur = ui->le_fournisseur_modif->text();
    QString nouvelEmplacementStock = ui->le_emplacement_modif->text();
    QString nouveauNom = ui->le_nomproduit_modif->text();
    QDate nouvelleDate = ui->le_date_modif->date();

    if (S.rechercherId(id)) {
        if (S.modifier(id, nouvelleQuantite, nouveauNom, nouvelleDate, nouvelleAlerteStock, nouveauCoutUnitaire, nouveauFournisseur, nouvelEmplacementStock)) {
            QMessageBox::information(nullptr, QObject::tr("OK"),
                QObject::tr("Modification effectuée avec succès.\n"
                    "Click Cancel to exit."), QMessageBox::Cancel);
            ui->tab_stock->setModel(S.afficher());
        } else {
            QMessageBox::critical(nullptr, QObject::tr("Not OK"),
                QObject::tr("Modification non effectuée.\n"
                    "Click Cancel to exit."), QMessageBox::Cancel);
        }
    } else {
        QMessageBox::critical(nullptr, QObject::tr("Not OK"),
            QObject::tr("Cet identifiant n'existe pas.\n"
                "Click Cancel to exit."), QMessageBox::Cancel);
    }
}
void MainWindow::on_pb_calculer_clicked()
{
    float valeurTotale = S.calculerValeurStockTotale();

    if (S.calculerValeurStockTotale())
        {
            QMessageBox::information(nullptr, QObject::tr("OK"),
                QObject::tr("Calcul effectué avec succès.\n"
                    "Click Cancel to exit."), QMessageBox::Cancel);
            ui->QLabel1->setText(QString("Valeur totale du stock est :  ") + QString::number(valeurTotale, 'f', 3)+ " dt");
          //  ui->QLabel1->setText("Valeur totale du stock : dt" + QString::number(valeurTotale, 'f', 2));
        } else {
            QMessageBox::critical(nullptr, QObject::tr("Not OK"),
                QObject::tr("Calcul non effectuée.\n"
                    "Click Cancel to exit."), QMessageBox::Cancel);
        }
}


void MainWindow::on_pb_demarrer_suivi_clicked()
{
    // Appeler la méthode SuiviEnTempsReel de l'objet Stock
    S.SuiviEnTempsReel();

}

void MainWindow::on_pb_arreter_suivi_clicked()
{

}
void MainWindow::suivreEnTempsReel() {
    // Mettez ici la logique que vous souhaitez exécuter à chaque timeout du minuteur

    // Exemple : Mettez à jour une étiquette avec la date et l'heure actuelles
    QDateTime currentTime = QDateTime::currentDateTime();
    QString timeString = currentTime.toString("hh:mm:ss");

    ui->label_mise_a_jour->setText("Dernière mise à jour : " + timeString);
}


void MainWindow::on_pb_chercher_clicked()
{
    int idRecherche = ui->le_id_recherche->text().toInt();

       // Recherche le produit par son identifiant
       Stock produitTrouve = S.rechercherParId(idRecherche);

       // Crée un modèle de tableau
       QStandardItemModel *model = new QStandardItemModel();

       // Ajoute des en-têtes au modèle
       model->setHorizontalHeaderLabels({"ID", "Nom du produit", "Quantité stock", "Cout unitaire", "Fournisseur", "Emplacement", "Date d'ajout ", "Alerte stock"});

       // Ajoute une ligne avec les informations du produit
       QList<QStandardItem *> row;
       row << new QStandardItem(QString::number(produitTrouve.getId()))
           << new QStandardItem(produitTrouve.getNomProduit())
           << new QStandardItem(QString::number(produitTrouve.getQuantiteStock()))
           << new QStandardItem(QString::number(produitTrouve.getCoutUnitaire()))
           << new QStandardItem(produitTrouve.getFournisseur())
           << new QStandardItem(produitTrouve.getEmplacementStock())
           << new QStandardItem(produitTrouve.getDateAjout().toString())
           << new QStandardItem(QString::number(produitTrouve.getAlerteStock()));
       model->appendRow(row);

       if (!produitTrouve.getId()) {
           QMessageBox::critical(nullptr, QObject::tr("Not OK"),
               QObject::tr("Cet Produit n'existe pas.\n"
                   "Click Cancel to exit."), QMessageBox::Cancel);
       } else {
           QMessageBox::information(nullptr, QObject::tr("OK"),
               QObject::tr("Recherche effectuée avec succès.\n"
                   "Click Cancel to exit."), QMessageBox::Cancel);
           // Applique le modèle au QTableView
           ui->tab_chercher->setModel(model);
       }
   }



void MainWindow::on_pb_trier_id_clicked()
{
    QSqlQueryModel* modelTri = S.trierParId();


        if (S.trierParId()) {
            QMessageBox::information(nullptr, QObject::tr("OK"),
                                     QObject::tr("Tri par coût unitaire effectué avec succès."),
                                     QMessageBox::Ok);
            ui->tab_affich_tri->setModel(modelTri);
        } else {
            QMessageBox::warning(nullptr, QObject::tr("Avertissement"),
                                 QObject::tr("Aucune donnée à trier ou erreur de tri."),
                                 QMessageBox::Ok);
        }
}

void MainWindow::on_pb_trier_unitaire_clicked()
{
    QSqlQueryModel* modelTri = S.trierParQuantiteStock();


       if (S.trierParQuantiteStock()) {
           QMessageBox::information(nullptr, QObject::tr("OK"),
                                    QObject::tr("Tri par quantité effectué avec succès."),
                                    QMessageBox::Ok);
           ui->tab_affich_tri->setModel(modelTri);
       } else {
           QMessageBox::warning(nullptr, QObject::tr("Avertissement"),
                                QObject::tr("Aucune donnée à trier ou erreur de tri."),
                                QMessageBox::Ok);
       }
}
void MainWindow::on_pb_trier_quantite_2_clicked()
{
   QSqlQueryModel* modelTri = S.trierParQuantiteStock();
        if (S.trierParQuantiteStock()) {
            QMessageBox::information(nullptr, QObject::tr("OK"),
                                     QObject::tr("Tri par coût unitaire effectué avec succès."),
                                     QMessageBox::Ok);
            ui->tab_affich_tri->setModel(modelTri);
        } else {
            QMessageBox::warning(nullptr, QObject::tr("Avertissement"),
                                 QObject::tr("Aucune donnée à trier ou erreur de tri."),
                                 QMessageBox::Ok);
        }
}

void MainWindow::afficherStatistiques()
{
    // Supprimez le widget existant s'il y en a un
    if (ui->tab_statistique->model() && ui->tab_statistique->model()->rowCount() > 0) {
        QLayoutItem *item = ui->tab_statistique->layout()->takeAt(0);
        delete item->widget();
        delete item;
    }

    // Génère les statistiques sous forme de QTableView
    QTableView *statTableView = S.genererStatistiques();

    // Ajoutez le QTableView à votre interface utilisateur
    ui->tab_statistique->setModel(statTableView->model());
    ui->tab_statistique->setColumnWidth(0, 200);  // Ajustez la largeur de la première colonne par exemple

    // Rafraîchissez la vue
    ui->tab_statistique->update();
}

void MainWindow::on_pb_statistique_clicked()
{
    afficherStatistiques();
}


// ------------------------------- la partie Arduino------------------------


void MainWindow::on_pb_lampe_on_clicked()  // Implementation du slot boutton ON
{
    A.write_to_arduino("1");
}

void MainWindow::on_pb_lampe_off_clicked()
{
    A.write_to_arduino("0");
}

void MainWindow::on_pb_lampe_plus_clicked()
{
    A.write_to_arduino("2");
}

void MainWindow::on_pb_lampe_moins_clicked()
{
    A.write_to_arduino("3");
}

void MainWindow::update_label()
{

    data=A.read_from_arduino();
    if(data=="1")
        ui->pb_lampe_on->setText("ON");  // SI les données reçues de arduino via la liaison série sont égales à 1
    // alors afficher ON
    else if (data=="0")
        ui->pb_lampe_off->setText("OFF");  // SI les données reçues de arduino via la liaison série sont égales à 0
    // alors afficher OFF
}
