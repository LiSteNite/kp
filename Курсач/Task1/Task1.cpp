#include "Task1.h"

Task1::Task1(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

}

void Task1::on_pushButton_clicked() {
    serv = new Server();
    servThread = new QThread(this);
    serv->moveToThread(servThread);
    servThread->start();
    connect(this, &Task1::startServ, serv, &Server::startServer);
    emit startServ();

    networkParser = new NetworkPars();
    netThread = new QThread(this);
    networkParser->moveToThread(netThread);
    qDebug() << "PUSSSSSSSSSSSSSSSSSSH";
}


Task1::~Task1()
{}

