#include "helper.h"

void bgk() {
    char in[10], lagi[10], c;
    const char *nk[] = {"", "Batu", "Kertas", "Gunting"};
    int p, k;
    srand((unsigned)time(NULL));
    do {
        system("cls");
        system("color 3f");
        printf("=== BATU GUNTING KERTAS ===\n1. Batu  2. Kertas  3. Gunting  9. Keluar\n");
        printf("Kamu mau pake apa? : ");
        bacaStr(in, 10);
        p = atoi(in);
        if (p == 9) {
            printf("Terima Kasih Telah Bermain :D\n");
            Sleep(1000);
            return;
        }
        if (p < 1 || p > 3) {
            printf("Pilihan tidak valid!\n");
            Sleep(800);
            c = 'y';
        } else {
            k = rand() % 3 + 1;
            printf("Komputer: %s!\n", nk[k]);
            if (p == k) {
                printf("Yahh... Seri nih...\n");
            } else if ((p == 1 && k == 3) || (p == 2 && k == 1) || (p == 3 && k == 2)) {
                printf("Anda Menang...\n");
            } else {
                printf("Anda kalah...\n");
            }
            do {
                printf("Mau main lagi? (y/t): ");
                bacaStr(lagi, 10);
                c = tolower(lagi[0]);
            } while (c != 'y' && c != 't');
        }
    } while (c == 'y');
}