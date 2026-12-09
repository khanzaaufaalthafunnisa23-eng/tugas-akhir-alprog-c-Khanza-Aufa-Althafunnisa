# tugas-akhir-alprog-c-Khanza-Aufa-Althafunnisa
Tugas Akhir Algoritma dan Pemrograman C - Sistem Pengingat Perawatan Hewan Peliharaan

# Sistem Pengingat Perawatan Hewan Peliharaan

- **Nama:** Khanza Aufa Althafunnisa
- **Kelas:** MKB - 1B
- **Mata Kuliah:** Algoritma dan Pemrograman 

## Ringkasan Proyek

### Masalah dan Calon Pengguna
Banyak pemilik hewan peliharaan—seperti mahasiswa atau pekerja yang memelihara kucing, anjing, maupun kelinci—sering melewatkan jadwal perawatan berkala (vaksinasi, obat cacing, *grooming*, atau potong kuku). Selama ini, jadwal hanya diingat secara manual atau dicatat acak di catatan ponsel tanpa urutan prioritas, sehingga perawatan yang sudah dekat atau terlewat sering tidak disadari.

### Solusi
Program berbasis terminal berbahasa C ini membantu mencatat jadwal perawatan hewan peliharaan secara terstruktur, menghitung status urgensi secara otomatis, menampilkan rekap prioritas perawatan, mengurutkan jadwal dari yang paling mendesak, serta mencari jadwal berdasarkan nama hewan.

### Batasan Program
- Data disimpan sementara di memori (*array of struct*) selama program berjalan dan belum menggunakan basis data eksternal.
- Tidak memiliki antarmuka grafis (GUI), koneksi internet, maupun notifikasi *push* otomatis ke ponsel.
- Pengingat menggunakan satuan sisa hari relatif terhadap hari ini (negatif = terlewat, 0 = hari ini, positif = hari mendatang).

## Daftar Fitur dan Pemetaan Konsep

| Fitur | Konsep Bahasa C | Lokasi & Nama Fungsi (`src/main.c`) |
| :--- | :--- | :--- |
| Penyimpanan data jadwal | `Array of Struct` (kapasitas 50 data) | `typedef struct JadwalPerawatan`, array `daftar[MAX_DATA]` di `main()` |
| Muat 5 data contoh simulasi | Fungsi, perulangan, pointer | `muatDataContoh()` |
| Tambah jadwal baru + validasi | Fungsi, input-output, percabangan | `tambahJadwal()`, `bacaString()`, `bacaInteger()` |
| Tampilkan semua jadwal | Fungsi, perulangan, tabel format | `tampilkanJadwal()`, `dapatkanStatusUrgensi()` |
| Rekap & analisis prioritas | Pengolahan data bermakna (statistik & min) | `tampilkanRekapPengolahan()` |
| Urutkan jadwal paling mendesak | **Selection Sort** (implementasi mandiri) | `urutkanJadwalSelectionSort()` |
| Cari jadwal berdasarkan nama | **Linear Search** *case-insensitive* (mandiri) | `cariJadwalLinearSearch()`, `mengandungSubstringInsensitive()` |
| Menu berulang | `do-while` & `switch-case` | `tampilkanMenu()`, `main()` |

## Lingkungan Pengujian & Cara Menjalankan

- **Compiler / Lingkungan:** GCC pada GitHub Codespaces (Linux) / VS Code
- **Perintah Kompilasi:**
  ```bash
  gcc src/main.c -o program

- [Folder Google Drive Dokumentasi & Demo Program](https://drive.google.com/drive/folders/110ya2lYJKbzy1NB2hZeVXcnG0K4TZ_Hy)
