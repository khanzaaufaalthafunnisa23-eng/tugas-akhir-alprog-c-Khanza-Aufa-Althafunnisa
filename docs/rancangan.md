# Rancangan dan Progres Program

## 1. Rancangan Struktur Data (`struct`)
Program menggunakan satu tipe data bentukan `JadwalPerawatan` yang disimpan dalam array berukuran `MAX_DATA` (50):

```c
typedef struct {
    int id;                  // Nomor unik jadwal (otomatis)
    char namaHewan[50];      // Nama hewan peliharaan
    char jenisHewan[30];     // Jenis hewan (Kucing, Anjing, Kelinci, dll.)
    char jenisPerawatan[40]; // Jenis perawatan (Vaksin, Grooming, dll.)
    int sisaHari;            // < 0: terlewat, 0: hari ini, > 0: hari mendatang
} JadwalPerawatan; 


## pseudocode utama
MULAI
  Inisialisasi array daftar[50], jumlahData = 0, nextId = 1
  ULANGI
    Tampilkan menu utama (0-6)
    Baca pilihan dengan validasi rentang 0..6
    PILIH pilihan:
      1: Panggil muatDataContoh()
      2: Panggil tambahJadwal()
      3: Panggil tampilkanJadwal()
      4: Panggil tampilkanRekapPengolahan()
      5: Panggil urutkanJadwalSelectionSort()
      6: Panggil cariJadwalLinearSearch()
      0: Tampilkan pesan keluar
  SELAMA pilihan != 0
SELESAI