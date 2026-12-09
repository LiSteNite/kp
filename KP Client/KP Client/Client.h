#pragma once
#include <QTcpSocket>

class Client :public QObject {
	Q_OBJECT
private:
	QTcpSocket* socket;
	bool isConnected = false;
public:
	Client() {
		socket = new QTcpSocket(this);
		socket->connectToHost("127.0.0.1", 55555); //127.0.0.1 192.168.1.100
		connect(socket, &QTcpSocket::connected, this, &Client::onConnected);
		connect(socket, &QTcpSocket::readyRead, this, &Client::onReadyRead);
		//connect(socket, &QTcpSocket::errorOccurred, this, &Client::onSocketError);
	}
signals:

private slots:
	void onConnected() {
		isConnected = true;
	}

	void onReadyRead()
	{
		QByteArray data = socket->readAll();   // забираем всё, что пришло
		QString text = QString::fromUtf8(data);
		qDebug() << "от сервера:" << text;
	}
};