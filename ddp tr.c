#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <windows.h>

#define MAX 100
#define NL 50

/* ---------- Struct Data ---------- */
struct Mhs  { char nama[NL]; float nilai; char wkt[30]; };
struct Buku { char judul[NL], penulis[NL]; };
struct Nsb  { char nama[NL], pin[20], buat[30], upd[30]; int saldo; };
struct Tkt  { char nama[NL], tujuan[NL], pesan[30], upd[30]; int jml; };
struct Tamu { char nama[NL], pesan[30], upd[30]; int kamar, lama; };
struct Hwn  { char nama[NL], jenis[NL], titip[30], upd[30]; int lama; };

/* ---------- Prototipe Fungsi ---------- */
void go(int x, int y);
void warna(int a);
void tunggu(void);
void bacaStr(const char *p, char *s, int n);
long bacaInt(const char *p, const char *err, long min);
float bacaFloat(const char *p, const char *err, float min, float max);
void waktu(char *s);
int login(void);
void loading(void);

/* Fungsi Pendukung (Pointer, Array, & File Handling) */
void hitungTransaksi(const int hg[], const int jml[], int n, long *total);
void simpanStrukFile(const char *nm[], const int hg[], const int jml[], int n, long total, long bayar, const char *wkt);
void urutkanMahasiswa(struct Mhs arr[], int n);
void simpanMahasiswaFile(const struct Mhs arr[], int n);
int muatMahasiswaFile(struct Mhs arr[]);
void simpanBukuFile(const struct Buku arr[], int n);
int muatBukuFile(struct Buku arr[]);
void simpanNasabahFile(const struct Nsb arr[], int n);
int muatNasabahFile(struct Nsb arr[]);
void simpanTiketFile(const struct Tkt arr[], int n);
int muatTiketFile(struct Tkt arr[]);
void simpanHotelFile(const struct Tamu arr[], int n);
int muatHotelFile(struct Tamu arr[]);
void simpanHewanFile(const struct Hwn arr[], int n);
int muatHewanFile(struct Hwn arr[]);

/* Modul Menu */
void rumahPola(void);
void restaurant(void);
void bgk(void);
void bendera(void);
void dataMahasiswa(void);
void perpustakaan(void);
void atm(void);
void menuNasabah(struct Nsb *nsb);
void tiketBus(void);
void hotel(void);
void penitipanHewan(void);
void author(void);
void keluar(void);

/* ---------- Helper Functions ---------- */
void go(int x, int y) {
    COORD c = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void warna(int a) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)a);
}

void tunggu(void) {
    printf("\nTekan ENTER untuk kembali...");
    getchar();
}

void bacaStr(const char *p, char *s, int n) {
    printf("%s", p);
    if (fgets(s, n, stdin)) {
        s[strcspn(s, "\r\n")] = '\0';
    }
}

long bacaInt(const char *p, const char *err, long min) {
    char b[50], *e;
    long v;
    while (1) {
        printf("%s", p);
        if (!fgets(b, sizeof b, stdin)) return min;
        v = strtol(b, &e, 10);
        if (e != b && (*e == '\n' || *e == '\r' || *e == '\0') && v >= min) return v;
        printf("%s\n", err);
    }
}

float bacaFloat(const char *p, const char *err, float min, float max) {
    char b[50], *e;
    float v;
    while (1) {
        printf("%s", p);
        if (!fgets(b, sizeof b, stdin)) return min;
        v = strtof(b, &e);
        if (e != b && (*e == '\n' || *e == '\r' || *e == '\0') && v >= min && v <= max) return v;
        printf("%s\n", err);
    }
}

void waktu(char *s) {
    time_t t = time(NULL);
    strftime(s, 30, "%d-%m-%Y %H:%M:%S", localtime(&t));
}

/* ---------- Login & Loading ---------- */
void loading(void) {
    int i;
    char sp[] = "|/-\\";
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleScreenBufferInfo(h, &info)) return;

    int lebar = info.srWindow.Right - info.srWindow.Left + 1;
    int tinggi = info.srWindow.Bottom - info.srWindow.Top + 1;
    const char *teks = "Loading : 100 %";
    int x = info.srWindow.Left + (lebar - (int)strlen(teks)) / 2;
    int y = info.srWindow.Top + tinggi / 2;
    if (x < info.srWindow.Left) x = info.srWindow.Left;

    for (i = 0; i <= 100; i += 5) {
        go(x, y);
        printf("Loading : %3d %c", i, sp[(i / 5) % 4]);
        fflush(stdout);
        Sleep(50);
    }
    Sleep(200);
}

int login(void) {
    char u[30], p[30];
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    const char *judul = "SELAMAT DATANG DI TUGAS RANCANG KELOMPOK";

    system("color 8f");
    system("cls");
    if (!GetConsoleScreenBufferInfo(h, &info)) return 0;

    int lebar = info.srWindow.Right - info.srWindow.Left + 1;
    int tinggi = info.srWindow.Bottom - info.srWindow.Top + 1;
    int xBaris = info.srWindow.Left + (lebar - 30) / 2;
    int xJudul = info.srWindow.Left + (lebar - (int)strlen(judul)) / 2;
    int y = info.srWindow.Top + (tinggi - 6) / 2;
    if (xBaris < info.srWindow.Left) xBaris = info.srWindow.Left;
    if (xJudul < info.srWindow.Left) xJudul = info.srWindow.Left;

    go(xJudul, y);
    printf("%s", judul);

    while (1) {
        go(xBaris, y + 2);
        printf("USERNAME :                    ");
        go(xBaris + 11, y + 2);
        bacaStr("", u, sizeof u);

        go(xBaris, y + 3);
        printf("PASSWORD :                    ");
        go(xBaris + 11, y + 3);
        bacaStr("", p, sizeof p);

        if (strcmp(u, "admin") == 0 && strcmp(p, "123") == 0) {
            go(xBaris, y + 5);
            printf("Login Berhasil!               ");
            Sleep(700);
            return 1;
        }
        go(xBaris, y + 5);
        printf("Username/Password Salah!      ");
        Sleep(900);
    }
}

/* ---------- 1. Rumah Pola ---------- */
void rumahPola(void) {
    char pil[10], bahan[5];
    do {
        system("cls");
        system("color 2f");
        printf("||                 RUMAH POLA                 ||\n\n");
        int t = (int)bacaInt("\tTentukan Tinggi (min 3) : ", "\tInput tidak valid!", 3);
        bacaStr("\tMasukan Bahan Rumah     : ", bahan, sizeof bahan);
        char b = bahan[0] ? bahan[0] : '*';

        printf("\n");
        for (int i = 1; i <= t; i++) {
            printf("\t");
            for (int j = 0; j < t - i; j++) printf(" ");
            for (int j = 0; j < 2 * i - 1; j++) printf("%c", b);
            printf("\n");
        }
        for (int i = 0; i < t / 2 + 1; i++) {
            printf("\t ");
            for (int j = 0; j < 2 * t - 3; j++) {
                int pintu = (j >= t - 2 && j <= t - 1 && i >= t / 2 - 1);
                printf("%c", pintu ? ' ' : b);
            }
            printf("\n");
        }
        do {
            bacaStr("\nU: Ulang | X: Kembali ke Menu -> Pilihan: ", pil, sizeof pil);
            pil[0] = (char)toupper((unsigned char)pil[0]);
        } while (pil[0] != 'U' && pil[0] != 'X');
    } while (pil[0] == 'U');
}

/* ---------- 2. Restaurant ---------- */
void hitungTransaksi(const int hg[], const int jml[], int n, long *total) {
    *total = 0;
    for (int i = 1; i <= n; i++) {
        if (jml[i] > 0) {
            *total += (long)hg[i] * jml[i];
        }
    }
}

void simpanStrukFile(const char *nm[], const int hg[], const int jml[], int n, long total, long bayar, const char *wkt) {
    FILE *fp = fopen("riwayat_restaurant.txt", "a");
    if (fp == NULL) {
        printf("Gagal membuka file riwayat_restaurant.txt!\n");
        return;
    }
    fprintf(fp, "=== STRUK PEMBAYARAN (%s) ===\n", wkt);
    for (int i = 1; i <= n; i++) {
        if (jml[i] > 0) {
            fprintf(fp, "- %-14s x%d = Rp.%ld\n", nm[i], jml[i], (long)hg[i] * jml[i]);
        }
    }
    fprintf(fp, "Total: Rp.%ld | Bayar: Rp.%ld | Kembali: Rp.%ld\n\n", total, bayar, bayar - total);
    fclose(fp);
}

void restaurant(void) {
    const char *nm[11] = {"", "Nasi Goreng", "Mie Goreng", "Cap Cay", "Ayam Bakar", "Ikan Bakar",
                          "Air Mineral", "Es Teh", "Es Jeruk", "Soda Gembira", "Es Kelapa"};
    const int hg[11] = {0, 15000, 10000, 12000, 20000, 25000, 5000, 4000, 6000, 15000, 10000};
    int jml[11] = {0};
    char buf[30];
    long total = 0, bayar = 0;

    while (1) {
        system("cls");
        system("color 4f");
        printf("\t\t Selamat datang di Restaurant kami\n\n");
        printf("|NO.|  MAKANAN      |    HARGA    | |NO.|  MINUMAN      |   HARGA     |\n");
        for (int i = 1; i <= 5; i++) {
            printf("|%-3d|  %-12s |  Rp %-7d | |%-3d|  %-12s |  Rp %-7d |\n",
                   i, nm[i], hg[i], i + 5, nm[i + 5], hg[i + 5]);
        }
        printf("\n55. Struk Pembayaran\n44. Reset Pilihan\n99. Keluar\n");
        int no = (int)bacaInt("Masukkan No Menu: ", "Input tidak valid!", 0);

        if (no >= 1 && no <= 10) {
            printf("%d. %s\n", no, nm[no]);
            jml[no] += (int)bacaInt("Jumlah Pesanan: ", "Input tidak valid!", 1);
        } else if (no == 44) {
            for (int i = 0; i < 11; i++) jml[i] = 0;
        } else if (no == 55) {
            hitungTransaksi(hg, jml, 10, &total);
            if (total == 0) {
                printf("Belum ada pesanan!\n");
                Sleep(900);
                continue;
            }
            printf("\nTotal harga = Rp%ld,-\n", total);
            while (1) {
                bayar = bacaInt("Masukkan Uang bayar = ", "Input tidak valid!", 0);
                if (bayar >= total) break;
                printf("Uang Anda Tidak Cukup!\n");
            }
            waktu(buf);
            simpanStrukFile(nm, hg, jml, 10, total, bayar, buf);

            system("cls");
            printf("|                     Restaurant Kami                       |\n");
            printf("|Nama Pesanan   | Harga Satuan| Jumlah  |    Total          |\n");
            for (int i = 1; i <= 10; i++) {
                if (jml[i] > 0)
                    printf("|%-14s | Rp. %-8d | %-7d | Rp.%-13ld |\n", nm[i], hg[i], jml[i], (long)hg[i] * jml[i]);
            }
            printf("| Total: Rp.%ld | Bayar: Rp.%ld | Kembalian: Rp.%ld\n", total, bayar, bayar - total);
            printf("| Waktu: %s (Tersimpan ke riwayat_restaurant.txt)\n", buf);
tunggu();
return;
} else if (no == 99) {
bacaStr("Yakin ingin keluar? (y/t): ", buf, sizeof buf);
if (tolower((unsigned char)buf[0]) == 'y') return;
} else {
printf("Pilihan tidak tersedia!\n");
Sleep(800);
}
}
}
/* ---------- 3. Batu Gunting Kertas ---------- */
void bgk(void) {
char lagi[10];
srand((unsigned)time(NULL));
while (1) {
system("cls");
system("color 3f");
printf("=== BATU GUNTING KERTAS ===\n1. Batu\n2. Kertas\n3. Gunting\n9. Keluar\n");
int p = (int)bacaInt("Pilihan kamu: ", "Input harus angka!", 1);
if (p == 9) return;
if (p < 1 || p > 3) { printf("Pilihan 1-3 atau 9!\n"); Sleep(800); continue; }
int k = rand() % 3 + 1;
const char *nk[4] = {"", "Batu", "Kertas", "Gunting"};
printf("Komputer memilih: %s!\n", nk[k]);
if (p == k) printf("Seri!\n");
else if ((p == 1 && k == 3) || (p == 2 && k == 1) || (p == 3 && k == 2)) printf("Anda Menang!\n");
else printf("Anda Kalah!\n");
bacaStr("Main lagi? (y/t): ", lagi, sizeof lagi);
if (tolower((unsigned char)lagi[0]) != 'y') return;
}
}
/* ---------- 4. Bendera ---------- */
void bendera(void) {
system("cls");
printf("=== BENDERA MERAH PUTIH ===\n\n");
int t = (int)bacaInt("Masukkan tinggi bendera: ", "Input harus angka >= 1!", 1);
int lebar = t * 3;
for (int i = 0; i < t * 2; i++) {
printf("\t");
warna(i < t ? 0xCF : 0xFF);
for (int j = 0; j < lebar; j++) printf(" ");
warna(0x07);
printf("\n");
}
tunggu();
}
/* ---------- 5. Data Mahasiswa ---------- */
struct Mhs mhs[MAX];
int nMhs = 0;
void urutkanMahasiswa(struct Mhs arr[], int n) {
for (int i = 0; i < n - 1; i++) {
for (int j = 0; j < n - 1 - i; j++) {
if (arr[j].nilai < arr[j + 1].nilai) {
struct Mhs temp = arr[j];
arr[j] = arr[j + 1];
arr[j + 1] = temp;
}
}
}
}
void simpanMahasiswaFile(const struct Mhs arr[], int n) {
FILE *fp = fopen("data_mahasiswa.txt", "w");
if (fp == NULL) return;
for (int i = 0; i < n; i++) {
fprintf(fp, "%s|%.2f|%s\n", arr[i].nama, arr[i].nilai, arr[i].wkt);
}
fclose(fp);
}
int muatMahasiswaFile(struct Mhs arr[]) {
FILE *fp = fopen("data_mahasiswa.txt", "r");
if (fp == NULL) return 0;
int count = 0;
while (count < MAX && fscanf(fp, " %49[^|]|%f|%29[^\n]", arr[count].nama, &arr[count].nilai, arr[count].wkt) == 3) {
count++;
}
fclose(fp);
return count;
}
void dataMahasiswa(void) {
char nama[NL];
nMhs = muatMahasiswaFile(mhs);
while (1) {
system("cls");
system("color 5f");
printf("\t=== MENU DATA NILAI MAHASISWA ===\n");
printf("\t1. Tambah Data\n\t2. Lihat Data\n\t3. Update Nilai\n\t4. Hapus Data\n\t5. Urutkan Nilai (Tertinggi)\n\t6. Keluar\n");
int pil = (int)bacaInt("\tPilih menu: ", "\tPilihan tidak valid!", 1);
system("cls");
if (pil == 1) {
if (nMhs >= MAX) { printf("Kapasitas penuh!\n"); tunggu(); continue; }
int n = (int)bacaInt("Jumlah mahasiswa yang ditambah: ", "Input tidak valid!", 1);
for (int i = 0; i < n && nMhs < MAX; i++) {
printf("Nama mahasiswa ke-%d: ", nMhs + 1);
bacaStr("", mhs[nMhs].nama, NL);
mhs[nMhs].nilai = bacaFloat("Nilai (0-100): ", "Nilai harus 0 - 100!", 0.0f, 100.0f);
waktu(mhs[nMhs].wkt);
nMhs++;
}
simpanMahasiswaFile(mhs, nMhs);
printf("Data tersimpan ke file!\n");
Sleep(900);
} else if (pil == 2) {
if (!nMhs) printf("Belum ada data!\n");
else {
printf("| No | Nama Mahasiswa      |  Nilai   | Waktu Update        |\n");
for (int i = 0; i < nMhs; i++)
printf("| %-2d | %-19s | %-8.2f | %-19s |\n", i + 1, mhs[i].nama, mhs[i].nilai, mhs[i].wkt);
}
tunggu();
} else if (pil == 3) {
bacaStr("Nama mahasiswa yang diupdate: ", nama, NL);
int idx = -1;
for (int i = 0; i < nMhs; i++) if (strcmp(mhs[i].nama, nama) == 0) { idx = i; break; }
if (idx == -1) printf("Mahasiswa tidak ditemukan.\n");
else {
mhs[idx].nilai = bacaFloat("Nilai baru (0-100): ", "Nilai harus 0 - 100!", 0.0f, 100.0f);
waktu(mhs[idx].wkt);
simpanMahasiswaFile(mhs, nMhs);
printf("Nilai berhasil diupdate!\n");
}
Sleep(1000);
} else if (pil == 4) {
bacaStr("Nama mahasiswa yang dihapus: ", nama, NL);
int idx = -1;
for (int i = 0; i < nMhs; i++) if (strcmp(mhs[i].nama, nama) == 0) { idx = i; break; }
if (idx == -1) printf("Mahasiswa tidak ditemukan.\n");
else {
for (int j = idx; j < nMhs - 1; j++) mhs[j] = mhs[j + 1];
nMhs--;
simpanMahasiswaFile(mhs, nMhs);
printf("Data berhasil dihapus!\n");
}
Sleep(1000);
} else if (pil == 5) {
urutkanMahasiswa(mhs, nMhs);
simpanMahasiswaFile(mhs, nMhs);
printf("Data berhasil diurutkan dari nilai tertinggi!\n");
Sleep(1000);
} else if (pil == 6) return;
}
}
/* ---------- 6. Perpustakaan ---------- */
struct Buku bk[MAX];
int nBk = 0;
void simpanBukuFile(const struct Buku arr[], int n) {
FILE *fp = fopen("data_perpustakaan.txt", "w");
if (fp == NULL) return;
for (int i = 0; i < n; i++) fprintf(fp, "%s|%s\n", arr[i].judul, arr[i].penulis);
fclose(fp);
}
int muatBukuFile(struct Buku arr[]) {
FILE *fp = fopen("data_perpustakaan.txt", "r");
if (fp == NULL) return 0;
int count = 0;
while (count < MAX && fscanf(fp, " %49[^|]|%49[^\n]", arr[count].judul, arr[count].penulis) == 2) count++;
fclose(fp);
return count;
}
void perpustakaan(void) {
char j[NL];
nBk = muatBukuFile(bk);
while (1) {
system("cls");
printf("=== PERPUSTAKAAN MINI ===\n1. Tambah Buku\n2. Cari Buku\n3. Ubah Penulis\n4. Hapus Buku\n5. Keluar\n");
int pil = (int)bacaInt("Pilih menu: ", "Pilihan tidak valid!", 1);
system("cls");
if (pil == 1) {
int n = (int)bacaInt("Jumlah buku: ", "Input tidak valid!", 1);
for (int i = 0; i < n && nBk < MAX; i++) {
printf("Judul ke-%d: ", nBk + 1); bacaStr("", bk[nBk].judul, NL);
printf("Penulis   : "); bacaStr("", bk[nBk].penulis, NL);
nBk++;
}
simpanBukuFile(bk, nBk);
printf("Buku ditambahkan & disimpan!\n"); Sleep(900);
} else if (pil == 2) {
bacaStr("Judul dicari: ", j, NL);
int ketemu = 0;
for (int i = 0; i < nBk; i++) {
if (strcmp(bk[i].judul, j) == 0) {
printf("Judul: %s | Penulis: %s\n", bk[i].judul, bk[i].penulis);
ketemu = 1;
}
}
if (!ketemu) printf("Buku tidak ditemukan!\n");
tunggu();
} else if (pil == 3) {
bacaStr("Judul buku diubah: ", j, NL);
int idx = -1;
for (int i = 0; i < nBk; i++) if (strcmp(bk[i].judul, j) == 0) { idx = i; break; }
if (idx != -1) {
bacaStr("Penulis baru: ", bk[idx].penulis, NL);
simpanBukuFile(bk, nBk);
printf("Penulis diperbarui!\n");
} else printf("Buku tidak ditemukan!\n");
Sleep(1000);
} else if (pil == 4) {
bacaStr("Judul buku dihapus: ", j, NL);
int idx = -1;
for (int i = 0; i < nBk; i++) if (strcmp(bk[i].judul, j) == 0) { idx = i; break; }
if (idx != -1) {
for (int k = idx; k < nBk - 1; k++) bk[k] = bk[k + 1];
nBk--;
simpanBukuFile(bk, nBk);
printf("Buku dihapus!\n");
} else printf("Buku tidak ditemukan!\n");
Sleep(1000);
} else if (pil == 5) return;
}
}
/* ---------- 7. ATM ---------- */
struct Nsb ns[MAX];
int nNs = 0;
void simpanNasabahFile(const struct Nsb arr[], int n) {
FILE *fp = fopen("data_atm.txt", "w");
if (fp == NULL) return;
for (int i = 0; i < n; i++)
fprintf(fp, "%s|%s|%d|%s|%s\n", arr[i].nama, arr[i].pin, arr[i].saldo, arr[i].buat, arr[i].upd);
fclose(fp);
}
int muatNasabahFile(struct Nsb arr[]) {
FILE *fp = fopen("data_atm.txt", "r");
if (fp == NULL) return 0;
int count = 0;
while (count < MAX && fscanf(fp, " %49[^|]|%19[^|]|%d|%29[^|]|%29[^\n]",
arr[count].nama, arr[count].pin, &arr[count].saldo, arr[count].buat, arr[count].upd) == 5) count++;
fclose(fp);
return count;
}
void menuNasabah(struct Nsb *nsb) {
while (1) {
system("cls");
printf("=== MENU NASABAH (%s) ===\nSaldo: Rp%d\nUpdate: %s\n", nsb->nama, nsb->saldo, nsb->upd);
printf("1. Setor Tunai\n2. Tarik Tunai\n3. Logout\n");
int pil = (int)bacaInt("Pilih menu: ", "Pilihan tidak valid!", 1);
if (pil == 1) {
long v = bacaInt("Jumlah setor: ", "Input tidak valid!", 1);
nsb->saldo += (int)v;
waktu(nsb->upd);
simpanNasabahFile(ns, nNs);
printf("Setor berhasil!\n"); tunggu();
} else if (pil == 2) {
long v = bacaInt("Jumlah tarik: ", "Input tidak valid!", 1);
if (v > nsb->saldo) printf("Saldo tidak cukup!\n");
else {
nsb->saldo -= (int)v;
waktu(nsb->upd);
simpanNasabahFile(ns, nNs);
printf("Tarik berhasil!\n");
}
tunggu();
} else if (pil == 3) return;
}
}
void atm(void) {
char nama[NL], pin[20];
nNs = muatNasabahFile(ns);
while (1) {
system("cls");
printf("=== ATM SEDERHANA ===\n1. Buka Rekening\n2. Lihat Nasabah\n3. Login Nasabah\n4. Hapus Rekening\n5. Keluar\n");
int pil = (int)bacaInt("Pilih menu: ", "Pilihan tidak valid!", 1);
system("cls");
if (pil == 1 && nNs < MAX) {
bacaStr("Nama nasabah: ", ns[nNs].nama, NL);
do { bacaStr("PIN (tanpa spasi): ", ns[nNs].pin, 20); } while (strchr(ns[nNs].pin, ' '));
ns[nNs].saldo = (int)bacaInt("Saldo awal: ", "Input tidak valid!", 0);
waktu(ns[nNs].buat); strcpy(ns[nNs].upd, ns[nNs].buat);
nNs++;
simpanNasabahFile(ns, nNs);
printf("Rekening dibuat & disimpan!\n"); Sleep(1000);
} else if (pil == 2) {
for (int i = 0; i < nNs; i++)
printf("%d. %s | Rp%d | %s\n", i + 1, ns[i].nama, ns[i].saldo, ns[i].upd);
if (!nNs) printf("Belum ada nasabah.\n");
tunggu();
} else if (pil == 3) {
bacaStr("Nama: ", nama, NL); bacaStr("PIN: ", pin, 20);
int idx = -1;
for (int i = 0; i < nNs; i++) if (strcmp(ns[i].nama, nama) == 0 && strcmp(ns[i].pin, pin) == 0) { idx = i; break; }
if (idx != -1) menuNasabah(&ns[idx]);
else { printf("Nama atau PIN salah!\n"); tunggu(); }
} else if (pil == 4) {
bacaStr("Nama: ", nama, NL); bacaStr("PIN: ", pin, 20);
int idx = -1;
for (int i = 0; i < nNs; i++) if (strcmp(ns[i].nama, nama) == 0 && strcmp(ns[i].pin, pin) == 0) { idx = i; break; }
if (idx != -1) {
for (int k = idx; k < nNs - 1; k++) ns[k] = ns[k + 1];
nNs--;
simpanNasabahFile(ns, nNs);
printf("Rekening dihapus!\n");
} else printf("Tidak ditemukan!\n");
Sleep(1000);
} else if (pil == 5) return;
}
}
/* ---------- 8. Tiket Bus ---------- */
struct Tkt tk[MAX];
int nTk = 0;
void simpanTiketFile(const struct Tkt arr[], int n) {
FILE *fp = fopen("data_tiket_bus.txt", "w");
if (fp == NULL) return;
for (int i = 0; i < n; i++)
fprintf(fp, "%s|%s|%d|%s|%s\n", arr[i].nama, arr[i].tujuan, arr[i].jml, arr[i].pesan, arr[i].upd);
fclose(fp);
}
int muatTiketFile(struct Tkt arr[]) {
FILE *fp = fopen("data_tiket_bus.txt", "r");
if (fp == NULL) return 0;
int count = 0;
while (count < MAX && fscanf(fp, " %49[^|]|%49[^|]|%d|%29[^|]|%29[^\n]",
arr[count].nama, arr[count].tujuan, &arr[count].jml, arr[count].pesan, arr[count].upd) == 5) count++;
fclose(fp);
return count;
}
void tiketBus(void) {
char nama[NL];
nTk = muatTiketFile(tk);
while (1) {
system("cls");
printf("=== TIKET BUS ===\n1. Pesan Tiket\n2. Lihat Tiket\n3. Ubah Tiket\n4. Batalkan Tiket\n5. Keluar\n");
int pil = (int)bacaInt("Pilih menu: ", "Pilihan tidak valid!", 1);
system("cls");
if (pil == 1 && nTk < MAX) {
bacaStr("Nama penumpang: ", tk[nTk].nama, NL);
bacaStr("Tujuan        : ", tk[nTk].tujuan, NL);
tk[nTk].jml = (int)bacaInt("Jumlah tiket  : ", "Input tidak valid!", 1);
waktu(tk[nTk].pesan); strcpy(tk[nTk].upd, tk[nTk].pesan);
nTk++;
simpanTiketFile(tk, nTk);
printf("Tiket dipesan & disimpan!\n"); Sleep(900);
} else if (pil == 2) {
for (int i = 0; i < nTk; i++)
printf("%d. %s -> %s (%d tiket) | %s\n", i + 1, tk[i].nama, tk[i].tujuan, tk[i].jml, tk[i].upd);
if (!nTk) printf("Belum ada tiket.\n");
tunggu();
} else if (pil == 3) {
bacaStr("Nama penumpang: ", nama, NL);
int idx = -1;
for (int i = 0; i < nTk; i++) if (strcmp(tk[i].nama, nama) == 0) { idx = i; break; }
if (idx != -1) {
bacaStr("Tujuan baru: ", tk[idx].tujuan, NL);
tk[idx].jml = (int)bacaInt("Jumlah baru: ", "Input tidak valid!", 1);
waktu(tk[idx].upd);
simpanTiketFile(tk, nTk);
printf("Diperbarui!\n");
} else printf("Tidak ditemukan.\n");
Sleep(1000);
} else if (pil == 4) {
bacaStr("Nama penumpang: ", nama, NL);
int idx = -1;
for (int i = 0; i < nTk; i++) if (strcmp(tk[i].nama, nama) == 0) { idx = i; break; }
if (idx != -1) {
for (int k = idx; k < nTk - 1; k++) tk[k] = tk[k + 1];
nTk--;
simpanTiketFile(tk, nTk);
printf("Dibatalkan!\n");
} else printf("Tidak ditemukan.\n");
Sleep(1000);
} else if (pil == 5) return;
}
}
/* ---------- 9. Hotel ---------- */
struct Tamu tm_[MAX];
int nTm = 0;
void simpanHotelFile(const struct Tamu arr[], int n) {
FILE *fp = fopen("data_hotel.txt", "w");
if (fp == NULL) return;
for (int i = 0; i < n; i++)
fprintf(fp, "%s|%d|%d|%s|%s\n", arr[i].nama, arr[i].kamar, arr[i].lama, arr[i].pesan, arr[i].upd);
fclose(fp);
}
int muatHotelFile(struct Tamu arr[]) {
FILE *fp = fopen("data_hotel.txt", "r");
if (fp == NULL) return 0;
int count = 0;
while (count < MAX && fscanf(fp, " %49[^|]|%d|%d|%29[^|]|%29[^\n]",
arr[count].nama, &arr[count].kamar, &arr[count].lama, arr[count].pesan, arr[count].upd) == 5) count++;
fclose(fp);
return count;
}
void hotel(void) {
char nama[NL];
nTm = muatHotelFile(tm_);
while (1) {
system("cls");
printf("=== HOTEL SEDERHANA ===\n1. Tambah Tamu\n2. Lihat Tamu\n3. Ubah Lama Menginap\n4. Check-Out\n5. Keluar\n");
int pil = (int)bacaInt("Pilih menu: ", "Pilihan tidak valid!", 1);
system("cls");
if (pil == 1 && nTm < MAX) {
bacaStr("Nama tamu: ", tm_[nTm].nama, NL);
tm_[nTm].kamar = (int)bacaInt("No kamar : ", "Input tidak valid!", 1);
tm_[nTm].lama = (int)bacaInt("Lama (hr): ", "Input tidak valid!", 1);
waktu(tm_[nTm].pesan); strcpy(tm_[nTm].upd, tm_[nTm].pesan);
nTm++;
simpanHotelFile(tm_, nTm);
printf("Tamu ditambahkan & disimpan!\n"); Sleep(900);
} else if (pil == 2) {
for (int i = 0; i < nTm; i++)
printf("%d. %s | Kamar %d | %d hari | %s\n", i + 1, tm_[i].nama, tm_[i].kamar, tm_[i].lama, tm_[i].upd);
if (!nTm) printf("Belum ada tamu.\n");
tunggu();
} else if (pil == 3) {
bacaStr("Nama tamu: ", nama, NL);
int idx = -1;
for (int i = 0; i < nTm; i++) if (strcmp(tm_[i].nama, nama) == 0) { idx = i; break; }
if (idx != -1) {
tm_[idx].lama = (int)bacaInt("Lama baru (hr): ", "Input tidak valid!", 1);
waktu(tm_[idx].upd);
simpanHotelFile(tm_, nTm);
printf("Diperbarui!\n");
} else printf("Tidak ditemukan.\n");
Sleep(1000);
} else if (pil == 4) {
bacaStr("Nama tamu check-out: ", nama, NL);
int idx = -1;
for (int i = 0; i < nTm; i++) if (strcmp(tm_[i].nama, nama) == 0) { idx = i; break; }
if (idx != -1) {
for (int k = idx; k < nTm - 1; k++) tm_[k] = tm_[k + 1];
nTm--;
simpanHotelFile(tm_, nTm);
printf("Check-out berhasil!\n");
} else printf("Tidak ditemukan.\n");
Sleep(1000);
} else if (pil == 5) return;
}
}
/* ---------- 10. Penitipan Hewan ---------- */
struct Hwn hw[MAX];
int nHw = 0;
void simpanHewanFile(const struct Hwn arr[], int n) {
FILE *fp = fopen("data_penitipan_hewan.txt", "w");
if (fp == NULL) return;
for (int i = 0; i < n; i++)
fprintf(fp, "%s|%s|%d|%s|%s\n", arr[i].nama, arr[i].jenis, arr[i].lama, arr[i].titip, arr[i].upd);
fclose(fp);
}
int muatHewanFile(struct Hwn arr[]) {
FILE *fp = fopen("data_penitipan_hewan.txt", "r");
if (fp == NULL) return 0;
int count = 0;
while (count < MAX && fscanf(fp, " %49[^|]|%49[^|]|%d|%29[^|]|%29[^\n]",
arr[count].nama, arr[count].jenis, &arr[count].lama, arr[count].titip, arr[count].upd) == 5) count++;
fclose(fp);
return count;
}
void penitipanHewan(void) {
char nama[NL];
nHw = muatHewanFile(hw);
while (1) {
system("cls");
printf("=== PENITIPAN HEWAN (Rp20.000/hari) ===\n1. Tambah Data\n2. Lihat Data\n3. Ubah Lama\n4. Hapus Data\n5. Keluar\n");
int pil = (int)bacaInt("Pilih menu: ", "Pilihan tidak valid!", 1);
system("cls");
if (pil == 1 && nHw < MAX) {
bacaStr("Nama hewan : ", hw[nHw].nama, NL);
bacaStr("Jenis hewan: ", hw[nHw].jenis, NL);
hw[nHw].lama = (int)bacaInt("Lama (hari): ", "Input tidak valid!", 1);
waktu(hw[nHw].titip); strcpy(hw[nHw].upd, hw[nHw].titip);
printf("Total biaya: Rp%d (Tersimpan!)\n", hw[nHw].lama * 20000);
nHw++;
simpanHewanFile(hw, nHw);
Sleep(1200);
} else if (pil == 2) {
for (int i = 0; i < nHw; i++)
printf("%d. %s (%s) | %d hari | Rp%d\n", i + 1, hw[i].nama, hw[i].jenis, hw[i].lama, hw[i].lama * 20000);
if (!nHw) printf("Belum ada data.\n");
tunggu();
} else if (pil == 3) {
bacaStr("Nama hewan: ", nama, NL);
int idx = -1;
for (int i = 0; i < nHw; i++) if (strcmp(hw[i].nama, nama) == 0) { idx = i; break; }
if (idx != -1) {
hw[idx].lama = (int)bacaInt("Lama baru (hari): ", "Input tidak valid!", 1);
waktu(hw[idx].upd);
simpanHewanFile(hw, nHw);
printf("Biaya baru: Rp%d\n", hw[idx].lama * 20000);
} else printf("Tidak ditemukan.\n");
Sleep(1200);
} else if (pil == 4) {
bacaStr("Nama hewan dihapus: ", nama, NL);
int idx = -1;
for (int i = 0; i < nHw; i++) if (strcmp(hw[i].nama, nama) == 0) { idx = i; break; }
if (idx != -1) {
for (int k = idx; k < nHw - 1; k++) hw[k] = hw[k + 1];
nHw--;
simpanHewanFile(hw, nHw);
printf("Dihapus!\n");
} else printf("Tidak ditemukan.\n");
Sleep(1000);
} else if (pil == 5) return;
}
}
/* ---------- 11. Author & 12. Exit ---------- */
void author(void) {
system("cls");
printf("================= THE AUTHOR ===================\n");
printf("NAMA : Pria Solo           | NIM : 672024001\n");
printf("NAMA : Presiden Gemoy      | NIM : 672025001\n");
printf("NAMA : Fufufufafa          | NIM : 672026001\n");
printf("NAMA : Bukan Buzzer        | NIM : 672027001\n");
printf("NAMA : Loh Ternyata Ada 2  | NIM : 672027002\n");
printf("================================================\n");
tunggu();
}
void keluar(void) {
system("cls");
printf("\n\n\tTERIMA KASIH KAKAK\n\t#FTI UKSW 2024\n\n");
for (int i = 3; i >= 1; i--) {
printf("\rClosing in %d seconds...", i);
Sleep(1000);
}
exit(0);
}
/* ---------- Menu Utama ---------- */
int main(void) {
if (!login()) return 0;
loading();
while (1) {
system("cls");
system("color 1f");
printf("\n\t\t*************************************************\n");
printf("\t\t*               MENU UTAMA KELOMPOK             \n");
printf("\t\t  1. Rumah Pola          7. ATM Sederhana      \n");
printf("\t\t  2. Restaurant          8. Tiket Bus          \n");
printf("\t\t  3. Batu Gunting Kertas 9. Hotel              \n");
printf("\t\t  4. Bendera            10. Penitipan Hewan    \n");
printf("\t\t  5. Data Mahasiswa     11. Author             \n");
printf("\t\t  6. Perpustakaan       12. Exit               \n");
printf("\t\t************************************************\n");
int pil = (int)bacaInt("\t\tPilihan (1-12): ", "\t\tInput harus angka!", 1);
switch (pil) {
case 1:  rumahPola(); break;
case 2:  restaurant(); break;
case 3:  bgk(); break;
case 4:  bendera(); break;
case 5:  dataMahasiswa(); break;
case 6:  perpustakaan(); break;
case 7:  atm(); break;
case 8:  tiketBus(); break;
case 9:  hotel(); break;
case 10: penitipanHewan(); break;
case 11: author(); break;
case 12: keluar(); break;
default: printf("\t\tPilihan tidak tersedia!\n"); Sleep(900);
}
}
return 0;
}
