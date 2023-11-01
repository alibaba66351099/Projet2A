//#ifndef STOCK_H
#define STOCK_H

#include <QString>
#include <QDate>
#include <QSqlQueryModel>

class Stock
{
public:
    Stock();
    Stock(int, int, QString, QDate);
    int getid();
    int getquantiteStock();
    QString getnomProduit();
    QDate getdateAjout();
    void setid(int);
    void setquantiteStock(int);
    void setnomProduit(QString);
    void setdateAjout(QDate);
    bool ajouter();
    QSqlQueryModel* afficher();
    bool idExiste(int id);
    bool supprimer(int);
    bool rechercherId(int id);
    bool modifier(int id, int nouvelleQuantite, const QString& nouveauNom, const QDate& nouvelleDate);


private:
    int id;
    int quantiteStock;
    QString nomProduit;
    QDate dateAjout;




};

#endif // STOCK_H
