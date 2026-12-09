## 7. `docs/penggunaan-ai.md`

```markdown
# Pernyataan Penggunaan AI

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah pemahaman persyaratan tugas, referensi rancangan struktur program C, contoh penanganan validasi input (`scanf`/`fgets`), serta bantuan menyusun kerangka dokumentasi dan naskah video; bagian yang terpengaruh adalah struktur fungsi di `src/main.c`, format penulisan `README.md`, dan dokumen di folder `docs/`; kontribusi saya adalah menentukan topik serta konteks masalah, menyiapkan repositori GitHub dan Codespaces, mengompilasi serta menguji langsung seluruh skenario program di terminal, memahami alur setiap fungsi, dan membuat video presentasi sendiri; dan cara saya memeriksa hasilnya adalah dengan mengompilasi kode menggunakan GCC tanpa error, menjalankan uji coba langsung untuk 6 kasus uji, serta membaca ulang seluruh baris kode dan dokumentasi sebelum diunggah ke GitHub.

## Interaksi AI Paling Berpengaruh

1. **Perancangan struktur proyek dan kerangka kode C**
   - **Prompt:** Meminta analisis dokumen tugas akhir dan panduan menyusun proyek bahasa C dengan topik "Sistem pengingat perawatan hewan peliharaan" beserta naskah video presentasinya.
   - **Ringkasan keluaran:** Pemetaan syarat tugas ke fitur program, rancangan `struct JadwalPerawatan`, implementasi Selection Sort dan Linear Search, serta draf naskah video 3 menit.
   - **Bagian yang diterima/diubah:** Menerima rancangan struktur fungsi dan validasi input, lalu menguji serta menyesuaikan identitas dan naskah presentasi dengan gaya penyampaian sendiri.
   - **Cara memeriksa:** Mengompilasi `src/main.c` di terminal Codespaces dan menjalankan seluruh menu (0–6) untuk memastikan tidak ada bug.

2. **Panduan pengaturan repositori GitHub dan Git**
   - **Prompt:** Menanyakan langkah membuat repositori baru di GitHub dan perintah terminal Git dari awal.
   - **Ringkasan keluaran:** Panduan pengaturan visibilitas *Public*, penamaan repositori tanpa NIM, struktur folder, serta langkah `git init` hingga `git push`.
   - **Bagian yang diterima/diubah:** Mengikuti struktur folder wajib di GitHub Codespaces dan menghapus file hasil kompilasi agar tidak ikut terunggah.
   - **Cara memeriksa:** Mengecek langsung tampilan repositori di browser untuk memastikan semua folder dan file tampil rapi.

3. **Penyusunan draf `README.md` dan dokumen `docs/`**
   - **Prompt:** Meminta draf teks untuk `README.md` dan 6 file dokumentasi di folder `docs/`.
   - **Ringkasan keluaran:** Templat dokumentasi yang memetakan konsep C, pseudocode, tabel 6 kasus uji, catatan proses, dan format pernyataan AI.
   - **Bagian yang diterima/diubah:** Mengisi detail identitas pribadi, mencocokkan hasil pengujian aktual dari terminal sendiri, serta menambahkan tautan video presentasi.
   - **Cara memeriksa:** Membuka setiap file Markdown di GitHub dan mengecek seluruh tautan agar dapat diakses tanpa error.