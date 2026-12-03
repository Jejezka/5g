#include "helper.h"

// Deklarasi fungsi dari file .c lain agar main.c tahu fungsi tersebut ada
void rumahPola();
void bgk();
void bendera();
void author();
void keluar();
void restaurant();
void dataMahasiswa();

int main() { // Program C selalu mulai berjalan dari fungsi main()
    int pil = 0, i;

    login();   // 1. Cek username & password dulu
    loading(); // 2. Tampilkan animasi loading setelah login berhasil

    while (pil != 5) { // 3. Tampilkan menu utama terus-menerus sampai pilih 5 (Exit)
        system("cls");
        system("color 1f"); // Latar biru tua, teks putih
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

        // Animasi titik loading singkat sebelum masuk ke fitur yang dipilih
        printf("\t\t\t\t\t\tLoading");
        for (i = 0; i < 3; i++) {
            Sleep(300);
            printf(".");
        }
        printf("\n");

        // Percabangan switch untuk menjalankan fungsi sesuai nomor pilihan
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

    return 0; // Menandakan program berakhir normal
}