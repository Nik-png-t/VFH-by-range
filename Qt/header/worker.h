// worker.h
#ifndef WORKER_H
#define WORKER_H

#include <QObject>
#include <QThread>
#include <iostream>
using namespace std;

class Worker : public QThread
{
    Q_OBJECT
    void run() {
        while (1){
            emit updated();
            QThread::sleep(1);
        }
    }

    signals:
        void updated();
};

#endif // WORKER_H
