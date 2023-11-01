//#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "stock.h"
#include <QMessageBox>
#include <QObject>
#include <QIntValidator>


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->le_id->setValidator(new QIntValidator(100, 9999999, this));
    ui->tab_stock->setModel(S.afficher());
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pb_ajouter_clicked()
{
    int id=ui->le_id->text().toInt();
    int quantiteStock=ui->le_quantite->text().toInt();
  QString nomProduit=ui->le_nomProduit->text();
    QDate dateAjout=ui->le_date->date();

    if (S.rechercherId(id)) {
            // Si l'identifiant existe, affichez une alerte
            QMessageBox::critical(nullptr, QObject::tr("Not OK"),
                        QObject::tr("Cet identifiant existe déjà.\n"
                            "Click Cancel to exit."), QMessageBox::Cancel);
        } else {
    Stock S(id, quantiteStock, nomProduit, dateAjout);

    bool test=S.ajouter();

    if(test) //Si requête executée --> QMessageBox::information
    {
        QMessageBox::information(nullptr, QObject::tr("OK"),
                    QObject::tr("Ajout effectué avec succes.\n"
                                "Click Cancel to exit."), QMessageBox::Cancel);
          ui->tab_stock->setModel(S.afficher());
}
   else //Si requête non executée --> QMessageBox::critical

        QMessageBox::critical(nullptr, QObject::tr("Not OK"),
                    QObject::tr("Ajout non effectué.\n"
                             "Click Cancel to exit."), QMessageBox::Cancel);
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
    QString nouveauNom = ui->le_nomproduit_modif->text();
    QDate nouvelleDate = ui->le_date_modif->date();

    // Vérifiez d'abord si l'identifiant existe
    if (S.rechercherId(id)) {
        // Si l'identifiant existe, procédez à la modification
        if (S.modifier(id, nouvelleQuantite, nouveauNom, nouvelleDate)) {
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
        // Si l'identifiant n'existe pas, affichez une alerte
        QMessageBox::critical(nullptr, QObject::tr("Not OK"),
                    QObject::tr("Cet identifiant n'existe pas.\n"
                        "Click Cancel to exit."), QMessageBox::Cancel);
    }
}
