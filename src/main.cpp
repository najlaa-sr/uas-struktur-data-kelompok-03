#include <iostream>
#include "sorting.h"

int main() {
    ShipmentList daftar;
    std::string err;

    tambahPaket(daftar, {"PKT002", "Obat Darurat", 2.5, "Makassar", "Parepare", 3, "Terdaftar"}, err);
    tambahPaket(daftar, {"PKT001", "Buku Kuliah", 5.0, "Makassar", "Bone", 1, "Terdaftar"}, err);
    tambahPaket(daftar, {"PKT003", "Suku Cadang", 12.0, "Makassar", "Palopo", 2, "Terdaftar"}, err);

    // Contoh penolakan duplikat
    if (!tambahPaket(daftar, {"PKT001", "Duplikat", 1.0, "Makassar", "Gowa", 1, "Terdaftar"}, err)) {
        std::cout << "Validasi berhasil menolak: " << err << "\n";
    }

    // Urutkan berdasarkan prioritas tertinggi ke terendah (descending = true)
    mergeSortPaket(daftar.data, daftar.count, SORT_BY_PRIORITAS, true);
    tampilSemuaPaket(daftar);

    // Urutkan berdasarkan ID menaik (descending = false) — berguna sebelum Binary Search!
    insertionSortPaket(daftar.data, daftar.count, SORT_BY_ID, false);
    tampilSemuaPaket(daftar);

    return 0;
}