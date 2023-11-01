//#include "stock.h"
#include <QSqlQuery>
#include <QDebug>
#include <QObject>

Stock::Stock()
{
    id=0; quantiteStock=0; nomProduit=" ";
}

Stock::Stock(int id, int quantiteStock, QString nomProduit, QDate dateAjout)
{   this->id=id; this->quantiteStock=quantiteStock; this->nomProduit=nomProduit; this->dateAjout=dateAjout;}
int Stock::getid(){return id;}
int Stock::getquantiteStock(){return quantiteStock;}
QString Stock::getnomProduit(){return nomProduit;}
QDate Stock::getdateAjout(){return dateAjout;}
void Stock::setid(int){this->id=id;}
void Stock::setquantiteStock(int){this->quantiteStock=quantiteStock;}
void Stock::setnomProduit(QString){this->nomProduit=nomProduit;}
void Stock::setdateAjout(QDate){this->dateAjout=dateAjout;}
bool Stock::ajouter()
{
    bool test=false;
    QString id_string= QString::number(id);
    QString quantiteStock_string= QString::number(quantiteStock);

      QSqlQuery query;
          query.prepare("INSERT INTO GESTIONDESTOCK (id, quantitestock, nomproduit, dateajout) "
                        "VALUES (:id, :quantiteStock, :nomProduit, :dateAjout)");
          query.bindValue(":id", id_string);
          query.bindValue(":nomProduit", nomProduit);
          query.bindValue(":quantiteStock", quantiteStock_string);
          query.bindValue(":dateAjout", dateAjout);
          if (query.exec()) {
                  test = true; // L'insertion a réussi, mettez test à true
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
          model->setHeaderData(3, Qt::Horizontal, QObject::tr("DATEAJOUT"));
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
bool Stock::modifier(int id, int nouvelleQuantite, const QString& nouveauNom, const QDate& nouvelleDate)
{
    QSqlQuery query;
    query.prepare("UPDATE GESTIONDESTOCK SET quantitestock = :nouvelleQuantite, nomproduit = :nouveauNom, dateajout = :nouvelleDate WHERE id = :id");
    query.bindValue(":nouvelleQuantite", nouvelleQuantite);
    query.bindValue(":nouveauNom", nouveauNom);
    query.bindValue(":nouvelleDate", nouvelleDate);
    query.bindValue(":id", id);

    return query.exec();
}
