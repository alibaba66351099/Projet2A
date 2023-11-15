#ifndef ARDUINO_H
#define ARDUINO_H

#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QDebug>


class ARDUINO
{
public:
    ARDUINO();
    int connect_arduino(); //permet de connecter le pc à Arduino
    int close_arduino(); //Permet de fermer la connexion
    int write_to_arduino(QByteArray ); // envoyer les données vers arduino
    QByteArray read_from_arduino(); // Recevoir des données de la carte Arduino
    QSerialPort* getserial(); // Accesseur
    QString getarduino_port_name();

private:
  QSerialPort* serial; // Cet objet rassemble des informations (vitesse, bits de données, etc.)
  //et des fonctions (envoi, lecture de reception,...) sur ce qu'est une voie série pour Arduino.
  static const quint16 arduino_uno_vendor_id=9025;
  static const quint16 arduino_uno_producy_id=67;
  QString arduino_port_name;
  bool arduino_is_avelable;
  QByteArray data;  // Contennant les données lues à partir d'Arduino
};

#endif // ARDUINO_H
