#include "queue.h"
#include <iostream>
#include <iomanip>

ShipmentQueue::ShipmentQueue() {
    frontIdx = 0;
    rearIdx = -1;
    count = 0;
}

bool ShipmentQueue::isEmpty() const {
    return count == 0;
}

bool ShipmentQueue::isFull() const {
    return count == MAX_QUEUE;
}

int ShipmentQueue::size() const {
    return count;
}

bool ShipmentQueue::enqueue(const Shipment& paket) {
    if (isFull()) {
        std::cout << "[Peringatan] Antrean pengiriman reguler penuh!\n";
        return false;
    }
    rearIdx = (rearIdx + 1) % MAX_QUEUE;
    data[rearIdx] = paket;
    count++;
    return true;
}

bool ShipmentQueue::dequeue(Shipment& paketKeluar) {
    if (isEmpty()) {
        std::cout << "[Peringatan] Antrean pengiriman reguler kosong!\n";
        return false;
    }
    paketKeluar = data[frontIdx];
    frontIdx = (frontIdx + 1) % MAX_QUEUE;
    count--;
    return true;
}

bool ShipmentQueue::peek(Shipment& paketDepan) const {
    if (isEmpty()) {
        return false;
    }
    paketDepan = data[frontIdx];
    return true;
}

void ShipmentQueue::displayQueue() const {
    if (isEmpty()) {
        std::cout << "Antrean reguler saat ini kosong.\n";
        return;
    }

    std::cout << "\n=== ANTREAN PENGIRIMAN REGULER (FIFO) ===\n";
    std::cout << std::left
              << std::setw(5)  << "No"
              << std::setw(10) << "ID"
              << std::setw(22) << "Nama Barang"
              << std::setw(10) << "Berat"
              << std::setw(18) << "Tujuan"
              << "Status\n";
    std::cout << std::string(78, '-') << "\n";

    for (int i = 0; i < count; i++) {
        int idx = (frontIdx + i) % MAX_QUEUE;
        std::cout << std::left
                  << std::setw(5)  << (i + 1)
                  << std::setw(10) << data[idx].idPaket
                  << std::setw(22) << data[idx].namaBarang
                  << std::setw(10) << data[idx].beratKg
                  << std::setw(18) << data[idx].kotaTujuan
                  << data[idx].status << "\n";
    }
}