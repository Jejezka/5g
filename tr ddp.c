#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <windows.h>

#define MAX 100
#define NL 50

/* ---------- helper ---------- */
void go(int x, int y) {
    COORD c = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}
void warna(int a) { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), a); }

void tunggu() { printf("\nTekan ENTER untuk kembali..."); getchar(); }

void bacaStr(const char *p, char *s, int n) {
    printf("%s", p);
    fgets(s, n, stdin);
    s[strcspn(s, "\n")] = 0;
}
/* baca angka bulat; ulang sampai >= min */
long bacaInt(const char *p, const char *err, long min) {
    char b[50], *e;
    long v;
    while (1) {
        printf("%s", p);
        fgets(b, sizeof b, stdin);
        v = strtol(b, &e, 10);
        if (e != b && (*e == '\n' || *e == 0) && v >= min) return v;
        printf("%s\n", err);
    }
}
void waktu(char *s) {            /* waktu sekarang tanpa newline */
    time_t t = time(NULL);
    strftime(s, 30, "%d-%m-%Y %H:%M:%S", localtime(&t));
}

/* ---------- login & loading ---------- */
int lebarKonsol(void) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleScreenBufferInfo(h, &info)) return 80;
    return info.srWindow.Right - info.srWindow.Left + 1;
}

int kiriTengah(int panjang) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleScreenBufferInfo(h, &info)) return 0;
    int lebar = info.srWindow.Right - info.srWindow.Left + 1;
    int x = info.srWindow.Left + (lebar - panjang) / 2;
    return x < info.srWindow.Left ? info.srWindow.Left : x;
}

void loading() {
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
        Sleep(80);
    }
    Sleep(250);
    go(info.srWindow.Left, y + 1);
    printf("\n");
}

int login() {
    char u[30], p[30];
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    const char *judul = "SELAMAT DATANG DI TUGAS RANCANG KELOMPOK";
    const char *labelUser = "USERNAME : ";
    const char *labelPass = "PASSWORD : ";

    system("color 8f");
    system("cls");
    if (!GetConsoleScreenBufferInfo(h, &info)) return 0;

    int lebar = info.srWindow.Right - info.srWindow.Left + 1;
    int tinggi = info.srWindow.Bottom - info.srWindow.Top + 1;
    int panjangBaris = 30; /* label + ruang input */
    int xBaris = info.srWindow.Left + (lebar - panjangBaris) / 2;
    int xJudul = info.srWindow.Left + (lebar - (int)strlen(judul)) / 2;
    int y = info.srWindow.Top + (tinggi - 6) / 2;
    if (xBaris < info.srWindow.Left) xBaris = info.srWindow.Left;
    if (xJudul < info.srWindow.Left) xJudul = info.srWindow.Left;

    go(xJudul, y);
    printf("%s", judul);

    while (1) {
        go(xBaris, y + 2);
        printf("%-11s", labelUser);
        fflush(stdout);
        if (!fgets(u, sizeof u, stdin)) return 0;
        u[strcspn(u, "\r\n")] = 0;

        go(xBaris, y + 3);
        printf("%-11s", labelPass);
        fflush(stdout);
        if (!fgets(p, sizeof p, stdin)) return 0;
        p[strcspn(p, "\r\n")] = 0;

        if (strcmp(u, "admin") == 0 && strcmp(p, "123") == 0) {
            const char *berhasil = "Login Berhasil";
            int x = info.srWindow.Left + (lebar - (int)strlen(berhasil)) / 2;
            go(x, y + 5);
            printf("%s", berhasil);
            Sleep(800);
            return 1;
        }

        {
            const char *salah = "Username/Password Salah. Coba lagi.";
            int x = info.srWindow.Left + (lebar - (int)strlen(salah)) / 2;
            go(x, y + 5);
            printf("%s", salah);
            Sleep(1000);
            go(info.srWindow.Left, y + 5);
            for (int k = 0; k < lebar; k++) putchar(' ');
        }
    }
}

/* ---------- 1. Rumah Pola ---------- */
void rumahPola() {
    char pil[10], bahan[5];
    do {
        system("cls");
        system("color 2f");
        printf("||                 RUMAH POLA                 ||\n\n");
        int t = (int)bacaInt("\tTentukan Tinggi     : ", "\tInput tidak valid!", 3);
        bacaStr("\tMasukan Bahan Rumah : ", bahan, 5);
        char b = bahan[0] ? bahan[0] : '*';
        int i, j;
        printf("\n");
        for (i = 1; i <= t; i++) {                       /* atap */
            printf("\t");
            for (j = 0; j < t - i; j++) printf(" ");
            for (j = 0; j < 2 * i - 1; j++) printf("%c", b);
            printf("\n");
        }
        for (i = 0; i < t / 2 + 1; i++) {                /* badan + pintu */
            printf("\t ");
            for (j = 0; j < 2 * t - 3; j++) {
                int pintu = (j >= t - 2 && j <= t - 1 && i >= t / 2 - 1);
                printf("%c", pintu ? ' ' : b);
            }
            printf("\n");
        }
        while (1) {
            printf("\nU: Ulang \nX: Exit \nPilihan: ");
            fgets(pil, sizeof pil, stdin);
            char c = toupper(pil[0]);
            if (c == 'U' || c == 'X') { pil[0] = c; break; }
            printf("Pilihan tidak valid. Tekan U untuk mengulang atau X untuk kembali ke menu.\n");
        }
    } while (pil[0] == 'U');
}

/* ---------- 2. Restaurant ---------- */
void restaurant() {
    const char *nm[11] = {"", "Nasi Goreng", "Mie Goreng", "Cap Cay", "Ayam Bakar", "Ikan Bakar",
                          "Air Mineral", "Es Teh", "Es Jeruk", "Soda Gembira", "Es Kelapa"};
    int hg[11] = {0, 15000, 10000, 12000, 20000, 25000, 5000, 4000, 6000, 15000, 10000};
    int jml[11] = {0}, i, no;
    char buf[30];
    long total, bayar;
    while (1) {
        system("cls");
        system("color 4f");
        printf("\t\t Selamat datang di Restaurant kami \n\t\tSilahkan pilih menu yang anda inginkan:\n\n");
        printf("MENU MAKANAN     :     MENU MINUMAN\n");
        printf("|NO.|  MAKANAN      |    HARGA    | |NO.|  MINUMAN      |   HARGA     | \n");
        for (i = 1; i <= 5; i++)
            printf("|%-3d|  %-12s |  Rp %-7d | |%-3d|  %-12s |  Rp %-7d |\n",
                   i, nm[i], hg[i], i + 5, nm[i + 5], hg[i + 5]);
        printf("\n55. Struck Pembayaran\n44. Reset Pilihan\n99.Keluar\n");
        no = (int)bacaInt("Masukkan No Menu Yang Diinginkan   : ", "Input tidak valid!", 0);

        if (no >= 1 && no <= 10) {
            printf("%d. %s\n", no, nm[no]);
            jml[no] += (int)bacaInt("Jumlah Pesanan  : ", "Input jumlah pesanan tidak valid!", 1);
        } else if (no == 44) {
            for (i = 0; i < 11; i++) jml[i] = 0;
        } else if (no == 55) {
            total = 0;
            printf("\nPESANAN  MAKANAN & MINUMAN\nNama pesanan   | Harga | Jumlah  | Total\n");
            for (i = 1; i <= 10; i++)
                if (jml[i]) {
                    printf("%-13s | Rp. %-6d | %-5d | Rp.%d\n", nm[i], hg[i], jml[i], hg[i] * jml[i]);
                    total += hg[i] * jml[i];
                }
            printf("Total harga Adalah = Rp%ld,-\n", total);
            while (1) {
                bayar = bacaInt("Masukkan Uang bayar= ", "Input tidak valid!", 0);
                if (bayar >= total) break;
                printf("Uang Anda Tidak Cukup! Silahkan input uang ulang\n");
            }
            printf("Kembalian = Rp.%ld\n", bayar - total);
            printf("Tekan Apa Saja Untuk Melihat Struck Pembayaran\n");
            system("pause");
            system("cls");
            waktu(buf);
            printf("|                     Restaurant Kami                       |\n");
            printf("|                        TR ASDOS H                         |\n");
            printf("|Nama Pesanan   | Harga Satuan| Jumlah  |    Total      |\n");
            for (i = 1; i <= 10; i++)
                if (jml[i])
                    printf("|%-14s | Rp. %-8d | %-7d | Rp.%-9d |\n", nm[i], hg[i], jml[i], hg[i] * jml[i]);
            printf("| Total Keseluruhan = Rp.%ld\n| Bayar             = Rp.%ld\n| Kembalian         = Rp.%ld\n",
                   total, bayar, bayar - total);
            printf("|                         Thank You                         |\n");
            printf("| Waktu/Hari : %s\n", buf);
            printf(" perhatian : Barang Yang dibeli tidak bisa dikembalikan\n");
            printf("Tekan Enter untuk kembali ke menu utama...");
            getchar();
            return;
        } else if (no == 99) {
            printf("Apakah anda yakin ingin keluar ??\n Tekan y untuk Ya. Tekan apa saja untuk tidak : ");
            fgets(buf, sizeof buf, stdin);
            if (tolower(buf[0]) == 'y') {
                printf("Terima kasih atas kunjungan anda\nTekan enter untuk keluar");
                getchar();
                return;
            }
        } else printf("Pilihan menu tidak tersedia!\n"), Sleep(800);
    }
}

/* ---------- 3. Batu Gunting Kertas ---------- */
void bgk() {
    char in[10], lagi[10];
    srand((unsigned)time(NULL));
    while (1) {
        system("cls");
        system("color 3f");
        printf("=== BATU GUNTING KERTAS ===\n1 untuk Batu\n2 untuk Kertas\n3 untuk Gunting\n9 untuk keluar\n");
        printf("Kamu mau pake apa? : ");
        fgets(in, sizeof in, stdin);
        int p = atoi(in);
        if (p == 9) { printf("Terima Kasih Telah Bermain :D\n"); Sleep(1000); return; }
        if (p < 1 || p > 3) { printf("Pilihan tidak valid!\n"); Sleep(800); continue; }
        int k = rand() % 3 + 1;
        const char *nk[] = {"", "Batu", "Kertas", "Gunting"};
        printf("Komputer: %s!\n", nk[k]);
        if (p == k) printf("Yahh... Seri nih...\n");
        else if ((p == 1 && k == 3) || (p == 2 && k == 1) || (p == 3 && k == 2)) printf("Anda Menang...\n");
        else printf("Anda kalah...\n");
        while (1) {
            printf("Mau main lagi? (y/t): ");
            fgets(lagi, sizeof lagi, stdin);
            char c = tolower(lagi[0]);
            if (c == 'y') break;
            if (c == 't') return;
            printf("Pilihan tidak valid!\n");
        }
    }
}

/* ---------- 4. Bendera ---------- */
void bendera() {
    system("cls");
    printf("=           Bendera            =\n\n");
    int t = (int)bacaInt("Masukkan tinggi bendera: ",
                         "Input tidak valid. Masukkan angka positif untuk tinggi bendera.", 1);
    int i, j, lebar = t * 5;

    printf("\n\t+");
    for (j = 0; j < lebar; j++) printf("-");
    printf("+\n");

    for (i = 0; i < t; i++) {
        printf("\t|");
        warna(0xCF);
        for (j = 0; j < lebar; j++) printf(" ");
        warna(0x07);
        printf("|\n");
    }

    printf("\t+");
    for (j = 0; j < lebar; j++) printf("-");
    printf("+\n");

    for (i = 0; i < t; i++) {
        printf("\t|");
        warna(0xFF);
        for (j = 0; j < lebar; j++) printf(" ");
        warna(0x07);
        printf("|\n");
    }

    printf("\t+");
    for (j = 0; j < lebar; j++) printf("-");
    printf("+\n");
    printf("\t========================================\n");
    printf("\tBendera Merah Putih (Tinggi: %d)\n", t);
    printf("\t========================================\n");

    tunggu();
}

/* ---------- 5. Data Mahasiswa ---------- */
struct Mhs { char nama[50]; float nilai; char wkt[30]; } mhs[MAX];
int nMhs = 0;

void dataMahasiswa() {
    char nama[50];
    int i, j, pil, n;
    while (1) {
        system("cls");
        system("color 5f");
        printf("\t\t\t=== MENU DATA NILAI MAHASISWA ===\n\t\t\t1. Tambah Data\n\t\t\t2. Lihat Data\n");
        printf("\t\t\t3. Update Nilai\n\t\t\t4. Hapus Data\n\t\t\t5. Keluar\n");
        pil = (int)bacaInt("\t\t\tPilih menu: ", "\t\t\tPilihan tidak valid!", 0);
        system("cls");
        if (pil == 1) {
            printf("\t\t\t=== TAMBAH DATA NILAI MAHASISWA ===\n");
            if (nMhs >= MAX) { printf("\t\t\tKapasitas penuh!\n\t\t\tTekan ENTER untuk kembali ke menu..."); getchar(); continue; }
            n = (int)bacaInt("\t\t\tMasukkan jumlah mahasiswa yang ingin ditambah: ",
                             "\t\t\tInput tidak valid! Masukkan angka positif.", 1);
            for (i = 0; i < n && nMhs < MAX; i++) {
                printf("\t\t\tMasukkan nama mahasiswa ke-%d: ", nMhs + 1);
                bacaStr("", mhs[nMhs].nama, 50);
                while (1) {
                    char b[30];
                    printf("\t\t\tMasukkan nilai mahasiswa: ");
                    fgets(b, sizeof b, stdin);
                    float v = atof(b);
                    if (isdigit(b[0]) && v >= 0 && v <= 100) { mhs[nMhs].nilai = v; break; }
                    printf("\t\t\tInput nilai tidak valid! Masukkan angka 0 - 100.\n");
                }
                waktu(mhs[nMhs].wkt);
                nMhs++;
            }
            printf("\t\t\tData berhasil ditambahkan!\n");
            Sleep(1000);
        } else if (pil == 2) {
            printf("\t\t\t=== DAFTAR NILAI MAHASISWA ===\n");
            if (!nMhs) printf("\t\t\tBelum ada data!\n");
            else {
                printf("\t\t\t| No | Nama Mahasiswa      |  Nilai   |   Waktu Update            |\n");
                for (i = 0; i < nMhs; i++)
                    printf("\t\t\t| %-2d | %-19s | %-8.2f | %-25s |\n", i + 1, mhs[i].nama, mhs[i].nilai, mhs[i].wkt);
            }
            printf("\t\t\tTekan ENTER untuk kembali ke menu...");
            getchar();
        } else if (pil == 3) {
            printf("\t\t\t=== UPDATE NILAI MAHASISWA ===\n");
            bacaStr("\t\t\tMasukkan nama mahasiswa yang ingin diupdate: ", nama, 50);
            for (i = 0; i < nMhs && strcmp(mhs[i].nama, nama); i++);
            if (i == nMhs) printf("\t\t\tMahasiswa '%s' tidak ditemukan.\n", nama);
            else {
                printf("\t\t\tData ditemukan! Nilai lama: %.2f\n", mhs[i].nilai);
                printf("\t\t\tMasukkan nilai baru: ");
                char b[30]; fgets(b, sizeof b, stdin);
                mhs[i].nilai = atof(b);
                waktu(mhs[i].wkt);
                printf("\t\t\tNilai berhasil diupdate!\n");
            }
            Sleep(1200);
        } else if (pil == 4) {
            printf("\t\t\t=== HAPUS DATA MAHASISWA ===\n");
            bacaStr("\t\t\tMasukkan nama mahasiswa yang ingin dihapus: ", nama, 50);
            for (i = 0; i < nMhs && strcmp(mhs[i].nama, nama); i++);
            if (i == nMhs) printf("\t\t\tMahasiswa '%s' tidak ditemukan.\n", nama);
            else {
                for (j = i; j < nMhs - 1; j++) mhs[j] = mhs[j + 1];
                nMhs--;
                printf("\t\t\tData mahasiswa '%s' berhasil dihapus!\n", nama);
            }
            Sleep(1200);
        } else if (pil == 5) {
            printf("\t\t\tTerima kasih telah menggunakan program!\n"); Sleep(1000); return;
        } else { printf("\t\t\tPilihan tidak valid!\n"); Sleep(800); }
    }
}

/* ---------- 6. Author ---------- */
void author() {
    system("cls");
    printf("\t\t\t\t================= THE AUTHOR ===================  \n");
    printf("\t\t\t\tNAMA \t: Pria Solo \n\t\t\t\tNIM \t: 672024001\n");
    printf("\t\t\t\tNAMA \t: Presiden Gemoy \n\t\t\t\tNIM \t: 672025001\n");
    printf("\t\t\t\tNAMA \t: Fufufufafa \n\t\t\t\tNIM \t: 672026001\n");
    printf("\t\t\t\tNAMA \t: Bukamn Buzzer \n\t\t\t\tNIM \t: 672027001\n");
    printf("\t\t\t\tNAMA \t: loh ternyta ada dua \n\t\t\t\tNIM \t: 672027002\n");
    printf("\t\t\t\t================= THE AUTHOR ===================\n");
    printf("Press Enter to Continue. . .");
    getchar();
}

/* ---------- 7. Exit ---------- */
void keluar() {
    int i;
    system("cls");
    printf("\n\n\t\t\t\tTERIMA KASIH KAKAK\n\t\t\t\t#FTI UKSW 2024\n\n");
    for (i = 5; i >= 1; i--) { printf("\rClosing in %d seconds", i); Sleep(1000); }
    exit(0);
}

/* ---------- 8. Perpustakaan ---------- */
struct Buku { char judul[50], penulis[50]; } bk[MAX];
int nBk = 0;

void perpustakaan() {
    char j[50];
    int i, k, pil, n;
    while (1) {
        system("cls");
        printf("\t\t\t\t\t=== PERPUSTAKAAN MINI ===\n\t\t\t\t\t1. Tambah Buku\n\t\t\t\t\t2. Cari Buku\n");
        printf("\t\t\t\t\t3. Ubah Penulis\n\t\t\t\t\t4. Hapus Buku\n\t\t\t\t\t5. Keluar\n");
        pil = (int)bacaInt("\t\t\t\t\tPilih menu: ", "\t\t\t\t\tPilihan tidak valid!", 0);
        system("cls");
        if (pil == 1) {
            printf("\t\t\t\t\tTambah Buku Baru\n");
            n = (int)bacaInt("\t\t\t\t\tMasukkan jumlah buku: ", "\t\t\t\t\tInput tidak valid! Masukkan angka positif.", 1);
            if (nBk + n > MAX) { printf("\t\t\t\t\tJumlah buku melebihi batas!\n\t\t\t\t\tTekan ENTER untuk kembali..."); getchar(); continue; }
            for (i = 0; i < n; i++) {
                printf("\t\t\t\t\tJudul buku ke-%d: ", nBk + 1);
                bacaStr("", bk[nBk].judul, 50);
                printf("\t\t\t\t\tPenulis buku '%s': ", bk[nBk].judul);
                bacaStr("", bk[nBk].penulis, 50);
                nBk++;
            }
            printf("\t\t\t\t\tBuku berhasil ditambahkan!\n"); Sleep(1000);
        } else if (pil == 2) {
            printf("\t\t\t\t\tCari Buku\n");
            bacaStr("\t\t\t\t\tMasukkan judul buku: ", j, 50);
            for (i = 0; i < nBk && strcmp(bk[i].judul, j); i++);
            if (i < nBk) printf("\t\t\t\t\tJudul: %s\n\t\t\t\t\tPenulis: %s\n", bk[i].judul, bk[i].penulis);
            else printf("\t\t\t\t\tBuku '%s' tidak ditemukan!\n", j);
            tunggu();
        } else if (pil == 3) {
            printf("\t\t\t\t\tUbah Data Penulis\n");
            bacaStr("\t\t\t\t\tMasukkan judul buku yang ingin diubah: ", j, 50);
            for (i = 0; i < nBk && strcmp(bk[i].judul, j); i++);
            if (i < nBk) {
                printf("\t\t\t\t\tPenulis saat ini: %s\n", bk[i].penulis);
                bacaStr("\t\t\t\t\tMasukkan penulis baru: ", bk[i].penulis, 50);
                printf("\t\t\t\t\tPenulis berhasil diperbarui!\n");
            } else printf("\t\t\t\t\tBuku '%s' tidak ditemukan!\n", j);
            Sleep(1200);
        } else if (pil == 4) {
            printf("\t\t\t\t\tHapus Buku\n");
            bacaStr("\t\t\t\t\tMasukkan judul buku yang ingin dihapus: ", j, 50);
            for (i = 0; i < nBk && strcmp(bk[i].judul, j); i++);
            if (i < nBk) {
                for (k = i; k < nBk - 1; k++) bk[k] = bk[k + 1];
                nBk--;
                printf("\t\t\t\t\tBuku '%s' berhasil dihapus!\n", j);
            } else printf("\t\t\t\t\tBuku '%s' tidak ditemukan!\n", j);
            Sleep(1200);
        } else if (pil == 5) { printf("\t\t\t\t\tTerima kasih telah menggunakan program!\n"); Sleep(1000); return; }
        else { printf("\t\t\t\t\tPilihan tidak valid!\n"); Sleep(800); }
    }
}

/* ---------- 9. ATM ---------- */
struct Nsb { char nama[50], pin[20], buat[30], upd[30]; int saldo; } ns[MAX];
int nNs = 0;

void menuNasabah(int idx) {
    int pil;
    long v;
    while (1) {
        system("cls");
        printf("\t\t\t\t=== MENU NASABAH ===\n\t\t\t\tNama: %s\n\t\t\t\tSaldo: Rp%d\n\t\t\t\tTerakhir update: %s\n",
               ns[idx].nama, ns[idx].saldo, ns[idx].upd);
        printf("\t\t\t\t1. Setor Tunai\n\t\t\t\t2. Tarik Tunai\n\t\t\t\t3. Logout\n");
        pil = (int)bacaInt("\t\t\t\tPilih menu: ", "\t\t\t\tPilihan tidak valid!", 0);
        if (pil == 1) {
            v = bacaInt("\t\t\t\tMasukkan jumlah setor: ", "\t\t\t\tInput tidak valid! Masukkan jumlah setor positif.", 1);
            ns[idx].saldo += v;
            waktu(ns[idx].upd);
            printf("\t\t\t\tSetor berhasil! Saldo sekarang: Rp%d\n\t\t\t\tWaktu transaksi: %s\n", ns[idx].saldo, ns[idx].upd);
            printf("\t\t\t\tTekan ENTER untuk kembali..."); getchar();
        } else if (pil == 2) {
            v = bacaInt("\t\t\t\tMasukkan jumlah tarik: ", "\t\t\t\tInput tidak valid! Masukkan jumlah tarik positif.", 1);
            if (v > ns[idx].saldo) printf("\t\t\t\tSaldo tidak cukup!\n");
            else {
                ns[idx].saldo -= v;
                waktu(ns[idx].upd);
                printf("\t\t\t\tTarik berhasil! Saldo sekarang: Rp%d\n\t\t\t\tWaktu transaksi: %s\n", ns[idx].saldo, ns[idx].upd);
            }
            printf("\t\t\t\tTekan ENTER untuk kembali..."); getchar();
        } else if (pil == 3) return;
        else { printf("\t\t\t\tPilihan tidak valid!\n"); Sleep(800); }
    }
}

void atm() {
    char nama[50], pin[20];
    int i, k, pil;
    while (1) {
        system("cls");
        printf("\t\t\t\t=== ATM SEDERHANA ===\n\t\t\t\t1. Buka Rekening \n\t\t\t\t2. Lihat Semua Nasabah \n");
        printf("\t\t\t\t3. Login Nasabah \n\t\t\t\t4. Hapus Rekening \n\t\t\t\t5. Keluar\n");
        pil = (int)bacaInt("\t\t\t\tPilih menu: ", "\t\t\t\tPilihan tidak valid!", 0);
        system("cls");
        if (pil == 1) {
            printf("\t\t\t\t=== BUKA REKENING BARU ===\n");
            if (nNs >= MAX) { printf("\t\t\t\tData nasabah penuh!\n\t\t\t\tTekan ENTER untuk kembali ke menu..."); getchar(); continue; }
            bacaStr("\t\t\t\tMasukkan nama nasabah: ", ns[nNs].nama, 50);
            while (1) {
                bacaStr("\t\t\t\tMasukkan PIN (tanpa spasi): ", ns[nNs].pin, 20);
                if (!strchr(ns[nNs].pin, ' ')) break;
                printf("\t\t\t\tPIN tidak boleh mengandung spasi!\n");
            }
            ns[nNs].saldo = (int)bacaInt("\t\t\t\tMasukkan saldo awal: ", "\t\t\t\tInput saldo tidak valid! Masukkan angka >= 0.", 0);
            waktu(ns[nNs].buat);
            strcpy(ns[nNs].upd, ns[nNs].buat);
            printf("\t\t\t\tRekening atas nama '%s' berhasil dibuat!\n", ns[nNs].nama);
            nNs++;
            Sleep(1200);
        } else if (pil == 2) {
            printf("\t\t\t\t=== DAFTAR NASABAH (ADMIN) ===\n");
            if (!nNs) printf("\t\t\t\tBelum ada nasabah.\n");
            else {
                printf("\t\t\t| No | Nama Nasabah        |   Saldo    |   Waktu Buat      |  Terakhir Update  |\n");
                for (i = 0; i < nNs; i++)
                    printf("\t\t\t| %-2d | %-19s | %-10d | %-17s | %-17s |\n", i + 1, ns[i].nama, ns[i].saldo, ns[i].buat, ns[i].upd);
            }
            tunggu();
        } else if (pil == 3) {
            printf("\t\t\t\t=== LOGIN NASABAH ===\n");
            bacaStr("\t\t\t\tMasukkan nama: ", nama, 50);
            bacaStr("\t\t\t\tMasukkan PIN: ", pin, 20);
            for (i = 0; i < nNs && (strcmp(ns[i].nama, nama) || strcmp(ns[i].pin, pin)); i++);
            if (i < nNs) {
                printf("\t\t\t\tLogin berhasil! Selamat datang, %s.\n\t\t\t\tTekan ENTER untuk lanjut...", ns[i].nama);
                getchar();
                menuNasabah(i);
            } else { printf("\t\t\t\tNama atau PIN salah!\n\t\t\t\tTekan ENTER untuk kembali..."); getchar(); }
        } else if (pil == 4) {
            printf("\t\t\t\t=== HAPUS REKENING ===\n");
            bacaStr("\t\t\t\tMasukkan nama: ", nama, 50);
            bacaStr("\t\t\t\tMasukkan PIN: ", pin, 20);
            for (i = 0; i < nNs && (strcmp(ns[i].nama, nama) || strcmp(ns[i].pin, pin)); i++);
            if (i < nNs) {
                for (k = i; k < nNs - 1; k++) ns[k] = ns[k + 1];
                nNs--;
                printf("\t\t\t\tRekening '%s' berhasil dihapus!\n", nama);
            } else printf("\t\t\t\tNama atau PIN salah! Rekening tidak ditemukan.\n");
            Sleep(1200);
        } else if (pil == 5) { printf("\t\t\t\tTerima kasih telah menggunakan ATM!\n"); Sleep(1000); return; }
        else { printf("\t\t\t\tPilihan tidak valid!\n"); Sleep(800); }
    }
}

/* ---------- 10. Tiket BUS ---------- */
struct Tkt { char nama[50], tujuan[50], pesan[30], upd[30]; int jml; } tk[MAX];
int nTk = 0;

void tiketBus() {
    char nama[50];
    int i, k, pil;
    while (1) {
        system("cls");
        system("color 3F");
        printf("\t\t\t      PROGRAM TIKET BUS SEDERHANA\n\t\t\t1. Pesan Tiket \n\t\t\t2. Lihat Semua Tiket \n");
        printf("\t\t\t3. Ubah Data Tiket \n\t\t\t4. Batalkan Tiket \n\t\t\t5. Keluar\n");
        pil = (int)bacaInt("\t\t\tPilih menu: ", "Pilihan tidak valid!", 0);
        system("cls");
        if (pil == 1) {
            system("color 2F");
            printf("=== PESAN TIKET BARU ===\n");
            if (nTk >= MAX) { printf("Data sudah penuh!\n"); tunggu(); continue; }
            bacaStr("Masukkan nama penumpang: ", tk[nTk].nama, 50);
            bacaStr("Masukkan tujuan: ", tk[nTk].tujuan, 50);
            tk[nTk].jml = (int)bacaInt("Masukkan jumlah tiket: ", "Input tidak valid! Masukkan jumlah tiket positif.", 1);
            waktu(tk[nTk].pesan);
            strcpy(tk[nTk].upd, tk[nTk].pesan);
            nTk++;
            printf("Tiket berhasil dipesan!\n"); Sleep(1000);
        } else if (pil == 2) {
            system("color 1F");
            printf("=== DAFTAR PENUMPANG ===\n");
            printf("| No | Nama Penumpang  | Tujuan          | Jumlah Tiket    | Waktu Pemesanan             | Terakhir Update             |\n");
            if (!nTk) printf("|                           Belum ada data tiket!                                       |\n");
            for (i = 0; i < nTk; i++)
                printf("| %-2d | %-15s | %-15s | %-15d | %-27s | %-27s |\n", i + 1, tk[i].nama, tk[i].tujuan, tk[i].jml, tk[i].pesan, tk[i].upd);
            printf("\nTekan ENTER untuk kembali..."); getchar();
        } else if (pil == 3) {
            system("color 6F");
            printf("=== UBAH DATA TIKET ===\n");
            bacaStr("Masukkan nama penumpang yang ingin diubah: ", nama, 50);
            for (i = 0; i < nTk && strcmp(tk[i].nama, nama); i++);
            if (i == nTk) printf("Penumpang tidak ditemukan.\n");
            else {
                bacaStr("Masukkan tujuan baru: ", tk[i].tujuan, 50);
                tk[i].jml = (int)bacaInt("Masukkan jumlah tiket baru: ", "Input tidak valid! Masukkan jumlah tiket positif.", 1);
                waktu(tk[i].upd);
                printf("Data berhasil diperbarui!\n");
            }
            Sleep(1200);
        } else if (pil == 4) {
            system("color 4F");
            printf("=== BATALKAN TIKET ===\n");
            bacaStr("Masukkan nama penumpang yang ingin dihapus: ", nama, 50);
            for (i = 0; i < nTk && strcmp(tk[i].nama, nama); i++);
            if (i == nTk) printf("Penumpang tidak ditemukan.\n");
            else {
                for (k = i; k < nTk - 1; k++) tk[k] = tk[k + 1];
                nTk--;
                printf("Tiket berhasil dibatalkan!\n");
            }
            Sleep(1200);
        } else if (pil == 5) { printf("Terima kasih telah menggunakan layanan kami!\n"); Sleep(1000); return; }
        else { printf("Pilihan tidak valid!\n"); Sleep(800); }
    }
}

/* ---------- 11. Hotel ---------- */
struct Tamu { char nama[50], pesan[30], upd[30]; int kamar, lama; } tm_[MAX];
int nTm = 0;

void hotel() {
    char nama[50];
    int i, k, pil;
    while (1) {
        system("cls");
        printf("\t\t\t      PROGRAM HOTEL SEDERHANA\n\t\t\t1. Tambah Tamu \n\t\t\t2. Lihat Semua Tamu \n");
        printf("\t\t\t3. Ubah Lama Menginap \n\t\t\t4. Check-Out / Hapus Tamu \n\t\t\t5. Keluar\n");
        pil = (int)bacaInt("\t\t\tPilih menu: ", "Pilihan tidak valid!", 0);
        system("cls");
        if (pil == 1) {
            printf("=== TAMBAH TAMU BARU ===\n");
            if (nTm >= MAX) { printf("Data sudah penuh!\n"); tunggu(); continue; }
            bacaStr("Masukkan nama tamu: ", tm_[nTm].nama, 50);
            tm_[nTm].kamar = (int)bacaInt("Masukkan nomor kamar: ", "Input tidak valid! Masukkan nomor kamar positif.", 1);
            tm_[nTm].lama = (int)bacaInt("Masukkan lama menginap (hari): ", "Input tidak valid! Masukkan lama menginap positif.", 1);
            waktu(tm_[nTm].pesan);
            strcpy(tm_[nTm].upd, tm_[nTm].pesan);
            nTm++;
            printf("Tamu berhasil ditambahkan!\n"); Sleep(1000);
        } else if (pil == 2) {
            printf("=== DAFTAR TAMU MENGINAP ===\n");
            if (!nTm) printf("Belum ada tamu yang menginap.\n");
            else {
                printf("| No | Nama Tamu       | Kamar    | Lama Menginap   | Waktu Pemesanan             | Terakhir Update             |\n");
                for (i = 0; i < nTm; i++)
                    printf("| %-2d | %-15s | %-8d | %-15d | %-27s | %-27s |\n", i + 1, tm_[i].nama, tm_[i].kamar, tm_[i].lama, tm_[i].pesan, tm_[i].upd);
            }
            tunggu();
        } else if (pil == 3) {
            printf("=== UBAH DATA TAMU ===\n");
            bacaStr("Masukkan nama tamu yang ingin diubah: ", nama, 50);
            for (i = 0; i < nTm && strcmp(tm_[i].nama, nama); i++);
            if (i == nTm) printf("Tamu tidak ditemukan.\n");
            else {
                tm_[i].lama = (int)bacaInt("Masukkan lama menginap baru (hari): ", "Input tidak valid! Masukkan lama menginap positif.", 1);
                waktu(tm_[i].upd);
                printf("Data berhasil diperbarui!\n");
            }
            Sleep(1200);
        } else if (pil == 4) {
            printf("=== CHECK-OUT TAMU ===\n");
            bacaStr("Masukkan nama tamu yang ingin check-out: ", nama, 50);
            for (i = 0; i < nTm && strcmp(tm_[i].nama, nama); i++);
            if (i == nTm) printf("Tamu tidak ditemukan.\n");
            else {
                for (k = i; k < nTm - 1; k++) tm_[k] = tm_[k + 1];
                nTm--;
                printf("Tamu '%s' berhasil check-out!\n", nama);
            }
            Sleep(1200);
        } else if (pil == 5) { printf("Terima kasih telah menggunakan sistem hotel!\n"); Sleep(1000); return; }
        else { printf("Pilihan tidak valid!\n"); Sleep(800); }
    }
}

/* ---------- 12. Penitipan Hewan ---------- */
struct Hwn { char nama[50], jenis[50], titip[30], upd[30]; int lama; } hw[MAX];
int nHw = 0;

void penitipanHewan() {
    char nama[50];
    int i, k, pil;
    while (1) {
        system("cls");
        printf("\t\t\t=== SISTEM PENITIPAN HEWAN ===\n\t\t\t1. Tambah Data \n\t\t\t2. Lihat Data \n");
        printf("\t\t\t3. Ubah Data \n\t\t\t4. Hapus Data \n\t\t\t5. Keluar\n");
        pil = (int)bacaInt("\t\t\tPilih menu: ", "\t\t\tPilihan tidak valid!", 0);
        system("cls");
        if (pil == 1) {
            printf("\t\t\t=== TAMBAH DATA PENITIPAN HEWAN ===\n");
            if (nHw >= MAX) { printf("\t\t\tData penitipan penuh!\n\t\t\tTekan ENTER untuk kembali..."); getchar(); continue; }
            printf("\t\t\tBiaya Penitipan Rp20.000 per hari\n");
            bacaStr("\t\t\tMasukkan nama hewan: ", hw[nHw].nama, 50);
            bacaStr("\t\t\tMasukkan jenis hewan: ", hw[nHw].jenis, 50);
            hw[nHw].lama = (int)bacaInt("\t\t\tMasukkan lama penitipan (hari): ", "\t\t\tInput tidak valid! Masukkan lama penitipan positif.", 1);
            waktu(hw[nHw].titip);
            strcpy(hw[nHw].upd, hw[nHw].titip);
            printf("\t\t\tData '%s' berhasil ditambahkan!\n\t\t\tTotal biaya: Rp%d\n", hw[nHw].nama, hw[nHw].lama * 20000);
            nHw++;
            Sleep(1500);
        } else if (pil == 2) {
            printf("\t\t\t=== DAFTAR HEWAN YANG DITITIPKAN ===\n");
            if (!nHw) printf("Belum ada data penitipan.\n");
            else {
                printf("| No | Nama Hewan      | Jenis Hewan     | Lama Titip (hr) | Waktu Titip                 | Terakhir Update             |\n");
                for (i = 0; i < nHw; i++)
                    printf("| %-2d | %-15s | %-15s | %-15d | %-27s | %-27s |\n", i + 1, hw[i].nama, hw[i].jenis, hw[i].lama, hw[i].titip, hw[i].upd);
            }
            tunggu();
        } else if (pil == 3) {
            printf("\t\t\t=== UBAH DATA PENITIPAN ===\n");
            bacaStr("\t\t\tMasukkan nama hewan yang ingin diubah: ", nama, 50);
            for (i = 0; i < nHw && strcmp(hw[i].nama, nama); i++);
            if (i == nHw) printf("\t\t\tHewan tidak ditemukan!\n");
            else {
                hw[i].lama = (int)bacaInt("\t\t\tMasukkan lama penitipan baru (hari): ", "\t\t\tInput tidak valid! Masukkan lama penitipan positif.", 1);
                waktu(hw[i].upd);
                printf("\t\t\tData '%s' berhasil diperbarui!\n\t\t\tBiaya sekarang: Rp%d\n", hw[i].nama, hw[i].lama * 20000);
            }
            Sleep(1500);
        } else if (pil == 4) {
            printf("\t\t\t=== HAPUS DATA PENITIPAN ===\n");
            bacaStr("\t\t\tMasukkan nama hewan yang ingin dihapus: ", nama, 50);
            for (i = 0; i < nHw && strcmp(hw[i].nama, nama); i++);
            if (i == nHw) printf("\t\t\tData tidak ditemukan!\n");
            else {
                for (k = i; k < nHw - 1; k++) hw[k] = hw[k + 1];
                nHw--;
                printf("\t\t\tData '%s' berhasil dihapus!\n", nama);
            }
            Sleep(1200);
        } else if (pil == 5) { printf("\t\t\tTerima kasih telah menggunakan layanan penitipan!\n"); Sleep(1000); return; }
        else { printf("\t\t\tPilihan tidak valid!\n"); Sleep(800); }
    }
}

/* ---------- menu utama ---------- */
int main() {
    int pil;
    login();
    loading();
    while (1) {
        system("cls");
        system("color 1f");
        printf("\n\t\t\t\t\t*******************************************************\n");
        printf("\t\t\t\t\t*                      KELOMPOK                       *\n");
        printf("\t\t\t\t\t*                       Menu :                        *\n");
        printf("\t\t\t\t\t* 1. Rumah Pola                                       *\n");
        printf("\t\t\t\t\t* 2. Restaurant                                       *\n");
        printf("\t\t\t\t\t* 3. Batu Gunting Kertas                              *\n");
        printf("\t\t\t\t\t* 4. Bendera                                          *\n");
        printf("\t\t\t\t\t* 5. Data Mahasiswa                                   *\n");
        printf("\t\t\t\t\t* 6. Author                                           *\n");
        printf("\t\t\t\t\t* 7. Exit                                             *\n");
        printf("\t\t\t\t\t*******************************************************\n");
        printf("\t\t\t\t\tPilihan : ");
        char b[20];
        fgets(b, sizeof b, stdin);
        pil = atoi(b);
        printf("\t\t\t\t\t\tLoading");
        for (int i = 0; i < 3; i++) { Sleep(300); printf("."); }
        switch (pil) {
            case 1: rumahPola(); break;
            case 2: restaurant(); break;
            case 3: bgk(); break;
            case 4: bendera(); break;
            case 5: dataMahasiswa(); break;
            case 6: author(); break;
            case 7: keluar(); break;
            default: printf("\n\t\t\t\t\tPilihan tidak tersedia, coba lagi.\n"); Sleep(1200);
        }
    }
    return 0;
}