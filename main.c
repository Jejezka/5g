#include "helper.h"

void rumahPola();
void bgk();
void bendera();
void author();
void keluar();
void restaurant();
void dataMahasiswa();

int main() {
    int pil = 0, i;
    login();
    loading();
    while (pil != 5) {
        system("cls");
        system("color 1f");
        printf("\n\t\t\t\t\t*****************************************\n");
        printf("\t\t\t\t\t*                MENU UTAMA             *\n");
        printf("\t\t\t\t\t* 1. Rumah Pola (Wajib)                 *\n");
        printf("\t\t\t\t\t* 2. Batu Gunting Kertas (Wajib)        *\n");
        printf("\t\t\t\t\t* 3. Bendera (Wajib)                    *\n");
        printf("\t\t\t\t\t* 4. Author (Wajib)                     *\n");
        printf("\t\t\t\t\t* 5. Exit (Wajib)                       *\n");
        printf("\t\t\t\t\t* 6. Restaurant (Wajib Kelompok)        *\n");
        printf("\t\t\t\t\t* 7. Data Mahasiswa (Wajib Kelompok)    *\n");
        printf("\t\t\t\t\t*****************************************\n");
        pil = (int)bacaInt("\t\t\t\t\tPilihan : ", 0);
        printf("\t\t\t\t\t\tLoading");
        for (i = 0; i < 3; i++) {
            Sleep(300);
            printf(".");
        }
        printf("\n");
        switch (pil) {
            case 1: rumahPola(); break;
            case 2: bgk(); break;
            case 3: bendera(); break;
            case 4: author(); break;
            case 5: keluar(); break;
            case 6: restaurant(); break;
            case 7: dataMahasiswa(); break;
            default:
                printf("\n\t\t\t\t\tPilihan tidak tersedia, coba lagi.\n");
                Sleep(1200);
                break;
        }
    }
    return 0;
}