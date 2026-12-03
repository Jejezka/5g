#include "helper.h"

void restaurant() {
    // Indeks 1-5 untuk makanan, indeks 6-10 untuk minuman (indeks 0 dikosongkan agar nomor menu pas 1-10)
    const char *nm[11] = {"", "Nasi Goreng", "Mie Goreng", "Cap Cay", "Ayam Bakar", "Ikan Bakar",
                          "Air Mineral", "Es Teh", "Es Jeruk", "Soda Gembira", "Es Kelapa"};
    int hg[11] = {0, 15000, 10000, 12000, 20000, 25000, 5000, 4000, 6000, 15000, 10000};
    int jml[11] = {0}; // Menyimpan jumlah porsi yang dipesan untuk tiap nomor menu (awal 0 semua)
    int i, no, selesai = 0; // selesai = 0 berarti masih di menu resto, 1 berarti selesai/keluar
    long total, bayar;
    char buf[30];

    while (selesai == 0) {
        system("cls");
        system("color 4f"); // Latar merah, teks putih
        printf("\t\t Selamat datang di Restaurant kami \n\t\tSilahkan pilih menu yang anda inginkan:\n\n");
        printf("|NO.|  MAKANAN      |    HARGA    | |NO.|  MINUMAN      |   HARGA     |\n");

        // Cetak 5 baris: kolom kiri menu 1-5, kolom kanan menu 6-10
        for (i = 1; i <= 5; i++) {
            printf("|%-3d|  %-12s |  Rp %-7d | |%-3d|  %-12s |  Rp %-7d |\n",
                   i, nm[i], hg[i], i + 5, nm[i + 5], hg[i + 5]);
        }

        printf("\n55. Struck Pembayaran\n44. Reset Pilihan\n99. Keluar\n");
        no = (int)bacaInt("Masukkan No Menu Yang Diinginkan   : ", 0);

        if (no >= 1 && no <= 10) { // Pilih menu makanan/minuman
            printf("%d. %s\n", no, nm[no]);
            // Tambahkan jumlah pesanan ke jumlah yang sudah ada sebelumnya
            jml[no] = jml[no] + (int)bacaInt("Jumlah Pesanan  : ", 1);
        } else if (no == 44) { // Reset semua pesanan jadi 0
            for (i = 0; i < 11; i++) jml[i] = 0;
        } else if (no == 55) { // Hitung total, proses bayar, lalu cetak struk
            total = 0;
            printf("\nPESANAN  MAKANAN & MINUMAN\nNama pesanan   | Harga | Jumlah  | Total\n");

            for (i = 1; i <= 10; i++) {
                if (jml[i] > 0) { // Hanya tampilkan item yang dipesan (jumlah > 0)
                    printf("%-13s | Rp. %-6d | %-5d | Rp.%d\n", nm[i], hg[i], jml[i], hg[i] * jml[i]);
                    total = total + (long)hg[i] * jml[i];
                }
            }
            printf("Total harga Adalah = Rp%ld,-\n", total);

            // Ulangi minta uang bayar jika uangnya masih kurang dari total belanja
            do {
                bayar = bacaInt("Masukkan Uang bayar= ", 0);
                if (bayar < total) printf("Uang Anda Tidak Cukup!\n");
            } while (bayar < total);

            printf("Kembalian = Rp.%ld\n", bayar - total);
            tunggu();
            system("cls");
            waktu(buf); // Ambil waktu transaksi saat struk dicetak

            printf("| Restaurant Kami - TR ASDOS H |\n");
            for (i = 1; i <= 10; i++) {
                if (jml[i] > 0) {
                    printf("| %-14s | %-3d | Rp.%-8d |\n", nm[i], jml[i], hg[i] * jml[i]);
                }
            }
            printf("| Total: Rp.%ld | Bayar: Rp.%ld | Kembali: Rp.%ld\n| Waktu: %s\n",
                   total, bayar, bayar - total, buf);
            tunggu();
            selesai = 1; // Selesai transaksi, keluar dari loop restoran
        } else if (no == 99) { // Keluar dari menu restoran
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