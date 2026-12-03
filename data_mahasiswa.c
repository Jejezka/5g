#include "helper.h"

struct Mhs mhs[MAX];
int nMhs = 0;

void dataMahasiswa() {
    char nama[50], b[30];
    int i, j, pil = 0, n;
    float v;
    while (pil != 5) {
        system("cls");
        system("color 5f");
        printf("\t\t\t=== DATA NILAI MAHASISWA ===\n\t\t\t1. Tambah  2. Lihat  3. Update  4. Hapus  5. Keluar\n");
        pil = (int)bacaInt("\t\t\tPilih menu: ", 0);
        system("cls");
        switch (pil) {
            case 1:
                if (nMhs >= MAX) {
                    printf("\t\t\tPenuh!\n");
                    tunggu();
                } else {
                    n = (int)bacaInt("\t\t\tJumlah mahasiswa: ", 1);
                    for (i = 0; i < n && nMhs < MAX; i++) {
                        printf("\t\t\tNama ke-%d: ", nMhs + 1);
                        bacaStr(mhs[nMhs].nama, 50);
                        do {
                            printf("\t\t\tNilai (0-100): ");
                            bacaStr(b, 30);
                            v = atof(b);
                        } while (!isdigit(b[0]) || v < 0 || v > 100);
                        mhs[nMhs].nilai = v;
                        waktu(mhs[nMhs].wkt);
                        nMhs++;
                    }
                    printf("\t\t\tBerhasil ditambahkan!\n");
                    Sleep(1000);
                }
                break;
            case 2:
                if (nMhs == 0) {
                    printf("\t\t\tBelum ada data!\n");
                } else {
                    for (i = 0; i < nMhs; i++) {
                        printf("\t\t\t%d. %-18s | %.2f | %s\n", i + 1, mhs[i].nama, mhs[i].nilai, mhs[i].wkt);
                    }
                }
                tunggu();
                break;
            case 3:
                printf("\t\t\tNama diupdate: ");
                bacaStr(nama, 50);
                i = 0;
                while (i < nMhs && strcmp(mhs[i].nama, nama) != 0) i++;
                if (i == nMhs) {
                    printf("\t\t\tTidak ditemukan.\n");
                } else {
                    printf("\t\t\tNilai baru: ");
                    bacaStr(b, 30);
                    mhs[i].nilai = atof(b);
                    waktu(mhs[i].wkt);
                    printf("\t\t\tDiupdate!\n");
                }
                Sleep(1000);
                break;
            case 4:
                printf("\t\t\tNama dihapus: ");
                bacaStr(nama, 50);
                i = 0;
                while (i < nMhs && strcmp(mhs[i].nama, nama) != 0) i++;
                if (i == nMhs) {
                    printf("\t\t\tTidak ditemukan.\n");
                } else {
                    for (j = i; j < nMhs - 1; j++) mhs[j] = mhs[j + 1];
                    nMhs--;
                    printf("\t\t\tDihapus!\n");
                }
                Sleep(1000);
                break;
            case 5:
                Sleep(800);
                break;
            default:
                printf("\t\t\tPilihan tidak valid!\n");
                Sleep(800);
                break;
        }
    }
}