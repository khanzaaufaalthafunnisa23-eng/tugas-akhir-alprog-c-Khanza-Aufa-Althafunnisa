## 4. `docs/laporan.md`

```markdown
# Laporan Akhir: Sistem Pengingat Perawatan Hewan Peliharaan

## 1. Analisis Masalah dan Bukti Empathize
Pemilik hewan peliharaan—seperti mahasiswa yang sibuk dengan jadwal perkuliahan—memiliki tanggung jawab rutin seperti vaksinasi, pemberian obat cacing, pemotongan kuku, dan *grooming*. Tanpa sistem pencatatan yang terurut berdasarkan tingkat kedekatan waktu, pemilik kerap lupa atau terlambat menangani perawatan yang mendesak.

Dari hasil pengamatan dan percakapan informal dengan seorang mahasiswa pemilik dua kucing (anonim, inisial R), catatan jadwal di ponsel sering tenggelam oleh catatan lain dan tidak memberikan tanda mana perawatan yang paling dekat. Dari kebutuhan tersebut, dirancang program terminal berbahasa C yang sederhana namun fokus pada prioritas jadwal.

## 2. Solusi dan Batasan
Program **Sistem Pengingat Perawatan Hewan Peliharaan** menyediakan fitur pencatatan jadwal, pemuatan data simulasi, pengolahan status urgensi dan prioritas, pengurutan jadwal paling mendesak, serta pencarian berdasarkan nama hewan.

**Batasan program:**
- Berbasis terminal (CLI), tanpa antarmuka grafis dan tanpa koneksi internet.
- Penyimpanan bersifat sementara di memori (maksimal 50 data) selama program berjalan.
- Penentuan waktu diwakili oleh sisa hari relatif terhadap hari ini (`-30` hingga `365` hari).

## 3. Rancangan Data dan Pembagian Fungsi
Entitas utama direpresentasikan oleh `struct JadwalPerawatan` dengan 5 atribut: `id`, `namaHewan`, `jenisHewan`, `jenisPerawatan`, dan `sisaHari`. Seluruh data disimpan dalam array `JadwalPerawatan daftar[MAX_DATA]` di dalam `main()`, lalu dikirimkan sebagai parameter ke fungsi-fungsi terpisah sesuai tanggung jawabnya:
- **Validasi & Utilitas:** `bersihkanBuffer()`, `bacaString()`, `bacaInteger()`, `dapatkanStatusUrgensi()`, `mengandungSubstringInsensitive()`.
- **Manajemen & Pengolahan Data:** `muatDataContoh()`, `tambahJadwal()`, `tampilkanJadwal()`, `tampilkanRekapPengolahan()`.
- **Algoritma Inti:** `urutkanJadwalSelectionSort()` dan `cariJadwalLinearSearch()`.

Pengolahan data bermakna dilakukan di `tampilkanRekapPengolahan()` yang mengklasifikasikan seluruh jadwal ke dalam 4 kelompok urgensi (*Terlewat*, *Hari Ini*, *Segera*, *Terjadwal/Lama*), menghitung rata-rata sisa hari, serta mengidentifikasi satu jadwal dengan tingkat prioritas tertinggi.

## 4. Penjelasan Pemilihan Algoritma Sorting dan Searching

### a. Selection Sort (Pengurutan berdasarkan `sisaHari`)
Program menggunakan **Selection Sort** secara menaik (*ascending*). Pada setiap iterasi `i`, algoritma mencari indeks dengan nilai `sisaHari` terkecil pada sisa array, lalu menukarnya ke posisi `i`.
- **Alasan pemilihan:** Implementasinya jelas, mudah ditelusuri, jumlah operasi pertukaran (*swap*) struct minimal (maksimal $n - 1$ kali), dan performanya sangat memadai untuk kapasitas data skala kecil (hingga 50 data).

### b. Linear Search (Pencarian berdasarkan `namaHewan`)
Program menggunakan **Linear Search** yang memeriksa elemen array satu per satu dari indeks `0` hingga `jumlah - 1` dengan pencocokan *substring* tidak peka huruf besar/kecil (*case-insensitive*).
- **Alasan pemilihan:** Karena data utama diurutkan berdasarkan `sisaHari` (bukan berdasarkan abjad `namaHewan`), *Binary Search* tidak dapat langsung digunakan tanpa mengurutkan ulang data berdasarkan nama terlebih dahulu. *Linear Search* memungkinkan pencarian nama hewan kapan saja secara akurat, termasuk menemukan beberapa jadwal untuk hewan dengan nama yang sama.

## 5. Keterbatasan dan Rencana Pengembangan
Saat ini data akan hilang saat program ditutup dan belum ada menu ubah/hapus jadwal. Ke depannya, program dapat dikembangkan dengan penyimpanan berkas (`.txt`/`.csv`) menggunakan `FILE *` serta fitur pembaruan status saat perawatan telah selesai dilakukan.