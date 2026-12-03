#ifndef HELPER_H // Mencegah file header ini dibaca dua kali saat di-compile
#define HELPER_H

#include <stdio.h>    // Untuk input-output dasar seperti printf, scanf, fgets
#include <stdlib.h>   // Untuk fungsi umum seperti atoi, srand, rand
#include <string.h>   // Untuk manipulasi teks/string seperti strcmp, strcpy, strlen
#include <time.h>     // Untuk mengambil waktu sistem dan angka acak
#include <ctype.h>    // Untuk cek/ubah huruf seperti toupper, tolower, isdigit
#include <conio.h>    // Khusus Windows: untuk _getch() agar karakter password bisa disensor
#include <windows.h>  // Khusus Windows: untuk Sleep() (jeda waktu) dan system()

#define MAX 100 // Batas maksimal data yang bisa disimpan di array

// Struct (struktur data) untuk menyimpan 1 data mahasiswa sekaligus
struct Mhs {
    char nama[50]; // Menyimpan nama mahasiswa (maksimal 49 karakter + '\0')
    float nilai;   // Menyimpan nilai mahasiswa (bisa koma/desimal)
    char wkt[30];  // Menyimpan waktu saat data dibuat/diupdate
};

// "extern" artinya variabel ini dideklarasikan di sini, tapi ruang memorinya dibuat di data_mahasiswa.c
extern struct Mhs mhs[MAX];
extern int nMhs;

// Menjeda layar sampai user menekan ENTER agar output tidak langsung hilang
void tunggu() {
    char b[10]; // Penampung sementara untuk membaca tombol ENTER
    printf("\nTekan ENTER untuk kembali...");
    fgets(b, sizeof(b), stdin); // Menunggu user menekan ENTER
}

// Membaca teks dengan aman lalu menghapus karakter '\n' (Enter) di ujungnya
void bacaStr(char s[], int n) {
    int p;
    fgets(s, n, stdin); // Baca sampai n-1 karakter atau sampai ketemu Enter
    p = strlen(s);      // Hitung panjang teks yang baru dibaca
    // Jika karakter terakhir adalah Enter ('\n'), ganti jadi '\0' (penanda akhir string)
    if (p > 0 && s[p - 1] == '\n') {
        s[p - 1] = '\0';
    }
}

// Membaca angka bulat (long) dan memastikan nilainya tidak kurang dari 'min'
long bacaInt(const char p[], long min) {
    char b[30];
    long v;
    int ok = 0; // 0 = belum valid, 1 = sudah valid

    while (ok == 0) { // Ulangi terus selama input belum valid
        printf("%s", p); // Tampilkan pesan perintah (misal: "Pilihan : ")
        if (scanf("%ld", &v) == 1) { // Cek apakah user benar-benar mengetik angka
            getchar(); // Buang sisa karakter Enter dari buffer input
            if (v >= min) {
                ok = 1; // Angka memenuhi syarat minimum, keluar dari loop
            } else {
                printf("Input tidak valid!\n");
            }
        } else {
            // Kalau user mengetik huruf/simbol padahal diminta angka, buang inputnya
            bacaStr(b, 30);
            printf("Input tidak valid!\n");
        }
    }
    return v; // Kembalikan angka yang sudah valid
}

// Mengambil tanggal dan jam komputer sekarang ke dalam array 's'
void waktu(char s[]) {
    time_t t = time(NULL); // Ambil waktu detik saat ini dari sistem
    // Format waktu menjadi: tanggal-bulan-tahun jam:menit:detik
    strftime(s, 30, "%d-%m-%Y %H:%M:%S", localtime(&t));
}

// Menampilkan animasi loading persentase (0% sampai 100%) dengan simbol berputar
void loading() {
    int i;
    char sp[] = "|/-\\"; // Simbol putar (backslash ditulis '\\' karena '\' karakter khusus)
    system("cls"); // Bersihkan layar konsol

    for (i = 0; i <= 100; i = i + 5) { // Naik 5 setiap langkah sampai 100
        // '\r' mengembalikan kursor ke awal baris yang sama agar teks tertimpa rapi
        printf("\r\t\t\t\tLoading : %3d %c", i, sp[(i / 5) % 4]);
        fflush(stdout); // Paksa tampilkan teks langsung tanpa menunggu Enter
        Sleep(80);      // Jeda 80 milidetik
    }
    Sleep(250);
    printf("\n");
}

// Halaman login dengan password yang disensor menjadi '*'
int login() {
    char u[30], p[30], ch;
    int i, sukses = 0;

    system("color 8f"); // Ubah warna konsol (8 = abu-abu, f = putih terang)
    system("cls");
    printf("\t\t\t\tSELAMAT DATANG DI TUGAS RANCANG KELOMPOK\n\n");

    while (sukses == 0) { // Terus minta login sampai username & password benar
        printf("\t\t\t\tUSERNAME : ");
        bacaStr(u, 30); // Baca username

        printf("\t\t\t\tPASSWORD : ");
        i = 0;
        ch = 0;
        while (ch != 13) { // 13 = kode ASCII tombol ENTER (selesai mengetik password)
            ch = _getch(); // Ambil 1 karakter langsung tanpa menampilkannya di layar
            if (ch == 8 && i > 0) { // 8 = kode ASCII BACKSPACE, pastikan masih ada huruf yang bisa dihapus
                i--;            // Mundurkan posisi huruf terakhir
                printf("\b \b"); // Mundur 1 spasi, timpa '*' dengan spasi, lalu mundur lagi
            } else if (ch != 13 && ch != 8 && i < 29) { // Karakter biasa (bukan Enter/Backspace)
                p[i] = ch; // Simpan karakter asli ke array password 'p'
                i++;       // Geser indeks ke slot berikutnya
                printf("*"); // Tampilkan bintang di layar sebagai sensor
            }
        }
        p[i] = '\0'; // Tutup string password dengan karakter null terminator
        printf("\n");

        // strcmp == 0 artinya kedua teks sama persis
        if (strcmp(u, "admin") == 0 && strcmp(p, "123") == 0) {
            printf("\t\t\t\tLogin Berhasil\n");
            Sleep(800);
            sukses = 1; // Ubah jadi 1 agar keluar dari loop while
        } else {
            printf("\t\t\t\tUsername/Password Salah. Coba lagi.\n\n");
            Sleep(1000);
        }
    }
    return sukses;
}

#endif