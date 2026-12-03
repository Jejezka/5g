#include "helper.h"

void author() {
    system("cls");
    printf("\t\t\t\t================= THE AUTHOR ===================\n");
    printf("\t\t\t\tNAMA \t: Pria Solo \n\t\t\t\tNIM \t: 672024001\n");
    printf("\t\t\t\tNAMA \t: Presiden Gemoy \n\t\t\t\tNIM \t: 672025001\n");
    printf("\t\t\t\tNAMA \t: Fufufufafa \n\t\t\t\tNIM \t: 672026001\n");
    printf("\t\t\t\tNAMA \t: Bukamn Buzzer \n\t\t\t\tNIM \t: 672027001\n");
    printf("\t\t\t\tNAMA \t: loh ternyta ada dua \n\t\t\t\tNIM \t: 672027002\n");
    printf("\t\t\t\t================= THE AUTHOR ===================\n");
    tunggu();
}

void keluar() {
    int i;
    system("cls");
    printf("\n\n\t\t\t\tTERIMA KASIH KAKAK\n\t\t\t\t#FTI UKSW 2024\n\n");
    for (i = 5; i >= 1; i--) {
        printf("\rClosing in %d seconds", i);
        fflush(stdout);
        Sleep(1000);
    }
    printf("\n");
}