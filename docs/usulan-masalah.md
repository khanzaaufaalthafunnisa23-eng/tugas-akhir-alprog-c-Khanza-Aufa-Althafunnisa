## 2. `docs/usulan-masalah.md`

```markdown
# Usulan Masalah: Sistem Pengingat Perawatan Hewan Peliharaan

## 1. Konteks dan Calon Pengguna
Masalah ini terjadi dalam aktivitas sehari-hari pemilik hewan peliharaan rumahan, khususnya mahasiswa atau pekerja muda yang memelihara satu hingga beberapa hewan (seperti kucing, anjing, atau kelinci). Mereka memiliki rutinitas kuliah atau kerja yang padat sehingga membutuhkan alat bantu sederhana untuk memantau jadwal perawatan hewan.

## 2. Masalah dan Cara Penanganan Saat Ini
Setiap hewan peliharaan memiliki jadwal perawatan berkala yang berbeda-beda, seperti pemberian obat cacing, vaksinasi tahunan, *grooming*, vitamin bulu, hingga potong kuku. Selama ini, pemilik biasanya hanya mengandalkan ingatan atau menuliskannya di aplikasi catatan ponsel secara acak. Akibatnya, saat jadwal menumpuk, pemilik kesulitan mengetahui perawatan mana yang paling mendesak atau bahkan baru sadar setelah jadwal terlewat.

## 3. Bukti Tahap Empathize
Berdasarkan pengamatan langsung dan obrolan singkat dengan salah satu teman mahasiswa pemilik dua ekor kucing (anonim, inisial R), ia pernah terlambat memberikan obat cacing hampir dua minggu karena catatannya tertumpuk pesan lain dan tidak terurut berdasarkan waktu terdekat. Ia menyampaikan bahwa daftar singkat yang langsung menandai mana jadwal yang "mendesak" dan bisa dicari berdasarkan nama hewan sudah sangat membantu.

## 4. Solusi dan Manfaat
Program berbasis terminal berbahasa C akan membantu mencatat jadwal perawatan hewan, mengklasifikasikan status urgensi secara otomatis (*Terlewat*, *Hari Ini*, *Segera*, *Terjadwal*, *Masih Lama*), serta menyajikan ringkasan statistik dan jadwal prioritas utama. Pengguna tidak lagi perlu mengecek catatan satu per satu secara manual.

## 5. Batasan Proyek
- Program berjalan lokal di terminal tanpa GUI, internet, atau basis data.
- Tidak mengirim notifikasi otomatis (*push notification*) ke ponsel.
- Penentuan waktu menggunakan input jumlah sisa hari (bilangan bulat `-30` hingga `365`).

## 6. Rencana Data, Sorting, dan Searching
- **Rencana Data (`struct JadwalPerawatan`):** Menyimpan `id`, `namaHewan`, `jenisHewan`, `jenisPerawatan`, dan `sisaHari` dalam array berkapasitas 50 data (dengan 5 data contoh simulasi).
- **Sorting:** Menggunakan **Selection Sort** secara menaik (*ascending*) berdasarkan `sisaHari` agar jadwal yang paling mendesak atau terlewat tampil di urutan paling atas.
- **Searching:** Menggunakan **Linear Search** (*case-insensitive*) berdasarkan `namaHewan` agar pengguna bisa langsung mengecek jadwal hewan tertentu meskipun data sedang terurut berdasarkan sisa hari.