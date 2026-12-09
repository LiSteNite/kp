#pragma once
#include <QThread>
#include <QStandardItemModel>
#include <QCloseEvent>
#include <pcap.h>
#include <QDebug>
#include <QTcpServer>
#include <QTcpSocket>
#include "Client.h"

class Server :public QObject {
	Q_OBJECT

private:
	QTcpServer *ser = nullptr;
	bool isStarted = false;
	QList<Client*> clients;
public:
	Server() {

	}


signals:

public slots:
	void startServer() {
		if (isStarted) return;
		ser = new QTcpServer(this);
		bool ok = ser->listen(QHostAddress::Any, 55555);
		qDebug() << "STAAAAAAAAAAAAAAAAAAAAAAAART";
		if (!ok) {
			qDebug() << "не удалось:" << ser->errorString();
		}
		else {
			isStarted = true;
			connect(ser, &QTcpServer::newConnection, this, &Server::onNewConnection);
		}
	}

	void onNewConnection() {
		if (!isStarted) return;
		while (ser->hasPendingConnections()) {
			QTcpSocket* sock = ser->nextPendingConnection();
			sock->write("привет, клиент!\n");
			// обработать этого клиента
			Client* cl = new Client(sock);
		}
	}
	void sendFrame() {

	}
};