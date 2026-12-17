#ifndef SEARCHING_H
#define SEARCHING_H

#include "shipment.h"
#include <string>

// Mengurutkan array Shipment secara menaik (ascending) berdasarkan idPaket
// menggunakan algoritma manual (Insertion Sort) tanpa std::sort.
// Wajib dipanggil sebelum binarySearchByIdPaket jika array belum terurut.
void sortShipmentsByIdManual(Shipment data[], int n);

// Mengecek apakah array Shipment sudah terurut menaik berdasarkan idPaket.
bool isSortedByIdPaket(const Shipment data[], int n);

// Linear Search berdasarkan kotaTujuan (case-insensitive).
// Menulis hasil yang cocok ke outResults dan mengembalikan jumlah data yang ditemukan.
// Mengembalikan -1 jika input tidak valid (n < 0 atau data == nullptr saat n > 0).
int linearSearchByKotaTujuan(const Shipment data[], int n, const std::string& kotaTujuan,
                             Shipment outResults[], int maxResults);

// Linear Search berdasarkan status (case-insensitive).
// Menulis hasil yang cocok ke outResults dan mengembalikan jumlah data yang ditemukan.
// Mengembalikan -1 jika input tidak valid (n < 0 atau data == nullptr saat n > 0).
int linearSearchByStatus(const Shipment data[], int n, const std::string& status,
                           Shipment outResults[], int maxResults);

// Binary Search berdasarkan idPaket pada array yang sudah terurut menaik.
// Mengembalikan indeks elemen yang cocok (0..n-1), atau -1 jika tidak ditemukan
// atau jika input tidak valid / array belum terurut.
int binarySearchByIdPaket(const Shipment data[], int n, const std::string& targetId);

#endif // SEARCHING_H