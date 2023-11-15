#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QObject>
#include "stock.h"
#include "arduino.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QTimer *suiviEnTempsReelTimer;

private slots:
    void on_pb_ajouter_clicked();

    void on_pb_supprimer_clicked();

    void on_pb_modifier_clicked();

    void on_pb_calculer_clicked();

    void on_pb_chercher_clicked();

    void on_pb_trier_id_clicked();

    void on_pb_trier_unitaire_clicked();

    void on_pb_trier_quantite_2_clicked();

    void on_pb_statistique_clicked();

    void afficherStatistiques();
    void suivreEnTempsReel();

    void on_pb_demarrer_suivi_clicked();

    void on_pb_arreter_suivi_clicked();

 // Arduino---------------------------------------------------

    void update_label();  //slot permettant la mise à jour du label état de la lampe 1,

    // Ce slot est lancé à chaque réception d'un message de Arduino


    void on_pb_lampe_on_clicked(); // Boutton ON

    void on_pb_lampe_off_clicked();  // Boutton OFF

    void on_pb_lampe_plus_clicked(); // Boutton +

    void on_pb_lampe_moins_clicked(); // Boutton -


private:
    Ui::MainWindow *ui;
    Stock S;
    Stock S1;
    ARDUINO A; // objet temporaire
    QByteArray data;
};

#endif // MAINWINDOW_H
