# Sistem Distribusi Barang (C++) — Kelompok 3

Aplikasi Command Line Interface (CLI) berbasis **C++** untuk mengelola proses distribusi barang, mulai dari registrasi paket, penjadwalan antrean pengiriman reguler (FIFO), prioritas paket mendesak, pemetaan rute terpendek antar lokasi, hingga pencarian dan pengurutan data paket.

Proyek ini disusun untuk memenuhi **Ujian Akhir Semester (UAS) Berbasis Proyek** mata kuliah **Struktur Data (SI23110)**, Semester III (4 SKS), Program Studi **S1 Sistem Informasi**, Fakultas Ilmu Komputer, **Universitas Mega Buana Palopo**.

---

## Identitas Kelompok
- **Nama Kelompok:** Kelompok 03
- **Topik Proyek:** Sistem Distribusi Barang
- **Bahasa Pemrograman:** C++
- **Repository GitHub:** `uas-struktur-data-kelompok-03`
- **Media Pengumpulan:** LMS Edlink

---

## Daftar Anggota & Pembagian Kontribusi

| No | Nama Anggota | Modul Kode C++ Utama | Kontribusi Tambahan |
| :- | :--- | :--- | :--- |
| 1 | **Desriani Tandisau** | `src/graph.h`, `src/graph.cpp` | Implementasi `Graph` berbobot, algoritma rute terpendek (Dijkstra), dan data rute awal (`data/`). |
| 2 | **Marwa Akhiratul** | `src/heap.h`, `src/heap.cpp` | Implementasi `Max-Heap` untuk paket prioritas serta analisis kompleksitas Big-O `Heap` pada laporan. |
| 3 | **Najla Salsabila Ridwan** | `src/queue.h`, `src/queue.cpp`, `src/main.cpp` | Implementasi `Circular Queue` FIFO, integrasi menu CLI utama, pengelolaan repo GitHub, dan `README.md`. |
| 4 | **Silvi Vatasya** | `src/shipment.h`, `src/sorting.h`, `src/sorting.cpp` | Kontrak data `Shipment`, operasi CRUD & validasi data paket, `Merge Sort`, dan pembanding `Insertion Sort`. |
| 5 | **Zalzha Nawrah** | `src/searching.h`, `src/searching.cpp`, `tests/` | Implementasi `Linear Search`, `Binary Search`, serta penyusunan dan eksekusi minimal 10 skenario pengujian. |

---

## Daftar Fitur Aplikasi
1. **Manajemen Data Paket (CRUD & Validasi):**
   - Menambahkan data paket baru (`idPaket`, `namaBarang`, `beratKg`, `kotaAsal`, `kotaTujuan`, `prioritas`, `status`).
   - Menampilkan, mengubah detail/status, dan menghapus data paket.
   - Validasi input (menolak ID kosong/duplikat, berat $\le 0$, dan kota tujuan tidak valid).
2. **Antrean Pengiriman Reguler (`Queue` FIFO):**
   - Memasukkan paket reguler ke antrean *loading dock* (`enqueue`).
   - Memproses paket terdepan sesuai urutan kedatangan (`dequeue`).
   - Melihat paket terdepan (`peek`) dan menampilkan seluruh isi antrean.
3. **Penjadwalan Paket Prioritas (`Max-Heap`):**
   - Menambahkan paket cepat/darurat ke dalam `Heap` (`push` dengan `heapifyUp`).
   - Memproses paket dengan tingkat urgensi tertinggi terlebih dahulu (`pop` dengan `heapifyDown`).
4. **Pemetaan Jaringan & Rute Terpendek (`Graph`):**
   - Menambah simpul lokasi (gudang pusat, hub, kota tujuan) dan rute berbobot (jarak/biaya).
   - Menghitung rute distribusi terpendek antar kota menggunakan algoritma **Dijkstra**.
5. **Pencarian & Pengurutan Data (`Searching` & `Sorting`):**
   - **Searching:** Melacak paket berdasarkan ID (`Binary Search`) maupun berdasarkan kota tujuan/status (`Linear Search`).
   - **Sorting:** Mengurutkan daftar paket berdasarkan prioritas, berat, atau ID menggunakan `Merge Sort` (dengan `Insertion Sort` sebagai algoritma pembanding).

---

## Struktur Data & Algoritma yang Digunakan
Seluruh struktur data inti dan algoritma pencarian/pengurutan diimplementasikan **secara mandiri (manual)** tanpa menggunakan container/fungsi siap pakai seperti `std::queue`, `std::priority_queue`, atau `std::sort`.

- **Struktur Data Linear:** `Array` (penyimpanan data paket) & `Circular Queue` (antrean FIFO) — waktu `enqueue`/`dequeue` $O(1)$, ruang $O(N)$.
- **Struktur Data Non-Linear:**
  - `Max-Heap` berbasis array — waktu `push`/`pop` $O(\log N)$, `peek` $O(1)$, ruang $O(N)$.
  - `Graph` berbobot (*adjacency list*) dengan algoritma Dijkstra — waktu $O(V^2)$ / $O((V + E)\log V)$, ruang $O(V + E)$.
- **Algoritma Searching:**
  - `Linear Search` — waktu $O(N)$, ruang $O(1)$.
  - `Binary Search` — waktu $O(\log N)$, ruang $O(1)$.
- **Algoritma Sorting:**
  - `Merge Sort` — waktu $O(N \log N)$ pada semua kasus, ruang $O(N)$.
  - `Insertion Sort` (pembanding) — waktu terbaik $O(N)$, rata-rata/terburuk $O(N^2)$, ruang $O(1)$.

---

## Struktur Folder Repository
```text
uas-struktur-data-kelompok-03/
├── assets/                   # Dokumentasi tangkapan layar hasil pengujian
├── data/
│   ├── .gitkeep
│   └── rute_awal.txt         # Data awal jaringan lokasi & bobot rute searah
├── docs/                     # Laporan proyek PDF & bahan presentasi
├── include/                  # Direktori header tambahan (jika digunakan)
├── src/
│   ├── main.cpp              # Menu CLI utama & integrasi seluruh modul
│   ├── shipment.h            # Kontrak struct Shipment, ShipmentList & deklarasi CRUD
│   ├── queue.h
│   ├── queue.cpp
│   ├── heap.h
│   ├── heap.cpp
│   ├── graph.h
│   ├── graph.cpp
│   ├── sorting.h
│   ├── sorting.cpp
│   ├── searching.h
│   └── searching.cpp
├── tests/
│   ├── skenario_pengujian.md
│   └── test_searching.cpp
├── .gitignore
└── README.md
```

---

## Persyaratan Perangkat Lunak
- **Compiler C++:** `g++` (MinGW / GCC) yang mendukung standar **C++11** atau lebih baru (disarankan C++17).
- **Version Control:** Git.
- **Editor (Opsional):** Visual Studio Code atau Code::Blocks.

---

## Petunjuk Kompilasi dan Menjalankan Program

1. **Clone repository:**
   ```bash
   git clone https://github.com/najlaa-sr/uas-struktur-data-kelompok-03.git
   cd uas-struktur-data-kelompok-03
   ```

2. **Kompilasi seluruh source code:**
   - **Windows (PowerShell / CMD dengan MinGW):**
     ```bash
     g++ -std=c++17 src/*.cpp -o distribusi.exe
     ```
   - **Linux / macOS / Git Bash:**
     ```bash
     g++ -std=c++17 src/*.cpp -o distribusi
     ```

3. **Jalankan aplikasi:**
   - **Windows:** `.\distribusi.exe`
   - **Linux / macOS / Git Bash:** `./distribusi`

*(Catatan: pastikan seluruh file `.cpp` dari setiap anggota sudah terintegrasi di folder `src/` sebelum melakukan kompilasi.)*

---

## Dokumentasi Tampilan Aplikasi & Pengujian
- Rekap lengkap 15 skenario uji (TC-01 s.d. TC-15): [`tests/skenario_pengujian.md`](tests/skenario_pengujian.md)
- Tangkapan layar eksekusi disimpan di folder `assets/` (tambahkan file PNG hasil uji ke `assets/` sebelum *push* final).
---

## Tautan Laporan & Bahan Presentasi
- **Laporan Proyek (PDF):** `docs/Laporan_Proyek.pdf` *(draf lengkap tersedia di `docs/Laporan_Proyek_Draft.md`)*
- **Bahan Presentasi (PPTX/PDF):** `docs/Presentasi_Proyek.pdf` *(kerangka 12 slide tersedia di `docs/Presentasi_Proyek_Outline.md`)*

---

## Transparansi & Integritas Akademik
Proyek ini dikerjakan secara mandiri oleh anggota **Kelompok 3** dengan menjunjung tinggi integritas akademik. Setiap referensi eksternal, sumber belajar, maupun alat bantu AI generatif yang digunakan selama pengembangan akan dicantumkan secara transparan pada bagian **Lampiran** di dalam `docs/Laporan_Proyek.pdf`.