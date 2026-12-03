#include "helper.h"

// Membuat memori asli untuk array mhs dan penghitung jumlah data nMhs
struct Mhs mhs[MAX];
int nMhs = 0;

void dataMahasiswa() {
    char nama[50], b[30];
    int i, j, pil = 0, n;
    float v;

    while (pil != 5) { // Ulangi menu data mahasiswa sampai user memilih 5 (Keluar)
        system("cls");
        system("color 5f"); // Latar ungu, teks putih
        printf("\t\t\t=== DATA NILAI MAHASISWA ===\n\t\t\t1. Tambah  2. Lihat  3. Update  4. Hapus  5. Keluar\n");
        pil = (int)bacaInt("\t\t\tPilih menu: ", 0);
        system("cls");

        switch (pil) {
            case 1: // TAMBAH DATA (Create)
                if (nMhs >= MAX) {
                    printf("\t\t\tPenuh!\n");
                    tunggu();
                } else {
                    n = (int)bacaInt("\t\t\tJumlah mahasiswa: ", 1);
                    for (i = 0; i < n && nMhs < MAX; i++) {
                        printf("\t\t\tNama ke-%d: ", nMhs + 1);
                        bacaStr(mhs[nMhs].nama, 50);

                        // Nilai harus angka antara 0 sampai 100
                        do {
                            printf("\t\t\tNilai (0-100): ");
                            bacaStr(b, 30);
                            v = atof(b); // Ubah teks menjadi bilangan desimal (float)
                        } while (!isdigit(b[0]) || v < 0 || v > 100);

                        mhs[nMhs].nilai = v;
                        waktu(mhs[nMhs].wkt); // Catat waktu input
                        nMhs++; // Tambah jumlah data tersimpan
                    }
                    printf("\t\t\tBerhasil ditambahkan!\n");
                    Sleep(1000);
                }
                break;

            case 2: // LIHAT DATA (Read)
                if (nMhs == 0) {
                    printf("\t\t\tBelum ada data!\n");
                } else {
                    for (i = 0; i < nMhs; i++) {
                        printf("\t\t\t%d. %-18s | %.2f | %s\n", i + 1, mhs[i].nama, mhs[i].nilai, mhs[i].wkt);
                    }
                }
                tunggu();
                break;

            case 3: // UPDATE NILAI (Update)
                printf("\t\t\tNama diupdate: ");
                bacaStr(nama, 50);
                i = 0;
                // Cari data dengan nama yang cocok menggunakan pencarian berurutan (linear search)
                while (i < nMhs && strcmp(mhs[i].nama, nama) != 0) i++;

                if (i == nMhs) {
                    printf("\t\t\tTidak ditemukan.\n");
                } else {
                    printf("\t\t\tNilai baru: ");
                    bacaStr(b, 30);
                    mhs[i].nilai = atof(b);
                    waktu(mhs[i].wkt); // Perbarui waktu terakhir diupdate
                    printf("\t\t\tDiupdate!\n");
                }
                Sleep(1000);
                break;

            case 4: // HAPUS DATA (Delete)
                printf("\t\t\tNama dihapus: ");
                bacaStr(nama, 50);
                i = 0;
                while (i < nMhs && strcmp(mhs[i].nama, nama) != 0) i++;

                if (i == nMhs) {
                    printf("\t\t\tTidak ditemukan.\n");
                } else {
                    // Geser elemen setelah indeks 'i' ke kiri agar tidak ada lubang kosong di array
                    for (j = i; j < nMhs - 1; j++) mhs[j] = mhs[j + 1];
                    nMhs--; // Kurangi jumlah data tersimpan
                    printf("\t\t\tDihapus!\n");
                }
                Sleep(1000);
                break;

            case 5: // KELUAR DARI MENU DATA MAHASISWA
                Sleep(800);
                break;

            default:
                printf("\t\t\tPilihan tidak valid!\n");
                Sleep(800);
                break;
        }
    }
}