#include "helper.h"

void bgk() {
    char in[10], lagi[10], c;
    const char *nk[] = {"", "Batu", "Kertas", "Gunting"}; // Indeks 1-3 untuk nama pilihan
    int p, k; // p = pilihan pemain, k = pilihan komputer

    srand((unsigned)time(NULL)); // Mengacak seed berdasarkan waktu agar hasil rand() selalu berubah

    do { // Loop satu ronde permainan
        system("cls");
        system("color 3f"); // Latar biru muda/aqua, teks putih
        printf("=== BATU GUNTING KERTAS ===\n1. Batu  2. Kertas  3. Gunting  9. Keluar\n");
        printf("Kamu mau pake apa? : ");
        bacaStr(in, 10);
        p = atoi(in); // Ubah teks input menjadi angka bulat (int)

        if (p == 9) { // Jika user pilih 9, keluar dari fungsi bgk()
            printf("Terima Kasih Telah Bermain :D\n");
            Sleep(1000);
            return;
        }

        if (p < 1 || p > 3) { // Validasi jika input bukan 1, 2, atau 3
            printf("Pilihan tidak valid!\n");
            Sleep(800);
            c = 'y'; // Supaya langsung lanjut ke ronde berikutnya
        } else {
            k = rand() % 3 + 1; // Komputer memilih angka acak 1, 2, atau 3
            printf("Komputer: %s!\n", nk[k]);

            // Aturan menang: Batu(1) kalahkan Gunting(3), Kertas(2) kalahkan Batu(1), Gunting(3) kalahkan Kertas(2)
            if (p == k) {
                printf("Yahh... Seri nih...\n");
            } else if ((p == 1 && k == 3) || (p == 2 && k == 1) || (p == 3 && k == 2)) {
                printf("Anda Menang...\n");
            } else {
                printf("Anda kalah...\n");
            }

            // Tanya apakah mau main lagi
            do {
                printf("Mau main lagi? (y/t): ");
                bacaStr(lagi, 10);
                c = tolower(lagi[0]); // Ubah ke huruf kecil agar 'Y' dan 'y' sama-sama terbaca
            } while (c != 'y' && c != 't');
        }
    } while (c == 'y');
}