#pragma once

#include <QtWidgets/QMainWindow>
#include <QThread>
#include <QStandardItemModel>
#include <QCloseEvent>
#include "ui_Task1.h"
#include <pcap.h>
#include <QDebug>
#include "Server.h"
#include "NetworkPars.h"



class Task1 : public QMainWindow
{
    Q_OBJECT

public:
    Task1(QWidget *parent = nullptr);
    ~Task1();

public slots:
    void on_pushButton_clicked();
protected:

private:
    Ui::Task1Class ui;
    Server *serv;
    QThread* servThread;
    QThread* netThread;
    NetworkPars* networkParser;

signals:
    void startServ();
};

