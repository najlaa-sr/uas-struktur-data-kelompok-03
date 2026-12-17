#include "shipment.h"
#include "searching.h"
#include <iostream>
#include <limits>
#include <string>

namespace {

constexpr int KAPASITAS_MAKSIMAL = 50;
constexpr int KAPASITAS_HASIL = 50;

void bersihkanInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void cetakDetailShipment(const Shipment& s, int index = -1) {
    if (index >= 0) {
        std::cout << "  [Indeks " << index << "]\n";
    }
    std::cout << "  ID Paket    : " << s.idPaket << "\n"
              << "  Nama Barang : " << s.namaBarang << "\n"
              << "  Berat       : " << s.beratKg << " kg\n"
              << "  Kota Asal   : " << s.kotaAsal << "\n"
              << "  Kota Tujuan : " << s.kotaTujuan << "\n"
              << "  Prioritas   : " << s.prioritas << "\n"
              << "  Status      : " << s.status << "\n"
              << "  ----------------------------------------\n";
}

void tampilkanSemuaPaket(const Shipment data[], int n) {
    if (data == nullptr || n <= 0) {
        std::cout << "\n[Info] Belum ada data paket tersimpan.\n";
        return;
    }

    std::cout << "\n=== DAFTAR SELURUH PAKET (Total: " << n << ") ===\n";
    for (int i = 0; i < n; ++i) {
        cetakDetailShipment(data[i], i);
    }
}

void muatDataAwal(Shipment data[], int& jumlahPaket) {
    Shipment awal[6] = {
        {"PKT001", "Alat Kesehatan", 2.5, "Makassar", "Palopo",   3, "Dalam Antrean"},
        {"PKT002", "Suku Cadang",    4.0, "Makassar", "Bone",     2, "Sedang Dikirim"},
        {"PKT003", "Dokumen",        0.5, "Makassar", "Palopo",   1, "Terdaftar"},
        {"PKT004", "Elektronik",     1.8, "Makassar", "Parepare", 2, "Terkirim"},
        {"PKT005", "Obat-obatan",    1.2, "Makassar", "Bone",     3, "Dalam Antrean"},
        {"PKT006", "Perlengkapan",   3.5, "Makassar", "Makassar", 1, "Terdaftar"}
    };

    jumlahPaket = 0;
    for (int i = 0; i < 6 && jumlahPaket < KAPASITAS_MAKSIMAL; ++i) {
        data[jumlahPaket] = awal[i];
        ++jumlahPaket;
    }
}

void tambahPaketBaru(Shipment data[], int& jumlahPaket) {
    if (jumlahPaket >= KAPASITAS_MAKSIMAL) {
        std::cout << "\n[Peringatan] Kapasitas array paket sudah penuh (" << KAPASITAS_MAKSIMAL << ").\n";
        return;
    }

    Shipment baru;
    std::cout << "\n--- Tambah Data Paket Baru ---\n";

    std::cout << "ID Paket (contoh PKT007): ";
    std::getline(std::cin, baru.idPaket);
    if (baru.idPaket.empty()) {
        std::cout << "[Gagal] ID Paket tidak boleh kosong.\n";
        return;
    }

    std::cout << "Nama Barang: ";
    std::getline(std::cin, baru.namaBarang);
    if (baru.namaBarang.empty()) {
        std::cout << "[Gagal] Nama barang tidak boleh kosong.\n";
        return;
    }

    std::cout << "Berat (kg, harus > 0): ";
    if (!(std::cin >> baru.beratKg) || baru.beratKg <= 0.0) {
        bersihkanInputBuffer();
        std::cout << "[Gagal] Berat harus berupa angka lebih dari 0.\n";
        return;
    }
    bersihkanInputBuffer();

    std::cout << "Kota Asal: ";
    std::getline(std::cin, baru.kotaAsal);

    std::cout << "Kota Tujuan: ";
    std::getline(std::cin, baru.kotaTujuan);

    std::cout << "Prioritas (1=Reguler, 2=Cepat, 3=Darurat): ";
    if (!(std::cin >> baru.prioritas) || (baru.prioritas < 1 || baru.prioritas > 3)) {
        bersihkanInputBuffer();
        std::cout << "[Gagal] Prioritas harus bernilai 1, 2, atau 3.\n";
        return;
    }
    bersihkanInputBuffer();

    std::cout << "Status (Terdaftar / Dalam Antrean / Sedang Dikirim / Terkirim): ";
    std::getline(std::cin, baru.status);
    if (baru.status.empty()) {
        baru.status = "Terdaftar";
    }

    data[jumlahPaket] = baru;
    ++jumlahPaket;
    std::cout << "[Sukses] Paket " << baru.idPaket << " berhasil ditambahkan.\n";
}

void jalankanLinearSearchKota(const Shipment data[], int jumlahPaket) {
    if (jumlahPaket <= 0) {
        std::cout << "\n[Info] Data paket kosong.\n";
        return;
    }

    std::string kota;
    std::cout << "\nMasukkan Kota Tujuan yang dicari: ";
    std::getline(std::cin, kota);

    Shipment hasil[KAPASITAS_HASIL];
    int ditemukan = linearSearchByKotaTujuan(data, jumlahPaket, kota, hasil, KAPASITAS_HASIL);

    if (ditemukan < 0) {
        std::cout << "[Error] Parameter pencarian tidak valid.\n";
    } else if (ditemukan == 0) {
        std::cout << "[Hasil] Tidak ada paket dengan kota tujuan \"" << kota << "\".\n";
    } else {
        std::cout << "\n[Hasil] Ditemukan " << ditemukan << " paket untuk kota tujuan \"" << kota << "\":\n";
        for (int i = 0; i < ditemukan; ++i) {
            cetakDetailShipment(hasil[i], i);
        }
    }
}

void jalankanLinearSearchStatus(const Shipment data[], int jumlahPaket) {
    if (jumlahPaket <= 0) {
        std::cout << "\n[Info] Data paket kosong.\n";
        return;
    }

    std::string status;
    std::cout << "\nMasukkan Status yang dicari (Terdaftar / Dalam Antrean / Sedang Dikirim / Terkirim): ";
    std::getline(std::cin, status);

    Shipment hasil[KAPASITAS_HASIL];
    int ditemukan = linearSearchByStatus(data, jumlahPaket, status, hasil, KAPASITAS_HASIL);

    if (ditemukan < 0) {
        std::cout << "[Error] Parameter pencarian tidak valid.\n";
    } else if (ditemukan == 0) {
        std::cout << "[Hasil] Tidak ada paket dengan status \"" << status << "\".\n";
    } else {
        std::cout << "\n[Hasil] Ditemukan " << ditemukan << " paket dengan status \"" << status << "\":\n";
        for (int i = 0; i < ditemukan; ++i) {
            cetakDetailShipment(hasil[i], i);
        }
    }
}

void jalankanBinarySearchId(Shipment data[], int jumlahPaket) {
    if (jumlahPaket <= 0) {
        std::cout << "\n[Info] Data paket kosong.\n";
        return;
    }

    std::string targetId;
    std::cout << "\nMasukkan ID Paket yang dicari (contoh: PKT003): ";
    std::getline(std::cin, targetId);

    if (!isSortedByIdPaket(data, jumlahPaket)) {
        std::cout << "[Info] Data belum terurut berdasarkan idPaket. Mengurutkan manual terlebih dahulu...\n";
        sortShipmentsByIdManual(data, jumlahPaket);
    }

    int idx = binarySearchByIdPaket(data, jumlahPaket, targetId);
    if (idx == -1) {
        std::cout << "[Hasil] Paket dengan ID \"" << targetId << "\" tidak ditemukan atau ID tidak valid.\n";
    } else {
        std::cout << "\n[Hasil] Paket ditemukan!\n";
        cetakDetailShipment(data[idx], idx);
    }
}

} // namespace

int main() {
    Shipment daftarPaket[KAPASITAS_MAKSIMAL];
    int jumlahPaket = 0;

    muatDataAwal(daftarPaket, jumlahPaket);

    int pilihan = -1;
    while (true) {
        std::cout << "\n======================================================\n"
                  << "   SISTEM DISTRIBUSI BARANG - MODUL SEARCHING (CLI)   \n"
                  << "======================================================\n"
                  << "1. Tampilkan Semua Paket\n"
                  << "2. Tambah Paket Baru\n"
                  << "3. Linear Search berdasarkan Kota Tujuan\n"
                  << "4. Linear Search berdasarkan Status Pengiriman\n"
                  << "5. Binary Search berdasarkan ID Paket\n"
                  << "6. Urutkan Data Manual berdasarkan ID Paket (Ascending)\n"
                  << "0. Keluar\n"
                  << "Pilih menu: ";

        if (!(std::cin >> pilihan)) {
            bersihkanInputBuffer();
            std::cout << "[Input Tidak Valid] Masukkan angka sesuai menu.\n";
            continue;
        }
        bersihkanInputBuffer();

        switch (pilihan) {
            case 1:
                tampilkanSemuaPaket(daftarPaket, jumlahPaket);
                break;
            case 2:
                tambahPaketBaru(daftarPaket, jumlahPaket);
                break;
            case 3:
                jalankanLinearSearchKota(daftarPaket, jumlahPaket);
                break;
            case 4:
                jalankanLinearSearchStatus(daftarPaket, jumlahPaket);
                break;
            case 5:
                jalankanBinarySearchId(daftarPaket, jumlahPaket);
                break;
            case 6:
                if (jumlahPaket <= 0) {
                    std::cout << "[Info] Data paket kosong, tidak ada yang diurutkan.\n";
                } else {
                    sortShipmentsByIdManual(daftarPaket, jumlahPaket);
                    std::cout << "[Sukses] Daftar paket berhasil diurutkan menaik berdasarkan idPaket.\n";
                }
                break;
            case 0:
                std::cout << "Program selesai. Terima kasih.\n";
                return 0;
            default:
                std::cout << "[Info] Pilihan menu tidak dikenali.\n";
                break;
        }
    }
}