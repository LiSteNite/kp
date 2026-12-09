#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_KPClient.h"
#include "Client.h"

class KPClient : public QMainWindow
{
    Q_OBJECT

public:
    KPClient(QWidget *parent = nullptr);
    ~KPClient();

private:
    Ui::KPClientClass ui;
    Client* client;

public slots:
    void on_pushButton_3_clicked();

};

