#include "stock.h"
#include <QSqlQuery>
#include <QDebug>
#include <QObject>
#include <algorithm>
#include <QSqlRecord>
#include <QtCharts/QChartView> //statistiq
#include <QtWidgets/QTableView>
#include <QStandardItemModel>
#include <QTableView>
#include <QStandardItemModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

Stock::Stock()
{
    id = 0;
    quantiteStock = 0;
    alerteStock = 0;
    coutUnitaire = 0;
    nomProduit = " ";
    emplacementStock = " ";
    fournisseur = " ";
}

Stock::Stock(int id, int quantiteStock, int alerteStock, float coutUnitaire, QString fournisseur, QString emplacementStock, QString nomProduit, QDate dateAjout)
{
    this->id = id;
    this->quantiteStock = quantiteStock;
    this->coutUnitaire = coutUnitaire;
    this->fournisseur = fournisseur;
    this->emplacementStock = emplacementStock;
    this->nomProduit = nomProduit;
    this->dateAjout = dateAjout;
    this->alerteStock = alerteStock;
}

// Implémentation des fonctions d'accès et de modification
void Stock::setId(int id)
{
    this->id = id;
}

void Stock::setQuantiteStock(int quantiteStock)
{
    this->quantiteStock = quantiteStock;
}

void Stock::setAlerteStock(int alerteStock)
{
    this->alerteStock = alerteStock;
}

void Stock::setCoutUnitaire(float coutUnitaire)
{
    this->coutUnitaire = coutUnitaire;
}

void Stock::setNomProduit(const QString &nomProduit)
{
    this->nomProduit = nomProduit;
}

void Stock::setEmplacementStock(const QString &emplacementStock)
{
    this->emplacementStock = emplacementStock;
}

void Stock::setFournisseur(const QString &fournisseur)
{
    this->fournisseur = fournisseur;
}

void Stock::setDateAjout(const QDate &dateAjout)
{
    this->dateAjout = dateAjout;
}

int Stock::getId() const
{
    return id;
}
int Stock::getAlerteStock() const
{
    return alerteStock;
}
QString Stock::getNomProduit() const
{
    return nomProduit;
}

int Stock::getQuantiteStock() const
{
    return quantiteStock;
}


float Stock::getCoutUnitaire() const
{
    return coutUnitaire;
}

QString Stock::getFournisseur() const
{
    return fournisseur;
}

QString Stock::getEmplacementStock() const
{
    return emplacementStock;
}

QDate Stock::getDateAjout() const
{
    return dateAjout;
}

//Tri

QSqlQueryModel* Stock::trierParId() {
    return afficherTriee("id");
}

QSqlQueryModel* Stock::trierParQuantiteStock() {
    return afficherTriee("quantiteStock");
}

QSqlQueryModel* Stock::trierParCoutUnitaire() {
    return afficherTriee("coutUnitaire");
}

//--------------------

bool Stock::ajouter(int id, int quantiteStock, int alerteStock, float coutUnitaire, QString fournisseur, QString emplacementStock, QString nomProduit, QDate dateAjout)
{
    bool test = false;
    QString id_string = QString::number(id);
    QString quantiteStock_string = QString::number(quantiteStock);
    QString alerteStock_string = QString::number(alerteStock);
    QString coutUnitaire_string = QString::number(coutUnitaire);

    QSqlQuery query;
    query.prepare("INSERT INTO GESTIONDESTOCK (id, quantitestock, nomproduit, dateajout, alerteStock, coutUnitaire, fournisseur, emplacementStock) "
                  "VALUES (:id, :quantiteStock, :nomProduit, :dateAjout, :alerteStock, :coutUnitaire, :fournisseur, :emplacementStock)");
    query.bindValue(":id", id_string);
    query.bindValue(":nomProduit", nomProduit);
    query.bindValue(":quantiteStock", quantiteStock_string);
    query.bindValue(":dateAjout", dateAjout);
    query.bindValue(":alerteStock", alerteStock_string);
    query.bindValue(":coutUnitaire", coutUnitaire_string);
    query.bindValue(":fournisseur", fournisseur);
    query.bindValue(":emplacementStock", emplacementStock);

    if (query.exec()) {
        test = true;
    }
    return test;
}


bool Stock::idExiste(int id)
{
    QSqlQuery query;
    query.prepare("SELECT id FROM GESTIONDESTOCK WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        return true; // L'identifiant existe dans la base de données
    }

    return false; // L'identifiant n'existe pas
}
bool Stock::supprimer(int id)
{
    QSqlQuery query;
    QString res=QString::number(id);
        query.prepare(" Delete from GESTIONDESTOCK where ID= :id");
        query.bindValue(":id", res);

        return query.exec();
}
QSqlQueryModel* Stock::afficher()
{
    QSqlQueryModel* model=new QSqlQueryModel();

          model->setQuery("SELECT* FROM GESTIONDESTOCK");
          model->setHeaderData(0, Qt::Horizontal, QObject::tr("IDENTIFIANT"));
          model->setHeaderData(1, Qt::Horizontal, QObject::tr("NOMPRODUIT"));
          model->setHeaderData(2, Qt::Horizontal, QObject::tr("QUANTITESTOCK"));
          model->setHeaderData(3, Qt::Horizontal, QObject::tr("COUTUNITAIRE"));
          model->setHeaderData(4, Qt::Horizontal, QObject::tr("FOURNISSEUR"));
          model->setHeaderData(5, Qt::Horizontal, QObject::tr("DATEAJOUT"));
          model->setHeaderData(6, Qt::Horizontal, QObject::tr("EMPLACEMENTSTOCK"));
          model->setHeaderData(7, Qt::Horizontal, QObject::tr("ALERTESTOCK"));
   return model;
}

bool Stock::rechercherId(int id)
{
    QSqlQuery query;
    query.prepare("SELECT id FROM GESTIONDESTOCK WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        return true; // L'identifiant existe dans la base de données
    }

    return false; // L'identifiant n'existe pas
}
bool Stock::modifier(int id, int nouvelleQuantite, QString nouveauNom, QDate nouvelleDate, int nouvelleAlerteStock, float nouveauCoutUnitaire, QString nouveauFournisseur, QString nouvelEmplacementStock)
{
    bool test=false;

    QString id_string = QString::number(id);
    QString quantiteStock_string = QString::number(nouvelleQuantite);
    QString alerteStock_string = QString::number(nouvelleAlerteStock);
    QString coutUnitaire_string = QString::number(nouveauCoutUnitaire);

    QSqlQuery query;
    query.prepare("UPDATE GESTIONDESTOCK SET quantitestock = :nouvelleQuantite, nomproduit = :nouveauNom, dateajout = :nouvelleDate, alerteStock = :nouvelleAlerteStock, coutUnitaire = :nouveauCoutUnitaire, fournisseur = :nouveauFournisseur, emplacementStock = :nouvelEmplacementStock WHERE id = :id");
    query.bindValue(":nouvelleQuantite", quantiteStock_string);
    query.bindValue(":nouveauNom", nouveauNom);
    query.bindValue(":nouvelleDate", nouvelleDate);
    query.bindValue(":nouvelleAlerteStock", alerteStock_string);
    query.bindValue(":nouveauCoutUnitaire", coutUnitaire_string);
    query.bindValue(":nouveauFournisseur", nouveauFournisseur);
    query.bindValue(":nouvelEmplacementStock", nouvelEmplacementStock);
    query.bindValue(":id", id_string);


    if (query.exec()) {
        test = true;
    }
    return test;
}
Stock Stock::rechercherParId(int id)
{
    QSqlQuery query;
        query.prepare("SELECT * FROM GESTIONDESTOCK WHERE id = :id");
        query.bindValue(":id", id);

        Stock resultat;

        if (query.exec() && query.next()) {
            resultat.setId(query.value(0).toInt());
            resultat.setNomProduit(query.value(1).toString());
            resultat.setQuantiteStock(query.value(2).toInt());
            resultat.setCoutUnitaire(query.value(3).toFloat());
            resultat.setFournisseur(query.value(4).toString());
            resultat.setDateAjout(query.value(5).toDate());
            resultat.setEmplacementStock(query.value(6).toString());
            resultat.setAlerteStock(query.value(7).toInt());

        }

        return resultat;
}
// Methodes tri

//Affich trier

QSqlQueryModel* Stock::afficherTriee(const QString &tri)
{
    QSqlQueryModel *model = new QSqlQueryModel();

    QString queryStr = "SELECT * FROM GESTIONDESTOCK ORDER BY " + tri;
    model->setQuery(queryStr);

    model->setHeaderData(0, Qt::Horizontal, QObject::tr("IDENTIFIANT"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("NOMPRODUIT"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("QUANTITESTOCK"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("COUTUNITAIRE"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("FOURNISSEUR"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("DATEAJOUT"));
    model->setHeaderData(6, Qt::Horizontal, QObject::tr("EMPLACEMENTSTOCK"));
    model->setHeaderData(7, Qt::Horizontal, QObject::tr("ALERTESTOCK"));

    return model;
}


//Mettier que j'ai devellopé
float Stock::calculerValeurStockTotale()
{
    float valeurTotale = 0.0;

    QSqlQuery query;
    query.prepare("SELECT quantitestock, coutUnitaire FROM GESTIONDESTOCK");
    if (query.exec()) {
        while (query.next()) {
            int quantite = query.value(0).toInt();
            float coutUnitaire = query.value(1).toFloat();
            valeurTotale += quantite * coutUnitaire;
        }
    }

    return valeurTotale;
}

void Stock::SuiviEnTempsReel()
{
     // Récupérer la liste des produits
    QSqlQueryModel* model = afficher();
    qDebug() << "3 :" << model->rowCount();

        for (int row = 0; row < model->rowCount(); ++row) {
            // Récupérer les informations du produit
            int id = model->record(row).value("IDENTIFIANT").toInt();
            QString nomProduit = model->record(row).value("NOMPRODUIT").toString();
            int quantiteStock = model->record(row).value("QUANTITESTOCK").toInt();
            int alerteStock = model->record(row).value("ALERTESTOCK").toInt();

            // Vérifier si le niveau de stock est inférieur ou égal au seuil d'alerte
            if (quantiteStock <= alerteStock) {
                // Afficher un message d'alerte
                QString message = QString("Alerte stock pour le produit %1 (ID : %2).\n"
                                          "Quantité en stock : %3\n")
                                          .arg(nomProduit)
                                          .arg(id)
                                          .arg(quantiteStock)
                                          .arg(alerteStock);

                QMessageBox::warning(nullptr, "Alerte Stock", message);
            }
        }
    }
//Méthode Statistique -----------------------------------------------------


//QTableView* Stock::genererStatistiques()
//{
    // Code pour récupérer les statistiques depuis la base de données
 //   QSqlQuery query;
  // query.prepare("SELECT nomproduit, quantitestock, coutunitaire FROM GESTIONDESSTOCK ");
 //   if (!query.exec()) {
 //       QMessageBox::information(nullptr, QObject::tr("OK"),
  //                               QObject::tr("Generer statistique effectué avec succès."),
  //                               QMessageBox::Ok);
//
 //   } else {
 //       QMessageBox::warning(nullptr, QObject::tr("Avertissement"),
 //                            QObject::tr("Aucune donnée genrer ou erreur de genererStatistique."),
 //                            QMessageBox::Ok);
 //   }
//
  //  // Création du modèle pour stocker les données
    //QStandardItemModel *model = new QStandardItemModel();

    // Ajoutez les colonnes au modèle si nécessaire
//    model->setHorizontalHeaderLabels({"Produit", "Prix Unitaire", "Quantité"});

    // Remplissez le modèle avec les données de la requête
  //  while (query.next()) {
    //    // Ajoutez les éléments à chaque ligne du modèle
      //  QList<QStandardItem*> rowItems;
        //for (int i = 0; i < query.record().count(); ++i) {
         //   rowItems.append(new QStandardItem(query.value(i).toString()));
        //}
       // model->appendRow(rowItems);
//    }

    // Créez un objet QTableView pour afficher le modèle
  //  QTableView *tableView = new QTableView();
    //tableView->setModel(model);

    //return tableView;
//}


QTableView* Stock::genererStatistiques()
{
    // Code pour récupérer les noms des colonnes depuis la base de données
    QSqlQuery columnsQuery("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS WHERE TABLE_NAME = 'GESTIONDESTOCK'");
    QStringList columnNames;

    while (columnsQuery.next()) {
        columnNames.append(columnsQuery.value(0).toString());
    }

    // Vérifiez si au moins une colonne a été trouvée
    if (columnNames.isEmpty()) {
        QMessageBox::critical(nullptr, "Erreur", "Aucune colonne trouvée dans la table.");
        return nullptr;
    }

    // Utilisez les noms des colonnes pour construire la requête
    QString selectColumns = columnNames.join(", ");
    QString queryString = QString("SELECT %1 FROM GESTIONDESTOCK").arg(selectColumns);

    QSqlQuery query(queryString);
    if (!query.exec()) {
        // Affichez un message d'alerte avec les détails de l'erreur SQL
        QString errorMessage = "Erreur lors de l'exécution de la requête :\n" + query.lastError().text();
        QMessageBox::critical(nullptr, "Erreur SQL", errorMessage);
        return nullptr;
    }

    // Création du modèle pour stocker les données
    QStandardItemModel *model = new QStandardItemModel();

    // Ajoutez les colonnes au modèle
    model->setHorizontalHeaderLabels(columnNames);

    // Remplissez le modèle avec les données de la requête
    while (query.next()) {
        // Ajoutez les éléments à chaque ligne du modèle
        QList<QStandardItem*> rowItems;
        for (int i = 0; i < columnNames.size(); ++i) {
            rowItems.append(new QStandardItem(query.value(i).toString()));
        }

        model->appendRow(rowItems);
    }

    // Créez un objet QTableView pour afficher le modèle
    QTableView *tableView = new QTableView();
    tableView->setModel(model);

    return tableView;
}

