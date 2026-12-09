#include "KPClient.h"

KPClient::KPClient(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
}

void KPClient::on_pushButton_3_clicked() {
    client = new Client();
}

KPClient::~KPClient()
{}

