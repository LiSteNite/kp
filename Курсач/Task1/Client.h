#pragma once
#include <QThread>
#include <QStandardItemModel>
#include <QCloseEvent>
#include <pcap.h>
#include <QDebug>
#include <QTcpServer>
#include "Filter.h"

class Client :public QObject {
	Q_OBJECT
private:
	QTcpSocket* sock;
	Filter fltr;
public:
	Client(QTcpSocket* s) : sock(s) {

	}



};