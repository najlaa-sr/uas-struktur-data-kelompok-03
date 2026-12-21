# Skenario Pengujian — Sistem Distribusi Barang (Kelompok 3)

Repository: `najlaa-sr/uas-struktur-data-kelompok-03`  
Tanggal Pembaruan: 20 Desember 2026  
Executable Uji: `distribusi.exe` (C++17, dikompilasi dari `src/*.cpp`)

## Ringkasan Status
- **Terbukti Lulus (berdasarkan bukti output/tangkapan layar):** TC-01, TC-04, TC-05, TC-06, TC-07, TC-08, TC-09 (sebagian: Merge Sort descending).
- **Perlu Verifikasi / Uji Ulang di Sesi Penuh:** TC-02, TC-03, TC-10 (serta opsi lain pada TC-07 dan TC-08).

## Tabel Skenario Pengujian

| ID | Modul / Fitur | Skenario / Input Uji | Hasil yang Diharapkan | Hasil Teramati | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| TC-01 | CRUD & Routing Antrean | Tambah paket valid (`PKT001` P1, `PKT002` P2, `PKT003` P3, `PKT004` P2) | Tersimpan di katalog; P1 masuk Queue, P2–P3 masuk Max-Heap | Paket tampil di katalog dan terdistribusi ke Queue/Heap | Lulus |
| TC-02 | Validasi Input Negatif | Input ID duplikat, berat `<= 0`, atau pilihan menu di luar `0-8` | Ditolak dengan pesan validasi/error tanpa *crash* | Belum dilampirkan pada sesi ini | Perlu Uji |
| TC-03 | CRUD Ubah / Hapus | Ubah status atau hapus paket berdasarkan ID (ada & tidak ada) | Status berubah / terhapus; ID tidak ada beri pesan error | Belum dilampirkan pada sesi ini | Perlu Uji |
| TC-04 | Queue FIFO (Menu 4) | Tampilkan antrean & *dispatch* `PKT001` (`Palapo -> Makassar`) | Keluar sesuai urutan FIFO; status katalog jadi `Sedang Dikirim` | `PKT001` ter-*dispatch*; rute `Palapo -> Makassar` dilaporkan tidak ada di graf | Lulus (Integrasi) |
| TC-05 | Max-Heap (Menu 5) | *Dispatch* prioritas tertinggi (`PKT003` P3, `PKT002` P2, `PKT004` P2) | Prioritas tertinggi keluar lebih dulu; `PKT004` pakai rute graf | `PKT003`, `PKT002`, dan `PKT004` ter-*dispatch*; `Gudang_Pusat -> Hub_Pelabuhan` bobot `27` | Lulus |
| TC-06 | Graph Muat File (Menu 6.1) | Muat `data/rute_awal.txt` lalu tampilkan jaringan | 5 lokasi & rute searah tampil sesuai file | `Gudang_Pusat`, `Cabang_Timur`, `Cabang_Utara`, `Agen_Selatan`, `Hub_Pelabuhan` tampil | Lulus |
| TC-07 | Graph Dijkstra (Menu 5/6.3) | Cari/dispatch rute `Gudang_Pusat -> Hub_Pelabuhan` | Jalur terpendek & total bobot akurat | `Gudang_Pusat -> Cabang_Utara -> Hub_Pelabuhan` (Total bobot: `27`) | Lulus |
| TC-08 | Graph Kasus Negatif | Dispatch/cari rute `Baubau -> Kendari` atau arah balik `Hub_Pelabuhan -> Gudang_Pusat` | Pesan lokasi tidak ditemukan / tidak ada jalur tanpa *crash* | `Rute Baubau -> Kendari: Lokasi asal atau tujuan tidak ditemukan.` | Lulus |
| TC-09 | Sorting (Menu 7) | *Merge Sort* descending berdasarkan prioritas; bandingkan *Insertion Sort* | Urutan sesuai kriteria; pembanding *Insertion Sort* teruji | *Merge Sort* descending menghasilkan `PKT002` (3), `PKT001` (2), `PKT003` (1) | Lulus (Sebagian) |
| TC-10 | Searching (Menu 8) | Linear Search kota (`Makassar`), Linear Search status, Binary Search ID | Hasil sesuai kriteria & *case-insensitive* | Linear Search `Makassar` menemukan `1` data (`PKT001`, status `Sedang Dikirim`) | Lulus (Sebagian) |

## Catatan Teknis & Tindak Lanjut
1. **Sinkronisasi Status Saat Dispatch:** Pada TC-04 dan TC-05, `dequeue`/`pop` otomatis mengubah status katalog menjadi `Sedang Dikirim` (terkonfirmasi pada `PKT001` di TC-10)[cite: 1, 2].
2. **Data Graf vs Kota Paket:** Kota di luar `data/rute_awal.txt` (seperti `Palapo`, `Makassar`, `Baubau`, `Kendari`) memang memicu pesan lokasi tidak ditemukan kecuali ditambahkan lewat menu `6` opsi `2`.
3. **Kelengkapan Bukti:** Tambahkan *screenshot* untuk TC-02, TC-03, *Insertion Sort* pada TC-09, serta *Binary Search* ID & *Linear Search* status pada TC-10 ke folder `assets/`.