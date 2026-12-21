#include <iostream>
#include <limits>
#include <string>

#include "shipment.h"
#include "queue.h"
#include "heap.h"
#include "graph.h"
#include "sorting.h"
#include "searching.h"

namespace {

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            clearInputBuffer();
            return value;
        }
        std::cout << "[Validasi] Masukkan angka antara " << minVal << " dan " << maxVal << ".\n";
        clearInputBuffer();
    }
}

double readPositiveDouble(const std::string& prompt) {
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value > 0.0) {
            clearInputBuffer();
            return value;
        }
        std::cout << "[Validasi] Berat harus lebih dari 0.\n";
        clearInputBuffer();
    }
}

std::string readNonEmptyLine(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, line);
        if (!line.empty()) {
            return line;
        }
        std::cout << "[Validasi] Input tidak boleh kosong.\n";
    }
}

void printShipment(const Shipment& s) {
    std::cout << "[" << s.idPaket << "] " << s.namaBarang
              << " | " << s.beratKg << " kg"
              << " | " << s.kotaAsal << " -> " << s.kotaTujuan
              << " | P" << s.prioritas
              << " | " << s.status << "\n";
}

void printMenu() {
    std::cout << "\n======================================================\n";
    std::cout << "   SISTEM DISTRIBUSI BARANG - KELOMPOK 3 (C++)        \n";
    std::cout << "======================================================\n";
    std::cout << "1. Tambah Paket Baru (CRUD + Queue/Heap)\n";
    std::cout << "2. Tampilkan Semua Paket\n";
    std::cout << "3. Ubah Status / Hapus Paket\n";
    std::cout << "4. Antrean Reguler (Queue FIFO)\n";
    std::cout << "5. Antrean Prioritas (Max-Heap)\n";
    std::cout << "6. Jaringan & Rute Terpendek (Graph)\n";
    std::cout << "7. Urutkan Paket (Merge Sort vs Insertion Sort)\n";
    std::cout << "8. Cari Paket (Linear Search & Binary Search)\n";
    std::cout << "0. Keluar\n";
}

} // namespace

int main() {
    ShipmentList catalog;
    ShipmentQueue regularQueue;
    PriorityHeap priorityHeap(MAX_SHIPMENTS);
    GraphDistribusi networkGraph;

    // Opsional: muat rute awal jika file tersedia
    // Muat rute awal dari file di folder data/
    if (!networkGraph.muatDariFile("data/rute_awal.txt")) {
        std::cout << "[Info] Gagal memuat data/rute_awal.txt, jaringan dimulai kosong.\n";
    }

    bool running = true;
    while (running) {
        printMenu();
        int choice = readIntInRange("Pilih menu (0-8): ", 0, 8);

        switch (choice) {
            case 1: {
                Shipment paket;
                paket.idPaket = readNonEmptyLine("ID Paket (contoh PKT001): ");
                paket.namaBarang = readNonEmptyLine("Nama Barang: ");
                paket.beratKg = readPositiveDouble("Berat (kg): ");
                paket.kotaAsal = readNonEmptyLine("Kota Asal: ");
                paket.kotaTujuan = readNonEmptyLine("Kota Tujuan: ");
                paket.prioritas = readIntInRange("Prioritas (1=Reguler, 2=Cepat, 3=Darurat): ", 1, 3);
                paket.status = "Dalam Antrean";

                std::string err;
                if (!tambahPaket(catalog, paket, err)) {
                    std::cout << "[Error] " << err << "\n";
                    break;
                }

                if (paket.prioritas == 1) {
                    regularQueue.enqueue(paket);
                    std::cout << "[OK] Paket masuk ke Queue (FIFO).\n";
                } else {
                    priorityHeap.push(paket);
                    std::cout << "[OK] Paket masuk ke PriorityHeap (Max-Heap).\n";
                }
                break;
            }
            case 2:
                tampilSemuaPaket(catalog);
                break;
            case 3: {
                int aksi = readIntInRange("1=Ubah Status, 2=Hapus Paket, 0=Batal: ", 0, 2);
                if (aksi == 1) {
                    std::string id = readNonEmptyLine("ID Paket: ");
                    std::string statusBaru = readNonEmptyLine("Status baru (Terdaftar/Dalam Antrean/Sedang Dikirim/Terkirim): ");
                    std::string err;
                    if (ubahStatusPaket(catalog, id, statusBaru, err)) {
                        std::cout << "[OK] Status diperbarui.\n";
                    } else {
                        std::cout << "[Error] " << err << "\n";
                    }
                } else if (aksi == 2) {
                    std::string id = readNonEmptyLine("ID Paket yang dihapus: ");
                    std::string err;
                    if (hapusPaket(catalog, id, err)) {
                        std::cout << "[OK] Paket dihapus dari katalog.\n";
                    } else {
                        std::cout << "[Error] " << err << "\n";
                    }
                }
                break;
            }
            case 4: {
                regularQueue.displayQueue();
                int sub = readIntInRange("1=Dispatch paket terdepan, 0=Kembali: ", 0, 1);
                if (sub == 1) {
                    Shipment keluar;
                    if (regularQueue.dequeue(keluar)) {
                        std::string err;
                        ubahStatusPaket(catalog, keluar.idPaket, "Sedang Dikirim", err);
                        networkGraph.cariRuteTerpendek(keluar.kotaAsal, keluar.kotaTujuan);
                    }
                }
                break;
            }
            case 5: {
                priorityHeap.displayHeap();
                int sub = readIntInRange("1=Dispatch paket prioritas tertinggi, 0=Kembali: ", 0, 1);
                if (sub == 1) {
                    Shipment topPaket;
                    if (priorityHeap.pop(topPaket)) {
                        std::string err;
                        ubahStatusPaket(catalog, topPaket.idPaket, "Sedang Dikirim", err);
                        networkGraph.cariRuteTerpendek(topPaket.kotaAsal, topPaket.kotaTujuan);
                    }
                }
                break;
            }
            case 6: {
                int sub = readIntInRange("1=Tampilkan Jaringan, 2=Tambah Rute, 3=Cari Rute Terpendek, 0=Kembali: ", 0, 3);
                if (sub == 1) {
                    networkGraph.tampilkanJaringan();
                } else if (sub == 2) {
                    std::string asal = readNonEmptyLine("Kota Asal: ");
                    std::string tujuan = readNonEmptyLine("Kota Tujuan: ");
                    int bobot = readIntInRange("Bobot/Jarak (>= 0): ", 0, 100000);
                    networkGraph.tambahRute(asal, tujuan, bobot);
                    std::cout << "[OK] Rute ditambahkan.\n";
                } else if (sub == 3) {
                    std::string asal = readNonEmptyLine("Kota Asal: ");
                    std::string tujuan = readNonEmptyLine("Kota Tujuan: ");
                    networkGraph.cariRuteTerpendek(asal, tujuan);
                }
                break;
            }
            case 7: {
                if (catalog.count == 0) {
                    std::cout << "Belum ada data paket untuk diurutkan.\n";
                    break;
                }
                int k = readIntInRange("Kriteria (1=Prioritas, 2=Berat, 3=ID): ", 1, 3);
                int algo = readIntInRange("Algoritma (1=Merge Sort, 2=Insertion Sort): ", 1, 2);
                bool desc = readIntInRange("Urutan (1=Descending, 0=Ascending): ", 0, 1) == 1;

                Shipment salinan[MAX_SHIPMENTS];
                for (int i = 0; i < catalog.count; ++i) {
                    salinan[i] = catalog.data[i];
                }

                KriteriaSort kriteria = static_cast<KriteriaSort>(k);
                if (algo == 1) {
                    mergeSortPaket(salinan, catalog.count, kriteria, desc);
                } else {
                    insertionSortPaket(salinan, catalog.count, kriteria, desc);
                }

                ShipmentList hasilSort;
                hasilSort.count = catalog.count;
                for (int i = 0; i < catalog.count; ++i) {
                    hasilSort.data[i] = salinan[i];
                }
                tampilSemuaPaket(hasilSort);
                break;
            }
            case 8: {
                if (catalog.count == 0) {
                    std::cout << "Belum ada data paket untuk dicari.\n";
                    break;
                }
                int mode = readIntInRange("1=Binary Search ID, 2=Linear Search Kota Tujuan, 3=Linear Search Status: ", 1, 3);
                if (mode == 1) {
                    Shipment salinan[MAX_SHIPMENTS];
                    for (int i = 0; i < catalog.count; ++i) {
                        salinan[i] = catalog.data[i];
                    }
                    sortShipmentsByIdManual(salinan, catalog.count);
                    std::string targetId = readNonEmptyLine("Masukkan ID Paket: ");
                    int idx = binarySearchByIdPaket(salinan, catalog.count, targetId);
                    if (idx != -1) {
                        std::cout << "Ditemukan: ";
                        printShipment(salinan[idx]);
                    } else {
                        std::cout << "Paket tidak ditemukan.\n";
                    }
                } else if (mode == 2) {
                    std::string kota = readNonEmptyLine("Masukkan Kota Tujuan: ");
                    Shipment hasil[MAX_SHIPMENTS];
                    int jumlah = linearSearchByKotaTujuan(catalog.data, catalog.count, kota, hasil, MAX_SHIPMENTS);
                    std::cout << "Jumlah ditemukan: " << jumlah << "\n";
                    for (int i = 0; i < jumlah; ++i) {
                        printShipment(hasil[i]);
                    }
                } else {
                    std::string status = readNonEmptyLine("Masukkan Status: ");
                    Shipment hasil[MAX_SHIPMENTS];
                    int jumlah = linearSearchByStatus(catalog.data, catalog.count, status, hasil, MAX_SHIPMENTS);
                    std::cout << "Jumlah ditemukan: " << jumlah << "\n";
                    for (int i = 0; i < jumlah; ++i) {
                        printShipment(hasil[i]);
                    }
                }
                break;
            }
            case 0:
                running = false;
                std::cout << "Keluar dari program.\n";
                break;
        }
    }

    return 0;
}