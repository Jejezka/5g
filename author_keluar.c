#include "helper.h"

// Menampilkan identitas pembuat program (silakan ganti nama & NIM sesuai kelompokmu)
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

// Menampilkan pesan penutup dan hitung mundur 5 detik sebelum keluar
void keluar() {
    int i;
    system("cls");
    printf("\n\n\t\t\t\tTERIMA KASIH KAKAK\n\t\t\t\t#FTI UKSW 2024\n\n");

    for (i = 5; i >= 1; i--) { // Hitung mundur dari 5 ke 1
        printf("\rClosing in %d seconds", i);
        fflush(stdout);
        Sleep(1000); // Tunggu 1 detik (1000 ms)
    }
    printf("\n");
}