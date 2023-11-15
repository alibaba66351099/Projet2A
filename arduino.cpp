#include "arduino.h"

ARDUINO::ARDUINO()
{
    data=" ";
    arduino_port_name=" ";
    arduino_is_avelable= false;
    serial=new QSerialPort;
}
QString ARDUINO::getarduino_port_name()
{return arduino_port_name;}
QSerialPort* ARDUINO::getserial()
{return serial;}

int ARDUINO::connect_arduino()
{
    // Recherche du port sur lequel la carte arduino identifiée par
    // arduino_uno_vendar_id est connecté

    foreach(const QSerialPortInfo &servial_port_info, QSerialPortInfo::availablePorts()){
        if(servial_port_info.hasVendorIdentifier() && servial_port_info.hasProductIdentifier()){
            if(servial_port_info.vendorIdentifier() == arduino_uno_vendor_id && servial_port_info.productIdentifier()
                    == arduino_uno_producy_id){
                arduino_is_avelable = true;
                arduino_port_name = servial_port_info.portName();

            }
        }

    }
    qDebug() << "Arduino_port_name is :" << arduino_port_name;
    if(arduino_is_avelable){ // Confuguration de la communication {débit...}
        serial->setPortName(arduino_port_name);
        if(serial->open(QSerialPort::ReadWrite)){
            serial->setBaudRate(QSerialPort::Baud9600); // Débit : 9600 bits/s
            serial->setDataBits(QSerialPort::Data8); // Longueur des données : 8 bits,
            serial->setParity(QSerialPort::NoParity); // 1 bit de parité optionnel
            serial->setStopBits(QSerialPort::OneStop); // Nombre de bits de stop : 1
            serial->setFlowControl(QSerialPort::NoFlowControl);
            return 0;
        }
    }

}
int ARDUINO::close_arduino()
{
    if(serial->isOpen()){
            serial->close();
            return  0;
        }
    return 1;
}
int ARDUINO::write_to_arduino(QByteArray d)
{
    if(serial->isWritable()){
            serial->write(d);  // envoyer des données vers arduino
     }else{
        qDebug() << "Couldn't write to serial ! ";
    }

}
QByteArray ARDUINO::read_from_arduino()
{
    if(serial->isReadable()){
            data=serial->readAll(); //Recupérer les données reçues
            return  data;
    }
}

