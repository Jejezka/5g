#include "helper.h" // Memakai fungsi bantu dari helper.h

void rumahPola() {
    char pil[10], bahan[5], b, c;
    int t, i, j;

    do { // Mengulang seluruh gambar rumah jika user memilih 'U'
        system("cls");
        system("color 2f"); // Latar hijau, teks putih
        printf("||                 RUMAH POLA                 ||\n\n");

        // Tinggi minimal 3 agar bentuk atap, badan, dan pintu terlihat jelas
        t = (int)bacaInt("\tTentukan Tinggi     : ", 3);

        printf("\tMasukan Bahan Rumah : ");
        bacaStr(bahan, 5);
        // Ambil karakter pertama sebagai bahan rumah; jika kosong, pakai '*'
        if (strlen(bahan) > 0) {
            b = bahan[0];
        } else {
            b = '*';
        }
        printf("\n");

        // Bagian 1: Cetak atap segitiga (baris ke-1 sampai ke-t)
        for (i = 1; i <= t; i++) {
            printf("\t");
            for (j = 0; j < t - i; j++) printf(" ");          // Spasi rata tengah atap
            for (j = 0; j < 2 * i - 1; j++) printf("%c", b); // Lebar ganjil: 1, 3, 5, ...
            printf("\n");
        }

        // Bagian 2: Cetak badan rumah + lubang pintu di bagian tengah bawah
        for (i = 0; i < t / 2 + 1; i++) {
            printf("\t ");
            for (j = 0; j < 2 * t - 3; j++) {
                // Area pintu berada di kolom tengah bawah (cetak spasi kosong)
                if (j >= t - 2 && j <= t - 1 && i >= t / 2 - 1) {
                    printf(" ");
                } else {
                    printf("%c", b);
                }
            }
            printf("\n");
        }

        // Tanya user: mau ulang (U) atau keluar ke menu utama (X)
        do {
            printf("\nU: Ulang\nX: Exit\nPilihan: ");
            bacaStr(pil, 10);
            c = toupper(pil[0]); // Ubah huruf kecil jadi huruf besar (misal 'u' -> 'U')
        } while (c != 'U' && c != 'X');

    } while (c == 'U');
}