#include "helper.h"

void restaurant() {
    const char *nm[11] = {"", "Nasi Goreng", "Mie Goreng", "Cap Cay", "Ayam Bakar", "Ikan Bakar",
                          "Air Mineral", "Es Teh", "Es Jeruk", "Soda Gembira", "Es Kelapa"};
    int hg[11] = {0, 15000, 10000, 12000, 20000, 25000, 5000, 4000, 6000, 15000, 10000};
    int jml[11] = {0}, i, no, selesai = 0;
    long total, bayar;
    char buf[30];

    while (selesai == 0) {
        system("cls");
        system("color 4f");
        printf("\t\t Selamat datang di Restaurant kami \n\t\tSilahkan pilih menu yang anda inginkan:\n\n");
        printf("|NO.|  MAKANAN      |    HARGA    | |NO.|  MINUMAN      |   HARGA     |\n");
        for (i = 1; i <= 5; i++) {
            printf("|%-3d|  %-12s |  Rp %-7d | |%-3d|  %-12s |  Rp %-7d |\n",
                   i, nm[i], hg[i], i + 5, nm[i + 5], hg[i + 5]);
        }
        printf("\n55. Struck Pembayaran\n44. Reset Pilihan\n99. Keluar\n");
        no = (int)bacaInt("Masukkan No Menu Yang Diinginkan   : ", 0);

        if (no >= 1 && no <= 10) {
            printf("%d. %s\n", no, nm[no]);
            jml[no] = jml[no] + (int)bacaInt("Jumlah Pesanan  : ", 1);
        } else if (no == 44) {
            for (i = 0; i < 11; i++) jml[i] = 0;
        } else if (no == 55) {
            total = 0;
            printf("\nPESANAN  MAKANAN & MINUMAN\nNama pesanan   | Harga | Jumlah  | Total\n");
            for (i = 1; i <= 10; i++) {
                if (jml[i] > 0) {
                    printf("%-13s | Rp. %-6d | %-5d | Rp.%d\n", nm[i], hg[i], jml[i], hg[i] * jml[i]);
                    total = total + (long)hg[i] * jml[i];
                }
            }
            printf("Total harga Adalah = Rp%ld,-\n", total);
            do {
                bayar = bacaInt("Masukkan Uang bayar= ", 0);
                if (bayar < total) printf("Uang Anda Tidak Cukup!\n");
            } while (bayar < total);

            printf("Kembalian = Rp.%ld\n", bayar - total);
            tunggu();
            system("cls");
            waktu(buf);
            printf("| Restaurant Kami - TR ASDOS H |\n");
            for (i = 1; i <= 10; i++) {
                if (jml[i] > 0) {
                    printf("| %-14s | %-3d | Rp.%-8d |\n", nm[i], jml[i], hg[i] * jml[i]);
                }
            }
            printf("| Total: Rp.%ld | Bayar: Rp.%ld | Kembali: Rp.%ld\n| Waktu: %s\n",
                   total, bayar, bayar - total, buf);
            tunggu();
            selesai = 1;
        } else if (no == 99) {
            printf("Yakin keluar? (y/t): ");
            bacaStr(buf, 30);
            if (tolower(buf[0]) == 'y') {
                printf("Terima kasih!\n");
                tunggu();
                selesai = 1;
            }
        } else {
            printf("Pilihan menu tidak tersedia!\n");
            Sleep(800);
        }
    }
}