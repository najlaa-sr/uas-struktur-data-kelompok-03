#ifndef QUEUE_H
#define QUEUE_H

#include "shipment.h"

const int MAX_QUEUE = 100;

class ShipmentQueue {
private:
    Shipment data[MAX_QUEUE];
    int frontIdx;
    int rearIdx;
    int count;

public:
    ShipmentQueue();

    bool isEmpty() const;
    bool isFull() const;
    int size() const;

    bool enqueue(const Shipment& paket);
    bool dequeue(Shipment& paketKeluar);
    bool peek(Shipment& paketDepan) const;
    void displayQueue() const;
};

#endif