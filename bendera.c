#include "helper.h"

void bendera() {
    int t, i, j, lebar;
    system("cls");
    printf("= Bendera =\n\n");

    // Tinggi minimal 1
    t = (int)bacaInt("Masukkan tinggi bendera: ", 1);
    lebar = t * 3; // Lebar dibuat 3 kali tinggi

    // Total baris = t * 2 (bagian atas merah, bagian bawah putih)
    for (i = 0; i < t * 2; i++) {
        printf("\t");
        if (i < t) {
            system("color 4f"); // Bagian atas: warna merah
        } else {
            system("color 70"); // Bagian bawah: warna putih
        }
        for (j = 0; j < lebar; j++) printf(" "); // Cetak spasi selebar bendera
        printf("\n");
    }

    system("color 1f"); // Kembalikan warna konsol ke biru tua sebelum kembali ke menu utama
    tunggu();
}