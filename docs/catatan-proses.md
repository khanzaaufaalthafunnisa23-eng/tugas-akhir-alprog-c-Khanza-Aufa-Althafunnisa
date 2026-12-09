# Catatan Proses Pengerjaan

## Entri 1 — Tahap 1: Penentuan Topik & Analisis Masalah (5 Desember 2026)
- **Pekerjaan yang dilakukan:** Memilih topik "Sistem Pengingat Perawatan Hewan Peliharaan", merumuskan masalah pengguna, menuliskan bukti *empathize*, serta menentukan atribut data dan algoritma yang paling relevan.
- **Keputusan:** Memilih **Selection Sort** berdasarkan `sisaHari` (agar jadwal terdesak berada di atas) dan **Linear Search** berdasarkan `namaHewan` (agar pencarian tetap bisa dipakai kapan saja tanpa mengubah urutan `sisaHari`).
- **Perubahan:** Menyusun dokumen `docs/usulan-masalah.md`.

## Entri 2 — Tahap 2: Perancangan & Implementasi Kode C (7 Desember 2026)
- **Pekerjaan yang dilakukan:** Membuat struktur folder repositori, mendefinisikan `struct JadwalPerawatan`, serta mengimplementasikan seluruh fungsi inti di `src/main.c`.
- **Kendala:** Terjadi masalah buffer input ketika `scanf("%d", &pilihan)` diikuti oleh `fgets()` pada fitur tambah jadwal, sehingga input `namaHewan` terlewati. Selain itu, input huruf pada menu menyebabkan perulangan tak terbatas (*infinite loop*).
- **Perubahan:** Menambahkan fungsi `bersihkanBuffer()` dan `bacaInteger()` untuk memvalidasi seluruh input angka.

Cuplikan perbaikan:
```c
// Sebelum perbaikan (rawan infinite loop jika user mengetik huruf):
scanf("%d", &pilihan);

// Sesudah perbaikan (aman terhadap input huruf & di luar rentang):
pilihan = bacaInteger("Pilih menu (0-6): ", 0, 6);