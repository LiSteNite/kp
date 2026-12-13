#pragma once

#include <QObject>
#include <pcap.h>

class NetworkPars : public QObject
{
    Q_OBJECT
private:
    pcap_t* captureHandle = nullptr;

public:
    NetworkPars() {

    }
    


    void openAdapter() {
        pcap_if_t* alldevs = nullptr;
        pcap_if_t* device = nullptr;
        char errbuf[PCAP_ERRBUF_SIZE] = { 0 };

        // 1. Получаем список всех адаптеров
        if (pcap_findalldevs(&alldevs, errbuf) == -1) {
            qDebug() << "Ошибка поиска адаптеров:" << errbuf;
            return;
        }

        // 2. Выбираем первый адаптер (для простоты)
        // В реальном приложении здесь нужно дать пользователю выбрать адаптер из списка
        device = alldevs;

        if (device == nullptr) {
            qDebug() << "Адаптеры не найдены.";
            pcap_freealldevs(alldevs);
            return;
        }

        // Важно: используем именно device->name, а не description
        QString deviceName = QString::fromLocal8Bit(device->name);
        qDebug() << "Попытка открыть адаптер:" << deviceName;

        // 3. Открываем адаптер через pcap_open_live
        // snaplen = 65536 (захватываем кадр целиком)
        // promisc = 0 (обычный режим)
        // to_ms = 1000 (таймаут чтения 1 секунда)
        captureHandle = pcap_open_live(
            device->name,
            65536,
            0,
            1000,
            errbuf
        );

        if (captureHandle == nullptr) {
            qDebug() << "Ошибка открытия адаптера:" << errbuf;
        }
        else {
            qDebug() << "Адаптер успешно открыт!";
        }

        // 4. Освобождаем список адаптеров (он больше не нужен)
        pcap_freealldevs(alldevs);
    }

public slots:
    void listAdapterNames() {
        QList<QPair<QString, QString>> names;
        pcap_if_t* alldevs = nullptr; // сюда pcap_findalldevs положит список
        char errbuf[PCAP_ERRBUF_SIZE] = { 0 }; //текст ошибки

        if (pcap_findalldevs(&alldevs, errbuf) == -1) {
            qDebug() << "Adapter list error!!!!!!!!!!!!!!!!!!!!!:" << errbuf;
            return;
        }

        for (pcap_if_t* d = alldevs; d != nullptr; d = d->next) {
            names.append({ QString::fromLocal8Bit(d->name), QString::fromLocal8Bit(d->description) });
        }
        pcap_freealldevs(alldevs); //освобождение списка
        emit sendNames(names);
    }

signals:
    void sendNames(QList<QPair<QString, QString>> names);


};

