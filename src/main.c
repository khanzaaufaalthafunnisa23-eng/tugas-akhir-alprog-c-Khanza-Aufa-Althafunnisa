#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DATA 50

// Struct utama untuk menyimpan entitas jadwal perawatan hewan
typedef struct {
    int id;
    char namaHewan[50];
    char jenisHewan[30];
    char jenisPerawatan[40];
    int sisaHari; // Negatif = terlewat, 0 = hari ini, Positif = hari mendatang
} JadwalPerawatan;

// ================= FUNGSI BANTUAN INPUT & UTILITAS =================

void bersihkanBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // Membuang sisa karakter di buffer stdin
    }
}

void bacaString(const char *prompt, char *buffer, int ukuran) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, ukuran, stdin) != NULL) {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n') {
                buffer[len - 1] = '\0';
                len--;
            } else {
                bersihkanBuffer();
            }

            if (len > 0) {
                return;
            }
        }
        printf("  [!] Input tidak boleh kosong. Silakan coba lagi.\n");
    }
}

int bacaInteger(const char *prompt, int min, int max) {
    int nilai;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &nilai) == 1) {
            bersihkanBuffer();
            if (nilai >= min && nilai <= max) {
                return nilai;
            }
            printf("  [!] Nilai harus berada di antara %d dan %d.\n", min, max);
        } else {
            bersihkanBuffer();
            printf("  [!] Input tidak valid. Masukkan angka yang benar.\n");
        }
    }
}

const char *dapatkanStatusUrgensi(int sisaHari) {
    if (sisaHari < 0) return "TERLEWAT";
    if (sisaHari == 0) return "HARI INI (MENDESAK)";
    if (sisaHari <= 3) return "SEGERA";
    if (sisaHari <= 7) return "TERJADWAL";
    return "MASIH LAMA";
}

int mengandungSubstringInsensitive(const char *teks, const char *kataKunci) {
    char teksLower[100];
    char kunciLower[100];
    size_t i;

    for (i = 0; teks[i] != '\0' && i < sizeof(teksLower) - 1; i++) {
        teksLower[i] = (char)tolower((unsigned char)teks[i]);
    }
    teksLower[i] = '\0';

    for (i = 0; kataKunci[i] != '\0' && i < sizeof(kunciLower) - 1; i++) {
        kunciLower[i] = (char)tolower((unsigned char)kataKunci[i]);
    }
    kunciLower[i] = '\0';

    return strstr(teksLower, kunciLower) != NULL;
}

// ================= FUNGSI UTAMA FITUR PROGRAM =================

// Fungsi 1: Memuat 5 data contoh simulasi (urutan sisaHari sengaja acak)
void muatDataContoh(JadwalPerawatan daftar[], int *jumlah, int *nextId) {
    if (*jumlah + 5 > MAX_DATA) {
        printf("\n[!] Kapasitas tidak cukup untuk menambahkan 5 data contoh (sisa slot: %d).\n",
               MAX_DATA - *jumlah);
        return;
    }

    JadwalPerawatan contoh[5] = {
        {0, "Milo",  "Kucing",  "Vaksin Tahunan",   12},
        {0, "Bruno", "Anjing",  "Obat Cacing",       0},
        {0, "Luna",  "Kucing",  "Grooming Lengkap",  3},
        {0, "Coco",  "Kelinci", "Potong Kuku",      -2},
        {0, "Bella", "Anjing",  "Vitamin Bulu",      6}
    };

    for (int i = 0; i < 5; i++) {
        contoh[i].id = (*nextId)++;
        daftar[*jumlah] = contoh[i];
        (*jumlah)++;
    }

    printf("\n[+] 5 data contoh simulasi berhasil dimuat ke sistem.\n");
}

// Fungsi 2: Menambah jadwal perawatan baru
void tambahJadwal(JadwalPerawatan daftar[], int *jumlah, int *nextId) {
    if (*jumlah >= MAX_DATA) {
        printf("\n[!] Kapasitas penyimpanan penuh (maksimal %d data).\n", MAX_DATA);
        return;
    }

    JadwalPerawatan baru;
    baru.id = (*nextId)++;

    printf("\n--- TAMBAH JADWAL PERAWATAN BARU ---\n");
    bacaString("Nama Hewan           : ", baru.namaHewan, sizeof(baru.namaHewan));
    bacaString("Jenis Hewan          : ", baru.jenisHewan, sizeof(baru.jenisHewan));
    bacaString("Jenis Perawatan      : ", baru.jenisPerawatan, sizeof(baru.jenisPerawatan));
    baru.sisaHari = bacaInteger("Sisa Hari (-30 s.d. 365, 0 = hari ini): ", -30, 365);

    daftar[*jumlah] = baru;
    (*jumlah)++;

    printf("\n[+] Jadwal untuk '%s' berhasil ditambahkan (Status: %s).\n",
           baru.namaHewan, dapatkanStatusUrgensi(baru.sisaHari));
}

// Fungsi 3: Menampilkan seluruh jadwal perawatan
void tampilkanJadwal(const JadwalPerawatan daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data jadwal perawatan. Tambahkan data atau muat data contoh terlebih dahulu.\n");
        return;
    }

    printf("\n==========================================================================================\n");
    printf("%-4s | %-12s | %-10s | %-20s | %-10s | %-20s\n",
           "ID", "Nama Hewan", "Jenis", "Perawatan", "Sisa Hari", "Status Urgensi");
    printf("------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        printf("%-4d | %-12s | %-10s | %-20s | %-10d | %-20s\n",
               daftar[i].id,
               daftar[i].namaHewan,
               daftar[i].jenisHewan,
               daftar[i].jenisPerawatan,
               daftar[i].sisaHari,
               dapatkanStatusUrgensi(daftar[i].sisaHari));
    }
    printf("==========================================================================================\n");
}

// Fungsi 4: Pengolahan data bermakna (rekap status, statistik, dan prioritas tertinggi)
void tampilkanRekapPengolahan(const JadwalPerawatan daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Tidak dapat membuat rekap karena belum ada data.\n");
        return;
    }

    int terlewat = 0, mendesak = 0, segera = 0, aman = 0;
    int totalHari = 0;
    int idxPrioritas = 0;

    for (int i = 0; i < jumlah; i++) {
        int h = daftar[i].sisaHari;
        totalHari += h;

        if (h < 0) terlewat++;
        else if (h == 0) mendesak++;
        else if (h <= 3) segera++;
        else aman++;

        if (h < daftar[idxPrioritas].sisaHari) {
            idxPrioritas = i;
        }
    }

    double rataRataHari = (double)totalHari / jumlah;

    printf("\n--- REKAP & ANALISIS PRIORITAS PERAWATAN ---\n");
    printf("Total Jadwal Terdaftar   : %d jadwal\n", jumlah);
    printf("  - Terlewat (< 0 hari)  : %d\n", terlewat);
    printf("  - Hari Ini (0 hari)    : %d\n", mendesak);
    printf("  - Segera (1-3 hari)    : %d\n", segera);
    printf("  - Terjadwal/Lama (>3)  : %d\n", aman);
    printf("Rata-rata Sisa Hari      : %.1f hari\n", rataRataHari);
    printf("\n>>> PRIORITAS UTAMA SAAT INI:\n");
    printf("    %s (%s) - %s | Sisa hari: %d [%s]\n",
           daftar[idxPrioritas].namaHewan,
           daftar[idxPrioritas].jenisHewan,
           daftar[idxPrioritas].jenisPerawatan,
           daftar[idxPrioritas].sisaHari,
           dapatkanStatusUrgensi(daftar[idxPrioritas].sisaHari));
}

// Fungsi 5: Sorting mandiri menggunakan Selection Sort (ascending berdasarkan sisaHari)
void urutkanJadwalSelectionSort(JadwalPerawatan daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data untuk diurutkan.\n");
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        int idxMin = i;
        for (int j = i + 1; j < jumlah; j++) {
            if (daftar[j].sisaHari < daftar[idxMin].sisaHari) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            JadwalPerawatan temp = daftar[i];
            daftar[i] = daftar[idxMin];
            daftar[idxMin] = temp;
        }
    }

    printf("\n[+] Data berhasil diurutkan dari paling mendesak (Selection Sort berdasarkan Sisa Hari).\n");
    tampilkanJadwal(daftar, jumlah);
}

// Fungsi 6: Searching mandiri menggunakan Linear Search (berdasarkan nama hewan)
void cariJadwalLinearSearch(const JadwalPerawatan daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data untuk dicari.\n");
        return;
    }

    char kataKunci[50];
    printf("\n--- PENCARIAN JADWAL BERDASARKAN NAMA HEWAN ---\n");
    bacaString("Masukkan nama hewan yang dicari: ", kataKunci, sizeof(kataKunci));

    int ditemukan = 0;
    printf("\nHasil pencarian untuk \"%s\":\n", kataKunci);
    printf("------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        if (mengandungSubstringInsensitive(daftar[i].namaHewan, kataKunci)) {
            printf("ID %-3d | %-12s (%-8s) | %-20s | Sisa: %-4d hari | %s\n",
                   daftar[i].id,
                   daftar[i].namaHewan,
                   daftar[i].jenisHewan,
                   daftar[i].jenisPerawatan,
                   daftar[i].sisaHari,
                   dapatkanStatusUrgensi(daftar[i].sisaHari));
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("  [!] Tidak ada jadwal ditemukan untuk hewan bernama \"%s\".\n", kataKunci);
    } else {
        printf("------------------------------------------------------------------------------------------\n");
        printf("Total ditemukan: %d jadwal.\n", ditemukan);
    }
}

// Fungsi 7: Menampilkan menu utama
void tampilkanMenu(int jumlahData) {
    printf("\n==============================================\n");
    printf("   SISTEM PENGINGAT PERAWATAN HEWAN PELIHARAAN\n");
    printf("   Data tersimpan: %d / %d\n", jumlahData, MAX_DATA);
    printf("==============================================\n");
    printf("1. Muat 5 Data Contoh Simulasi\n");
    printf("2. Tambah Jadwal Perawatan Baru\n");
    printf("3. Tampilkan Semua Jadwal\n");
    printf("4. Rekap & Analisis Prioritas Perawatan\n");
    printf("5. Urutkan Jadwal Paling Mendesak (Selection Sort)\n");
    printf("6. Cari Jadwal Berdasarkan Nama Hewan (Linear Search)\n");
    printf("0. Keluar Program\n");
    printf("==============================================\n");
}

int main(void) {
    JadwalPerawatan daftar[MAX_DATA];
    int jumlahData = 0;
    int nextId = 1;
    int pilihan;

    do {
        tampilkanMenu(jumlahData);
        pilihan = bacaInteger("Pilih menu (0-6): ", 0, 6);

        switch (pilihan) {
            case 1:
                muatDataContoh(daftar, &jumlahData, &nextId);
                break;
            case 2:
                tambahJadwal(daftar, &jumlahData, &nextId);
                break;
            case 3:
                tampilkanJadwal(daftar, jumlahData);
                break;
            case 4:
                tampilkanRekapPengolahan(daftar, jumlahData);
                break;
            case 5:
                urutkanJadwalSelectionSort(daftar, jumlahData);
                break;
            case 6:
                cariJadwalLinearSearch(daftar, jumlahData);
                break;
            case 0:
                printf("\nTerima kasih telah menggunakan Sistem Pengingat Perawatan Hewan. Sampai jumpa!\n");
                break;
            default:
                printf("\n[!] Pilihan tidak tersedia.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}