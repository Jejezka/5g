#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <conio.h>
#include <windows.h>

#define MAX 100 // Konstanta batas maksimal data mahasiswa yang dapat disimpan

// Deklarasi prototipe fungsi yang akan digunakan dalam program
void tunggu();
void bacaStr(char s[], int n);
long bacaInt(const char p[], long min);
void waktu(char s[]);
void loading();
int login();
void rumahPola();
void bgk();
void bendera();
void author();
void keluar();
void restaurant();
void dataMahasiswa();

// Struktur data (struct) untuk menyimpan informasi mahasiswa
struct Mhs {
    char nama[50];
    float nilai;
    char wkt[30];
};
struct Mhs mhs[MAX]; // Array of struct untuk menampung data hingga 100 mahasiswa
int nMhs = 0;        // Penghitung jumlah data mahasiswa yang saat ini tersimpan

// Fungsi untuk menjeda layar hingga pengguna menekan tombol ENTER
void tunggu() {
    char b[10];
    printf("\nTekan ENTER untuk kembali...");
    fgets(b, sizeof(b), stdin);
}

// Fungsi untuk membaca input string dengan aman dan menghapus karakter newline ('\n') di akhir
void bacaStr(char s[], int n) {
    int p;
    fgets(s, n, stdin);
    p = strlen(s);
    if (p > 0 && s[p - 1] == '\n') {
        s[p - 1] = '\0';
    }
}

// Fungsi untuk membaca dan memvalidasi input bilangan bulat agar >= batas minimum (min)
long bacaInt(const char p[], long min) {
    char b[30];
    long v;
    int ok = 0;
    while (ok == 0) {
        printf("%s", p);
        if (scanf("%ld", &v) == 1) {
            getchar(); // Membersihkan sisa karakter newline dari buffer
            if (v >= min) {
                ok = 1;
            } else {
                printf("Input tidak valid!\n");
            }
        } else {
            bacaStr(b, 30); // Membuang input non-angka yang salah
            printf("Input tidak valid!\n");
        }
    }
    return v;
}

// Fungsi untuk mengambil waktu dan tanggal sistem saat ini dalam format "DD-MM-YYYY HH:MM:SS"
void waktu(char s[]) {
    time_t t = time(NULL);
    strftime(s, 30, "%d-%m-%Y %H:%M:%S", localtime(&t));
}

// Fungsi untuk menampilkan animasi persentase loading dengan ikon berputar
void loading() {
    int i;
    char sp[] = "|/-\\";
    system("cls");
    for (i = 0; i <= 100; i = i + 5) {
        printf("\r\t\t\t\tLoading : %3d %c", i, sp[(i / 5) % 4]);
        fflush(stdout);
        Sleep(80);
    }
    Sleep(250);
    printf("\n");
}

// Fungsi autentikasi login dengan masking karakter '*' saat mengetik password
int login() {
    char u[30], p[30], ch;
    int i, sukses = 0;
    system("color 8f"); // Mengubah warna latar konsol menjadi abu-abu dan teks putih
    system("cls");
    printf("\t\t\t\tSELAMAT DATANG DI TUGAS RANCANG KELOMPOK\n\n");
    while (sukses == 0) {
        printf("\t\t\t\tUSERNAME : ");
        bacaStr(u, 30);
        printf("\t\t\t\tPASSWORD : ");
        i = 0;
        ch = 0;
        // Membaca input password per karakter tanpa menampilkannya langsung di layar
        while (ch != 13) { // 13 adalah kode ASCII untuk tombol Enter
            ch = _getch();
            if (ch == 8 && i > 0) { // 8 adalah kode ASCII untuk Backspace
                i--;
                printf("\b \b");
            } else if (ch != 13 && ch != 8 && i < 29) {
                p[i] = ch;
                i++;
                printf("*");
            }
        }
        p[i] = '\0';
        printf("\n");
        // Memeriksa kecocokan username ("admin") dan password ("123")
        if (strcmp(u, "admin") == 0 && strcmp(p, "123") == 0) {
            printf("\t\t\t\tLogin Berhasil\n");
            Sleep(800);
            sukses = 1;
        } else {
            printf("\t\t\t\tUsername/Password Salah. Coba lagi.\n\n");
            Sleep(1000);
        }
    }
    return sukses;
}

// Fungsi Menu 1: Menggambar bentuk rumah ASCII berdasarkan tinggi dan karakter pilihan pengguna
void rumahPola() {
    char pil[10], bahan[5], b, c;
    int t, i, j;
    do {
        system("cls");
        system("color 2f"); // Mengubah warna latar menjadi hijau
        printf("||                 RUMAH POLA                 ||\n\n");
        t = (int)bacaInt("\tTentukan Tinggi     : ", 3);
        printf("\tMasukan Bahan Rumah : ");
        bacaStr(bahan, 5);
        // Jika pengguna tidak memasukkan karakter, gunakan '*' sebagai default
        if (strlen(bahan) > 0) {
            b = bahan[0];
        } else {
            b = '*';
        }
        printf("\n");
        // Perulangan untuk mencetak bagian atap rumah (bentuk segitiga)
        for (i = 1; i <= t; i++) {
            printf("\t");
            for (j = 0; j < t - i; j++) printf(" ");
            for (j = 0; j < 2 * i - 1; j++) printf("%c", b);
            printf("\n");
        }
        // Perulangan untuk mencetak bagian badan dan pintu rumah (bentuk persegi panjang berlubang di tengah bawah)
        for (i = 0; i < t / 2 + 1; i++) {
            printf("\t ");
            for (j = 0; j < 2 * t - 3; j++) {
                if (j >= t - 2 && j <= t - 1 && i >= t / 2 - 1) {
                    printf(" "); // Mencetak ruang kosong sebagai pintu
                } else {
                    printf("%c", b);
                }
            }
            printf("\n");
        }
        // Validasi pilihan untuk mengulang atau keluar dari menu Rumah Pola
        do {
            printf("\nU: Ulang\nX: Exit\nPilihan: ");
            bacaStr(pil, 10);
            c = toupper(pil[0]);
        } while (c != 'U' && c != 'X');
    } while (c == 'U');
}

// Fungsi Menu 2: Permainan Batu Gunting Kertas melawan komputer menggunakan angka acak
void bgk() {
    char in[10], lagi[10], c;
    const char *nk[] = {"", "Batu", "Kertas", "Gunting"};
    int p, k;
    srand((unsigned)time(NULL)); // Inisialisasi seed generator angka acak
    do {
        system("cls");
        system("color 3f"); // Mengubah warna latar menjadi biru muda/aqua
        printf("=== BATU GUNTING KERTAS ===\n1. Batu  2. Kertas  3. Gunting  9. Keluar\n");
        printf("Kamu mau pake apa? : ");
        bacaStr(in, 10);
        p = atoi(in); // Mengonversi input string menjadi integer
        if (p == 9) {
            printf("Terima Kasih Telah Bermain :D\n");
            Sleep(1000);
            return;
        }
        if (p < 1 || p > 3) {
            printf("Pilihan tidak valid!\n");
            Sleep(800);
            c = 'y';
        } else {
            k = rand() % 3 + 1; // Komputer memilih angka acak antara 1 hingga 3
            printf("Komputer: %s!\n", nk[k]);
            // Logika penentuan menang, kalah, atau seri
            if (p == k) {
                printf("Yahh... Seri nih...\n");
            } else if ((p == 1 && k == 3) || (p == 2 && k == 1) || (p == 3 && k == 2)) {
                printf("Anda Menang...\n");
            } else {
                printf("Anda kalah...\n");
            }
            do {
                printf("Mau main lagi? (y/t): ");
                bacaStr(lagi, 10);
                c = tolower(lagi[0]);
            } while (c != 'y' && c != 't');
        }
    } while (c == 'y');
}

// Fungsi Menu 3: Menampilkan pola bendera dengan mengubah warna konsol
void bendera() {
    int t, i, j, lebar;
    system("cls");
    printf("= Bendera =\n\n");
    t = (int)bacaInt("Masukkan tinggi bendera: ", 1);
    lebar = t * 3;
    for (i = 0; i < t * 2; i++) {
        printf("\t");
        if (i < t) {
            system("color 4f"); // Mengubah warna menjadi merah (catatan: system("color") mengubah seluruh layar konsol sekaligus)
        } else {
            system("color 70"); // Mengubah warna menjadi putih
        }
        for (j = 0; j < lebar; j++) printf(" ");
        printf("\n");
    }
    system("color 1f"); // Mengembalikan warna latar menjadi biru tua
    tunggu();
}

// Fungsi Menu 4: Menampilkan daftar nama dan NIM anggota kelompok pembuat program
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

// Fungsi Menu 5: Menampilkan pesan penutup dan hitungan mundur sebelum program berhenti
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

// Fungsi Menu 6: Sistem kasir restoran sederhana untuk memesan menu, menghitung total, dan mencetak struk
void restaurant() {
    // Array nama dan harga menu makanan (indeks 1-5) serta minuman (indeks 6-10)
    const char *nm[11] = {"", "Nasi Goreng", "Mie Goreng", "Cap Cay", "Ayam Bakar", "Ikan Bakar",
                          "Air Mineral", "Es Teh", "Es Jeruk", "Soda Gembira", "Es Kelapa"};
    int hg[11] = {0, 15000, 10000, 12000, 20000, 25000, 5000, 4000, 6000, 15000, 10000};
    int jml[11] = {0}, i, no, selesai = 0; // Array jml menyimpan kuantitas tiap item yang dipesan
    long total, bayar;
    char buf[30];

    while (selesai == 0) {
        system("cls");
        system("color 4f");
        printf("\t\t Selamat datang di Restaurant kami \n\t\tSilahkan pilih menu yang anda inginkan:\n\n");
        printf("|NO.|  MAKANAN      |    HARGA    | |NO.|  MINUMAN      |   HARGA     |\n");
        // Menampilkan daftar makanan dan minuman secara berdampingan
        for (i = 1; i <= 5; i++) {
            printf("|%-3d|  %-12s |  Rp %-7d | |%-3d|  %-12s |  Rp %-7d |\n",
                   i, nm[i], hg[i], i + 5, nm[i + 5], hg[i + 5]);
        }
        printf("\n55. Struck Pembayaran\n44. Reset Pilihan\n99. Keluar\n");
        no = (int)bacaInt("Masukkan No Menu Yang Diinginkan   : ", 0);

        if (no >= 1 && no <= 10) {
            // Menambahkan jumlah pesanan pada item yang dipilih
            printf("%d. %s\n", no, nm[no]);
            jml[no] = jml[no] + (int)bacaInt("Jumlah Pesanan  : ", 1);
        } else if (no == 44) {
            // Mengatur ulang semua jumlah pesanan menjadi 0
            for (i = 0; i < 11; i++) jml[i] = 0;
        } else if (no == 55) {
            // Menghitung total harga, memproses pembayaran, dan mencetak struk beserta stempel waktu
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
            waktu(buf); // Mengambil waktu transaksi untuk dicetak di struk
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
            // Konfirmasi keluar dari menu restoran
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

// Fungsi Menu 7: Manajemen data nilai mahasiswa berbasis array (Create, Read, Update, Delete)
void dataMahasiswa() {
    char nama[50], b[30];
    int i, j, pil = 0, n;
    float v;
    while (pil != 5) {
        system("cls");
        system("color 5f"); // Mengubah warna latar menjadi ungu
        printf("\t\t\t=== DATA NILAI MAHASISWA ===\n\t\t\t1. Tambah  2. Lihat  3. Update  4. Hapus  5. Keluar\n");
        pil = (int)bacaInt("\t\t\tPilih menu: ", 0);
        system("cls");
        switch (pil) {
            case 1: // Create: Menambahkan data nama, nilai, dan waktu input mahasiswa baru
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
            case 2: // Read: Menampilkan seluruh data mahasiswa yang tersimpan
                if (nMhs == 0) {
                    printf("\t\t\tBelum ada data!\n");
                } else {
                    for (i = 0; i < nMhs; i++) {
                        printf("\t\t\t%d. %-18s | %.2f | %s\n", i + 1, mhs[i].nama, mhs[i].nilai, mhs[i].wkt);
                    }
                }
                tunggu();
                break;
            case 3: // Update: Mencari nama mahasiswa dan memperbarui nilai beserta stempel waktunya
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
            case 4: // Delete: Menghapus data mahasiswa dengan menggeser elemen array setelahnya ke kiri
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
            case 5: // Kembali ke menu utama
                Sleep(800);
                break;
            default:
                printf("\t\t\tPilihan tidak valid!\n");
                Sleep(800);
                break;
        }
    }
}

// Fungsi utama (entry point) yang menjalankan login, animasi loading, dan perulangan menu utama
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
        // Memanggil sub-program sesuai nomor menu yang dipilih pengguna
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