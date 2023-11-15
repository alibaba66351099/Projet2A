#ifndef STOCK_H
#define STOCK_H
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>

#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QChart>

#include <QString>
#include <QDate>
#include <QSqlQueryModel>
#include <QObject>
#include <QSqlRecord>
#include <QTableView>

QT_CHARTS_USE_NAMESPACE

class Stock
{


public:
    Stock();
    Stock(int, int, int, float, QString, QString, QString, QDate);
    int getid() const;
    int getquantiteStock() const;
    int getAlerteStock() const;
    float getcoutUnitaire() const;
    QString getnomProduit() const;
    QString getemplacementStock() const;
    QString getfournisseur() const;
    QDate getdateAjout() const;
    //e'eeeeeeeeee
        int getId() const;
        float getCoutUnitaire() const;
        QString getFournisseur() const;
        QString getEmplacementStock() const;
        QDate getDateAjout() const;

    // Ajoute des fonctions d'accès et de modification
        void setId(int id);
        void setQuantiteStock(int quantiteStock);
        void setAlerteStock(int alerteStock);
        void setCoutUnitaire(float coutUnitaire);
        void setNomProduit(const QString &nomProduit);
        void setEmplacementStock(const QString &emplacementStock);
        void setFournisseur(const QString &fournisseur);
        void setDateAjout(const QDate &dateAjout);
        QString getNomProduit() const;
        int getQuantiteStock() const;

    bool ajouter(int id, int quantiteStock, int alerteStock, float coutUnitaire, QString fournisseur, QString emplacementStock, QString nomProduit, QDate dateAjout);
    QSqlQueryModel *afficher();
    QSqlQueryModel* afficherTriee(const QString& tri); // Affichage du tri
    bool idExiste(int id);
    bool supprimer(int id);
    bool rechercherId(int id);
    bool modifier(int id, int nouvelleQuantite, QString nouveauNom, QDate nouvelleDate, int nouvelleAlerteStock, float nouveauCoutUnitaire, QString nouveauFournisseur, QString nouvelEmplacementStock);
    Stock rechercherParId(int id);
    float calculerValeurStockTotale();  //Les 2 metiers----------------------------------------------------------------------------------
    void suivreEnTempsReel();
    QTableView* genererStatistiques();

    // Methode tri
    QSqlQueryModel* trierParId();
    QSqlQueryModel* trierParQuantiteStock();
    QSqlQueryModel* trierParCoutUnitaire();

signals:
    void StockAlerteSignal(int id, const QString &nomProduit, int quantiteStock, int alerteStock);
public slots:
    void SuiviEnTempsReel();

private:
    int id;
    int quantiteStock;
    int alerteStock;
    QString nomProduit;
    float coutUnitaire;
    QString fournisseur;
    QDate dateAjout;
    QString emplacementStock;


};

#endif // STOCK_H
