# Skenario Pengujian Sistem Distribusi Barang (C++)
**Mata Kuliah:** Struktur Data (SI23110) — Kelompok 3  
**Penanggung Jawab Modul Searching & Pengujian:** Zalzah Nawrah  
**Target File Uji:** `src/searching.h`, `src/searching.cpp`, `tests/test_searching.cpp`

---

## 1. Aturan & Lingkup Pengujian
- Pengujian mencakup tiga kategori utama: **Normal**, **Batas (Boundary)**, dan **Input Tidak Valid**.
- Seluruh algoritma pencarian (`linearSearchByKotaTujuan`, `linearSearchByStatus`, `binarySearchByIdPaket`) dan pengurutan bantu (`sortShipmentsByIdManual`) dijalankan tanpa fungsi siap pakai yang dilarang.
- Hasil tangkapan layar (*screenshot*) setiap pengujian disimpan ke folder `assets/` dan dicatat statusnya (`PASS` / `FAIL`).

---

## 2. Daftar Skenario Pengujian (12 Skenario)

| ID TC | Kategori | Fungsi / Fitur | Data / Input Uji | Ekspektasi Hasil | Status | Bukti / Catatan |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Normal | `linearSearchByKotaTujuan` | 5 data paket; `kotaTujuan = "Palopo"` | Mengembalikan jumlah `2` (`PKT001`, `PKT003`) | `[ ]` | `assets/tc01_kota_normal.png` |
| **TC-02** | Normal | `linearSearchByKotaTujuan` | 5 data paket; `kotaTujuan = "bone"` (huruf kecil semua) | Mengembalikan jumlah `2` (`PKT002`, `PKT005`, *case-insensitive*) | `[ ]` | `assets/tc02_kota_case.png` |
| **TC-03** | Normal | `linearSearchByStatus` | 5 data paket; `status = "Terkirim"` | Mengembalikan jumlah `1` (`PKT004`) | `[ ]` | `assets/tc03_status_normal.png` |
| **TC-04** | Normal | `binarySearchByIdPaket` | 5 data terurut ID (`PKT001`–`PKT005`); `targetId = "PKT003"` | Mengembalikan indeks `2` | `[ ]` | `assets/tc04_binsearch_mid.png` |
| **TC-05** | Batas | `binarySearchByIdPaket` | 5 data terurut ID; `targetId = "PKT001"` dan `"PKT005"` | Mengembalikan indeks `0` untuk `PKT001` dan `4` untuk `PKT005` | `[ ]` | `assets/tc05_binsearch_batas.png` |
| **TC-06** | Batas | `binarySearchByKotaTujuan` & `binarySearchByStatus` | Array data kosong (`n = 0`) | Mengembalikan `0` untuk linear search dan `-1` untuk binary search | `[ ]` | `assets/tc06_array_kosong.png` |
| **TC-07** | Batas | `linearSearchByKotaTujuan` & `binarySearchByIdPaket` | Kata kunci valid tetapi tidak ada di data (`"Kendari"`, `"PKT999"`) | Linear search mengembalikan `0`, binary search mengembalikan `-1` | `[ ]` | `assets/tc07_tidak_ditemukan.png` |
| **TC-08** | Batas | `binarySearchByIdPaket` | Array berisi tepat **1 elemen** (`PKT001`); cari `"PKT001"` & `"PKT002"` | Mengembalikan `0` untuk `"PKT001"` dan `-1` untuk `"PKT002"` | `[ ]` | `assets/tc08_satu_elemen.png` |
| **TC-09** | Tidak Valid | `linearSearchByKotaTujuan` | `kotaTujuan = ""` atau `"   "` (hanya spasi) | Mengembalikan `0` (tidak memproses pencarian kosong) | `[ ]` | `assets/tc09_kota_invalid.png` |
| **TC-10** | Tidak Valid | `linearSearchByStatus` | `status = ""` atau `"  "` (hanya spasi) | Mengembalikan `0` (tidak memproses status kosong) | `[ ]` | `assets/tc10_status_invalid.png` |
| **TC-11** | Tidak Valid | `binarySearchByIdPaket` | `targetId = ""` atau `n < 0` | Mengembalikan `-1` (ditolak validasi parameter) | `[ ]` | `assets/tc11_id_invalid.png` |
| **TC-12** | Tidak Valid | `binarySearchByIdPaket` | Array belum terurut (`PKT010`, `PKT002`, `PKT007`), cari `"PKT007"` | Mengembalikan `-1` sebelum diurutkan; mengembalikan indeks `1` setelah `sortShipmentsByIdManual()` | `[ ]` | `assets/tc12_belum_terurut.png` |

---

## 3. Cakupan Skenario Integrasi Sistem (Persiapan Fase 4)
Saat pengujian gabungan bersama tim di Fase 4, pastikan skenario modul *searching* juga diuji bersamaan dengan alur utama sistem:
- Pencarian paket berstatus `"Dalam Antrean"` atau `"Sedang Dikirim"` setelah operasi *enqueue* / *dequeue* (Queue) dan *push* / *pop* (Heap).
- Pencarian paket berdasarkan ID setelah proses pengurutan daftar paket oleh modul *sorting*.