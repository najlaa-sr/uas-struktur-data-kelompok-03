#ifndef SHIPMENT_H
#define SHIPMENT_H

#include <string>

struct Shipment {
    std::string idPaket;      // Contoh: "PKT001" (unik, tidak boleh kosong)
    std::string namaBarang;   // Contoh: "Alat Kesehatan"
    double beratKg;           // Harus > 0
    std::string kotaAsal;     // Nama kota/gudang asal
    std::string kotaTujuan;   // Nama kota/tujuan pengiriman
    int prioritas;            // 1 = Reguler (Queue), 2 = Cepat, 3 = Darurat (Heap)
    std::string status;       // "Terdaftar" | "Dalam Antrean" | "Sedang Dikirim" | "Terkirim"
};

#endif