#include "helper.h"

void bendera() {
    int t, i, j, lebar;
    system("cls");
    printf("= Bendera =\n\n");
    t = (int)bacaInt("Masukkan tinggi bendera: ", 1);
    lebar = t * 3;
    for (i = 0; i < t * 2; i++) {
        printf("\t");
        if (i < t) {
            system("color 4f");
        } else {
            system("color 70");
        }
        for (j = 0; j < lebar; j++) printf(" ");
        printf("\n");
    }
    system("color 1f");
    tunggu();
}