#include "../src/searching.h"
#include <cassert>
#include <iostream>

int main() {
    // Data uji sudah terurut menaik berdasarkan idPaket untuk Binary Search
    Shipment dataSorted[5] = {
        {"PKT001", "Alat Kesehatan", 2.5, "Makassar", "Palopo", 3, "Dalam Antrean"},
        {"PKT002", "Suku Cadang",    4.0, "Makassar", "Bone",   2, "Sedang Dikirim"},
        {"PKT003", "Dokumen",        0.5, "Makassar", "Palopo", 1, "Terdaftar"},
        {"PKT004", "Elektronik",     1.8, "Makassar", "Parepare", 2, "Terkirim"},
        {"PKT005", "Obat-obatan",    1.2, "Makassar", "Bone",   3, "Dalam Antrean"}
    };
    const int n = 5;
    Shipment hasil[10];

    // 1. Normal: Linear search by kotaTujuan (multiple matches)
    int jumlahPalopo = linearSearchByKotaTujuan(dataSorted, n, "Palopo", hasil, 10);
    assert(jumlahPalopo == 2);
    assert(hasil[0].idPaket == "PKT001" && hasil[1].idPaket == "PKT003");

    // 2. Normal: Linear search by kotaTujuan (case-insensitive)
    int jumlahBoneLower = linearSearchByKotaTujuan(dataSorted, n, "bone", hasil, 10);
    assert(jumlahBoneLower == 2);

    // 3. Normal: Linear search by status
    int jumlahTerkirim = linearSearchByStatus(dataSorted, n, "Terkirim", hasil, 10);
    assert(jumlahTerkirim == 1);
    assert(hasil[0].idPaket == "PKT004");

    // 4. Normal: Binary search by idPaket (elemen tengah)
    assert(binarySearchByIdPaket(dataSorted, n, "PKT003") == 2);

    // 5. Batas: Binary search elemen pertama dan terakhir
    assert(binarySearchByIdPaket(dataSorted, n, "PKT001") == 0);
    assert(binarySearchByIdPaket(dataSorted, n, "PKT005") == 4);

    // 6. Batas: Array kosong (n = 0)
    assert(linearSearchByKotaTujuan(dataSorted, 0, "Palopo", hasil, 10) == 0);
    assert(linearSearchByStatus(dataSorted, 0, "Terdaftar", hasil, 10) == 0);
    assert(binarySearchByIdPaket(dataSorted, 0, "PKT001") == -1);

    // 7. Batas: Keyword valid tetapi tidak ada yang cocok
    assert(linearSearchByKotaTujuan(dataSorted, n, "Kendari", hasil, 10) == 0);
    assert(linearSearchByStatus(dataSorted, n, "Dibatalkan", hasil, 10) == 0);
    assert(binarySearchByIdPaket(dataSorted, n, "PKT999") == -1);

    // 8. Tidak valid: Keyword kosong / spasi
    assert(linearSearchByKotaTujuan(dataSorted, n, "", hasil, 10) == 0);
    assert(linearSearchByKotaTujuan(dataSorted, n, "   ", hasil, 10) == 0);
    assert(linearSearchByStatus(dataSorted, n, "", hasil, 10) == 0);
    assert(binarySearchByIdPaket(dataSorted, n, "") == -1);
    assert(binarySearchByIdPaket(dataSorted, n, "  ") == -1);

    // 9. Tidak valid: n negatif
    assert(linearSearchByKotaTujuan(dataSorted, -1, "Palopo", hasil, 10) == -1);
    assert(linearSearchByStatus(dataSorted, -1, "Terdaftar", hasil, 10) == -1);

    // 10. Tidak valid: Array belum terurut untuk binary search, lalu diurutkan manual
    Shipment dataUnsorted[3] = {
        {"PKT010", "Paket C", 1.0, "Makassar", "Palopo", 1, "Terdaftar"},
        {"PKT002", "Paket A", 2.0, "Makassar", "Bone",   2, "Dalam Antrean"},
        {"PKT007", "Paket B", 1.5, "Makassar", "Parepare", 3, "Sedang Dikirim"}
    };
    assert(binarySearchByIdPaket(dataUnsorted, 3, "PKT007") == -1);

    sortShipmentsByIdManual(dataUnsorted, 3);
    assert(binarySearchByIdPaket(dataUnsorted, 3, "PKT007") == 1);

    std::cout << "Semua pengujian modul searching dengan struct Shipment berhasil (PASS).\n";
    return 0;
}