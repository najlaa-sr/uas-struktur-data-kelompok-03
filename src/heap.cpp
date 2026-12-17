#include "heap.h"
#include <iostream>

PriorityHeap::PriorityHeap(int cap) {
    capacity = (cap > 0) ? cap : 100;
    data = new Shipment[capacity];
    size = 0;
}

PriorityHeap::~PriorityHeap() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

int PriorityHeap::parentIndex(int i) const {
    return (i - 1) / 2;
}

int PriorityHeap::leftChildIndex(int i) const {
    return (2 * i) + 1;
}

int PriorityHeap::rightChildIndex(int i) const {
    return (2 * i) + 2;
}

void PriorityHeap::swapShipment(Shipment& a, Shipment& b) {
    Shipment temp = a;
    a = b;
    b = temp;
}

bool PriorityHeap::isEmpty() const {
    return size == 0;
}

bool PriorityHeap::isFull() const {
    return size >= capacity;
}

int PriorityHeap::getSize() const {
    return size;
}

void PriorityHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = parentIndex(index);
        if (data[index].prioritas > data[parent].prioritas) {
            swapShipment(data[index], data[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

void PriorityHeap::heapifyDown(int index) {
    while (true) {
        int largest = index;
        int left = leftChildIndex(index);
        int right = rightChildIndex(index);

        if (left < size && data[left].prioritas > data[largest].prioritas) {
            largest = left;
        }
        if (right < size && data[right].prioritas > data[largest].prioritas) {
            largest = right;
        }

        if (largest != index) {
            swapShipment(data[index], data[largest]);
            index = largest;
        } else {
            break;
        }
    }
}

bool PriorityHeap::push(const Shipment& item) {
    if (isFull()) {
        std::cout << "[Peringatan] Heap paket prioritas penuh (kapasitas: " << capacity << ").\n";
        return false;
    }
    if (item.beratKg <= 0 || item.idPaket.empty()) {
        std::cout << "[Peringatan] Data paket tidak valid (ID kosong atau berat <= 0).\n";
        return false;
    }

    data[size] = item;
    heapifyUp(size);
    size++;
    return true;
}

bool PriorityHeap::pop(Shipment& removedItem) {
    if (isEmpty()) {
        std::cout << "[Peringatan] Heap paket prioritas kosong, tidak ada paket untuk diproses.\n";
        return false;
    }

    removedItem = data[0];
    size--;

    if (size > 0) {
        data[0] = data[size];
        heapifyDown(0);
    }
    return true;
}

bool PriorityHeap::peek(Shipment& topItem) const {
    if (isEmpty()) {
        return false;
    }
    topItem = data[0];
    return true;
}

void PriorityHeap::displayHeap() const {
    if (isEmpty()) {
        std::cout << "Daftar paket prioritas (Max-Heap) saat ini kosong.\n";
        return;
    }

    std::cout << "=== Daftar Paket Prioritas (Array Max-Heap, Total: " << size << ") ===\n";
    for (int i = 0; i < size; i++) {
        std::cout << "[" << i << "] ID: " << data[i].idPaket
                  << " | Barang: " << data[i].namaBarang
                  << " | Prioritas: " << data[i].prioritas
                  << " | Berat: " << data[i].beratKg << " kg"
                  << " | Tujuan: " << data[i].kotaTujuan
                  << " | Status: " << data[i].status << "\n";
    }
}
