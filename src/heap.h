#ifndef HEAP_H
#define HEAP_H

#include "shipment.h"

class PriorityHeap {
private:
    Shipment* data;
    int capacity;
    int size;

    int parentIndex(int i) const;
    int leftChildIndex(int i) const;
    int rightChildIndex(int i) const;
    void swapShipment(Shipment& a, Shipment& b);

public:
    explicit PriorityHeap(int cap = 100);
    ~PriorityHeap();

    bool isEmpty() const;
    bool isFull() const;
    int getSize() const;

    void heapifyUp(int index);
    void heapifyDown(int index);

    bool push(const Shipment& item);
    bool pop(Shipment& removedItem);
    bool peek(Shipment& topItem) const;
    void displayHeap() const;
};

#endif
