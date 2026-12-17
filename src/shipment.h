#ifndef SHIPMENT_H
#define SHIPMENT_H

#include <string>

const int MAX_SHIPMENTS = 500;

struct Shipment {
    std::string idPaket;
    std::string namaBarang;
    double beratKg;
    std::string kotaAsal;
    std::string kotaTujuan;
    int prioritas;
    std::string status;
};

struct ShipmentList {
    Shipment data[MAX_SHIPMENTS];
    int count = 0;
};

// === FUNGSI CRUD DATA PAKET & VALIDASI ===
bool isValidStatus(const std::string& status);
int cariIndeksPaket(const ShipmentList& list, const std::string& idPaket);
bool tambahPaket(ShipmentList& list, const Shipment& paketBaru, std::string& pesanError);
bool ubahPaket(ShipmentList& list, const std::string& idPaket, const Shipment& dataUpdate, std::string& pesanError);
bool ubahStatusPaket(ShipmentList& list, const std::string& idPaket, const std::string& statusBaru, std::string& pesanError);
bool hapusPaket(ShipmentList& list, const std::string& idPaket, std::string& pesanError);
void tampilSemuaPaket(const ShipmentList& list);

#endif
