#include "sorting.h"
#include <iostream>
#include <iomanip>

// ============================================================================
// BAGIAN 1: VALIDASI & CRUD DATA PAKET (SHIPMENT)
// ============================================================================

// Mengecek apakah status sesuai aturan di shipment.h
bool isValidStatus(const std::string& status) {
    return status == "Terdaftar" ||
           status == "Dalam Antrean" ||
           status == "Sedang Dikirim" ||
           status == "Terkirim";
}

// Mencari posisi indeks paket berdasarkan idPaket (-1 jika tidak ditemukan)
int cariIndeksPaket(const ShipmentList& list, const std::string& idPaket) {
    for (int i = 0; i < list.count; ++i) {
        if (list.data[i].idPaket == idPaket) {
            return i;
        }
    }
    return -1;
}

// Validasi field paket sebelum disimpan atau diubah
static bool validasiDataPaket(const Shipment& s, std::string& pesanError) {
    if (s.idPaket.empty()) {
        pesanError = "ID Paket tidak boleh kosong.";
        return false;
    }
    if (s.namaBarang.empty()) {
        pesanError = "Nama barang tidak boleh kosong.";
        return false;
    }
    if (s.beratKg <= 0.0) {
        pesanError = "Berat paket harus lebih besar dari 0 kg.";
        return false;
    }
    if (s.kotaAsal.empty() || s.kotaTujuan.empty()) {
        pesanError = "Kota asal dan kota tujuan tidak boleh kosong.";
        return false;
    }
    if (s.kotaAsal == s.kotaTujuan) {
        pesanError = "Kota asal dan kota tujuan tidak boleh sama.";
        return false;
    }
    if (s.prioritas < 1 || s.prioritas > 3) {
        pesanError = "Prioritas harus bernilai 1 (Reguler), 2 (Cepat), atau 3 (Darurat).";
        return false;
    }
    if (!isValidStatus(s.status)) {
        pesanError = "Status tidak valid (gunakan: Terdaftar / Dalam Antrean / Sedang Dikirim / Terkirim).";
        return false;
    }
    return true;
}

// CREATE: Menambahkan paket baru ke array utama
bool tambahPaket(ShipmentList& list, const Shipment& paketBaru, std::string& pesanError) {
    if (list.count >= MAX_SHIPMENTS) {
        pesanError = "Kapasitas penyimpanan paket penuh.";
        return false;
    }

    // Set status default jika dikosongkan pemanggil
    Shipment paket = paketBaru;
    if (paket.status.empty()) {
        paket.status = "Terdaftar";
    }

    if (!validasiDataPaket(paket, pesanError)) {
        return false;
    }

    // Tolak jika ID Paket sudah ada (tidak boleh duplikat)
    if (cariIndeksPaket(list, paket.idPaket) != -1) {
        pesanError = "ID Paket '" + paket.idPaket + "' sudah terdaftar (duplikat).";
        return false;
    }

    list.data[list.count] = paket;
    list.count++;
    return true;
}

// UPDATE: Mengubah data paket berdasarkan idPaket
bool ubahPaket(ShipmentList& list, const std::string& idPaket, const Shipment& dataUpdate, std::string& pesanError) {
    int idx = cariIndeksPaket(list, idPaket);
    if (idx == -1) {
        pesanError = "Paket dengan ID '" + idPaket + "' tidak ditemukan.";
        return false;
    }

    // Pastikan ID tetap menggunakan ID asli
    Shipment paketRevisi = dataUpdate;
    paketRevisi.idPaket = idPaket;

    if (!validasiDataPaket(paketRevisi, pesanError)) {
        return false;
    }

    list.data[idx] = paketRevisi;
    return true;
}

// UPDATE STATUS: Mengubah status perjalanan paket saja
bool ubahStatusPaket(ShipmentList& list, const std::string& idPaket, const std::string& statusBaru, std::string& pesanError) {
    int idx = cariIndeksPaket(list, idPaket);
    if (idx == -1) {
        pesanError = "Paket dengan ID '" + idPaket + "' tidak ditemukan.";
        return false;
    }
    if (!isValidStatus(statusBaru)) {
        pesanError = "Status baru tidak valid.";
        return false;
    }

    list.data[idx].status = statusBaru;
    return true;
}

// DELETE: Menghapus paket dari array dan menggeser elemen setelahnya
bool hapusPaket(ShipmentList& list, const std::string& idPaket, std::string& pesanError) {
    int idx = cariIndeksPaket(list, idPaket);
    if (idx == -1) {
        pesanError = "Paket dengan ID '" + idPaket + "' tidak ditemukan.";
        return false;
    }

    for (int i = idx; i < list.count - 1; ++i) {
        list.data[i] = list.data[i + 1];
    }
    list.count--;
    return true;
}

// READ: Menampilkan seluruh daftar paket dalam bentuk tabel rapi
void tampilSemuaPaket(const ShipmentList& list) {
    if (list.count == 0) {
        std::cout << "Belum ada data paket yang tersimpan.\n";
        return;
    }

    std::cout << "\n========================================================================================================\n";
    std::cout << std::left
              << std::setw(10) << "ID Paket"
              << std::setw(22) << "Nama Barang"
              << std::setw(11) << "Berat(kg)"
              << std::setw(16) << "Kota Asal"
              << std::setw(16) << "Kota Tujuan"
              << std::setw(11) << "Prioritas"
              << std::setw(16) << "Status" << "\n";
    std::cout << "========================================================================================================\n";

    for (int i = 0; i < list.count; ++i) {
        const Shipment& s = list.data[i];
        std::cout << std::left
                  << std::setw(10) << s.idPaket
                  << std::setw(22) << s.namaBarang
                  << std::setw(11) << std::fixed << std::setprecision(2) << s.beratKg
                  << std::setw(16) << s.kotaAsal
                  << std::setw(16) << s.kotaTujuan
                  << std::setw(11) << s.prioritas
                  << std::setw(16) << s.status << "\n";
    }
    std::cout << "========================================================================================================\n";
}

// ============================================================================
// BAGIAN 2: ALGORITMA SORTING MANUAL (MERGE SORT & INSERTION SORT)
// ============================================================================

// Helper pembanding dua objek Shipment sesuai kriteria dan arah (ASC / DESC)
static bool harusMendahului(const Shipment& a, const Shipment& b, KriteriaSort kriteria, bool descending) {
    if (kriteria == SORT_BY_PRIORITAS) {
        if (a.prioritas != b.prioritas) {
            return descending ? (a.prioritas > b.prioritas) : (a.prioritas < b.prioritas);
        }
        // Tie-breaker: jika prioritas sama, urutkan berdasarkan ID menaik
        return a.idPaket < b.idPaket;
    }
    if (kriteria == SORT_BY_BERAT) {
        if (a.beratKg != b.beratKg) {
            return descending ? (a.beratKg > b.beratKg) : (a.beratKg < b.beratKg);
        }
        return a.idPaket < b.idPaket;
    }
    // Default: SORT_BY_ID
    return descending ? (a.idPaket > b.idPaket) : (a.idPaket < b.idPaket);
}

// Menggabungkan dua sub-array terurut pada Merge Sort
static void mergeArray(Shipment data[], int left, int mid, int right, KriteriaSort kriteria, bool descending) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Alokasi array sementara secara manual
    Shipment* kiri = new Shipment[n1];
    Shipment* kanan = new Shipment[n2];

    for (int i = 0; i < n1; ++i) {
        kiri[i] = data[left + i];
    }
    for (int j = 0; j < n2; ++j) {
        kanan[j] = data[mid + 1 + j];
    }

    int i = 0;     // Indeks subarray kiri
    int j = 0;     // Indeks subarray kanan
    int k = left;  // Indeks array hasil gabungan

    while (i < n1 && j < n2) {
        if (harusMendahului(kiri[i], kanan[j], kriteria, descending)) {
            data[k++] = kiri[i++];
        } else {
            data[k++] = kanan[j++];
        }
    }

    // Salin sisa elemen jika masih ada
    while (i < n1) {
        data[k++] = kiri[i++];
    }
    while (j < n2) {
        data[k++] = kanan[j++];
    }

    delete[] kiri;
    delete[] kanan;
}

// Fungsi rekursif Merge Sort (Divide & Conquer)
static void mergeSortRekursif(Shipment data[], int left, int right, KriteriaSort kriteria, bool descending) {
    if (left >= right) {
        return; // Basis rekursi: sisa 1 elemen
    }

    int mid = left + (right - left) / 2;
    mergeSortRekursif(data, left, mid, kriteria, descending);
    mergeSortRekursif(data, mid + 1, right, kriteria, descending);
    mergeArray(data, left, mid, right, kriteria, descending);
}

// Merge Sort Utama — Kompleksitas Waktu: O(N log N), Ruang: O(N)
void mergeSortPaket(Shipment data[], int jumlah, KriteriaSort kriteria, bool descending) {
    if (jumlah <= 1) {
        return;
    }
    mergeSortRekursif(data, 0, jumlah - 1, kriteria, descending);
}

// Insertion Sort Pembanding — Kompleksitas Waktu: O(N) terbaik / O(N^2) terburuk, Ruang: O(1)
void insertionSortPaket(Shipment data[], int jumlah, KriteriaSort kriteria, bool descending) {
    for (int i = 1; i < jumlah; ++i) {
        Shipment key = data[i];
        int j = i - 1;

        // Geser elemen yang posisinya seharusnya setelah 'key'
        while (j >= 0 && harusMendahului(key, data[j], kriteria, descending)) {
            data[j + 1] = data[j];
            --j;
        }
        data[j + 1] = key;
    }
}