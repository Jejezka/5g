#include "helper.h"

void rumahPola() {
    char pil[10], bahan[5], b, c;
    int t, i, j;
    do {
        system("cls");
        system("color 2f");
        printf("||                 RUMAH POLA                 ||\n\n");
        t = (int)bacaInt("\tTentukan Tinggi     : ", 3);
        printf("\tMasukan Bahan Rumah : ");
        bacaStr(bahan, 5);
        if (strlen(bahan) > 0) {
            b = bahan[0];
        } else {
            b = '*';
        }
        printf("\n");
        for (i = 1; i <= t; i++) {
            printf("\t");
            for (j = 0; j < t - i; j++) printf(" ");
            for (j = 0; j < 2 * i - 1; j++) printf("%c", b);
            printf("\n");
        }
        for (i = 0; i < t / 2 + 1; i++) {
            printf("\t ");
            for (j = 0; j < 2 * t - 3; j++) {
                if (j >= t - 2 && j <= t - 1 && i >= t / 2 - 1) {
                    printf(" ");
                } else {
                    printf("%c", b);
                }
            }
            printf("\n");
        }
        do {
            printf("\nU: Ulang\nX: Exit\nPilihan: ");
            bacaStr(pil, 10);
            c = toupper(pil[0]);
        } while (c != 'U' && c != 'X');
    } while (c == 'U');
}