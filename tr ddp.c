#include <stdio.h> // Pustaka standar I/O untuk printf, fgets, dan getchar
#include <stdlib.h> // Pustaka standar untuk atoi, srand, rand, system, dan exit
#include <string.h> // Pustaka manipulasi string seperti strcmp, strcspn, strlen, dan strcpy
#include <ctype.h> // Pustaka karakter seperti toupper dan tolower
#include <time.h> // Pustaka waktu untuk time, localtime, dan strftime
#include <conio.h> // Pustaka konsol Windows untuk _getch() agar password tampil '*'
#include <windows.h> // Pustaka Windows API untuk posisi kursor, warna atribut, ukuran layar, dan Sleep

#define KAPASITAS_DATA 50 // Konstanta kapasitas maksimum array data menggunakan #define

void pindahKursor(int kolom, int baris); // Prototipe prosedur memindahkan posisi kursor konsol
void setWarnaTeks(int atributWarna); // Prototipe prosedur mengatur warna teks/latar konsol
int ambilLebarKonsol(); // Prototipe function membaca lebar konsol aktif agar teks rata tengah
int hitungKolomTengah(int panjangTeks); // Prototipe function menghitung posisi X tengah untuk teks/blok
void cetakTeksTengah(const char *teks); // Prototipe prosedur mencetak satu baris teks di tengah layar
void ambilWaktuSekarang(char *bufferWaktu, int ukuran); // Prototipe prosedur menyalin waktu saat ini ke string
void jedaEnter(const char *pesan); // Prototipe prosedur menahan layar hingga tombol Enter ditekan
void animasiPersentase(); // Prototipe prosedur animasi loading persentase dan spinner
void animasiTitik(const char *awalan); // Prototipe prosedur animasi titik berjalan dengan jeda Sleep
int prosesLogin(); // Prototipe function autentikasi login (mengembalikan 1 jika berhasil)
void bacaSandiBintang(char *sandi, int maksKarakter); // Prototipe prosedur membaca password dengan tampilan '*'
void cetakDaftarMenu(); // Prototipe prosedur mencetak list menu 1 sampai 7 dengan bingkai bintang
int hitungTotalItem(int hargaSatuan, int jumlahPorsi); // Prototipe function perkalian harga dan porsi (return)
void fiturRumahPola(); // Prototipe prosedur fitur 1: Rumah Pola
void fiturRestaurant(); // Prototipe prosedur fitur 2: restaurant
void fiturBatuGuntingKertas(); // Prototipe prosedur fitur 3: Batu Gunting Kertas
void fiturBendera(); // Prototipe prosedur fitur 4: Bendera tanpa garis outline
void fiturDataMahasiswa(); // Prototipe prosedur fitur 5: data mahasiswa
void fiturAuthor(); // Prototipe prosedur fitur 6: author dengan bingkai ==== (Amsal, Rajezka, Ruben, Rehan, Moses)
void fiturKeluar(); // Prototipe prosedur fitur 7: exit dengan animasi hitung mundur

int main() { // Fungsi utama titik awal eksekusi program oleh compiler
    int statusMasuk = prosesLogin(); // Memanggil function login dan menyimpan nilai kembaliannya
    if (statusMasuk == 1) { // Percabangan if mengecek jika login berhasil
        animasiPersentase(); // Menjalankan animasi loading setelah login sukses
    } // Menutup blok if statusMasuk

    char inputPilihan[20]; // Array char (string) menampung input nomor menu dari pengguna
    int nomorMenu; // Variabel lokal int hasil konversi nomor pilihan menu

    do { // Perulangan do-while agar list menu selalu tampil dan berulang sampai pilih 7
        system("cls"); // Membersihkan layar konsol sebelum menggambar list menu
        system("color 1F"); // Mengatur latar belakang biru (1) dan teks putih terang (F)
        cetakDaftarMenu(); // Memanggil prosedur menampilkan daftar menu 1 sampai 7

        int kolomPrompt = hitungKolomTengah(47); // Menyusun posisi prompt sejajar bingkai menu di tengah
        pindahKursor(kolomPrompt, 15); // Memindahkan kursor ke bawah bingkai menu
        setWarnaTeks(0x1E); // Mengatur warna kuning terang di atas latar biru (0x1E)
        printf("Pilihan : "); // Menampilkan prompt pilihan menu
        setWarnaTeks(0x1F); // Mengembalikan warna putih terang di atas latar biru (0x1F)
        fflush(stdout); // Memastikan prompt tampil langsung sebelum input

        if (!fgets(inputPilihan, sizeof(inputPilihan), stdin)) break; // Membaca baris input menu; keluar jika EOF
        inputPilihan[strcspn(inputPilihan, "\r\n")] = '\0'; // Menghapus karakter newline dengan '\0'
        nomorMenu = atoi(inputPilihan); // Mengonversi string input menjadi nilai integer dengan atoi()

        pindahKursor(kolomPrompt, 16); // Memindahkan kursor ke baris bawah prompt
        animasiTitik("Memproses pilihan"); // Menjalankan animasi titik singkat sebelum eksekusi cabang

        switch (nomorMenu) { // Percabangan switch-case berdasarkan ekspresi integer nomorMenu
            case 1: // Cabang pilihan 1: Rumah Pola
                fiturRumahPola(); // Memanggil prosedur fitur Rumah Pola
                break; // Menghentikan eksekusi switch agar tidak lanjut ke case lain
            case 2: // Cabang pilihan 2: restaurant
                fiturRestaurant(); // Memanggil prosedur fitur restaurant
                break; // Menghentikan eksekusi switch
            case 3: // Cabang pilihan 3: Batu Gunting Kertas
                fiturBatuGuntingKertas(); // Memanggil prosedur fitur Batu Gunting Kertas
                break; // Menghentikan eksekusi switch
            case 4: // Cabang pilihan 4: Bendera
                fiturBendera(); // Memanggil prosedur fitur Bendera
                break; // Menghentikan eksekusi switch
            case 5: // Cabang pilihan 5: data mahasiswa
                fiturDataMahasiswa(); // Memanggil prosedur fitur data mahasiswa
                break; // Menghentikan eksekusi switch
            case 6: // Cabang pilihan 6: author
                fiturAuthor(); // Memanggil prosedur fitur author
                break; // Menghentikan eksekusi switch
            case 7: // Cabang pilihan 7: exit
                fiturKeluar(); // Memanggil prosedur fitur keluar dengan animasi
                break; // Menghentikan eksekusi switch
            default: // Blok default jika nomor di luar 1 sampai 7 atau bukan angka valid
                pindahKursor(0, 17); // Pindah ke baris pemberitahuan
                setWarnaTeks(0x1C); // Mengatur warna merah terang di atas latar biru (0x1C)
                cetakTeksTengah("Pilihan tidak tersedia! Silakan pilih angka 1 sampai 7."); // Pemberitahuan pilihan tidak tersedia di tengah
                printf("\n"); // Pindah baris
                setWarnaTeks(0x1F); // Mengembalikan warna standar menu (0x1F)
                Sleep(1200); // Menahan pesan pemberitahuan selama 1200 ms lalu kembali ke list menu
                break; // Menghentikan blok default
        } // Menutup struktur switch-case
    } while (nomorMenu != 7); // Kondisi perulangan: terus kembali ke list menu selama pilihan bukan 7

    return 0; // Mengembalikan 0 ke sistem operasi tanda program selesai normal
} // Menutup fungsi main()

void pindahKursor(int kolom, int baris) { // Definisi prosedur mengatur koordinat kursor (X, Y) di konsol
    COORD posisi; // Struktur koordinat bertipe COORD dari <windows.h>
    posisi.X = (SHORT)kolom; // Mengisi sumbu horizontal X
    posisi.Y = (SHORT)baris; // Mengisi sumbu vertikal Y
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posisi); // Memindahkan posisi kursor aktif di layar
} // Menutup prosedur pindahKursor

void setWarnaTeks(int atributWarna) { // Definisi prosedur mengubah atribut warna teks/latar konsol
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)atributWarna); // Menerapkan kode atribut warna pada handle output
} // Menutup prosedur setWarnaTeks

int ambilLebarKonsol() { // Definisi function membaca lebar konsol aktif
    CONSOLE_SCREEN_BUFFER_INFO info; // Struktur informasi konsol Windows
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info)) { // Mengambil ukuran jendela konsol
        int lebar = info.srWindow.Right - info.srWindow.Left + 1; // Menghitung lebar kolom jendela
        if (lebar > 0) return lebar; // Mengembalikan lebar jendela konsol
    } // Menutup blok if
    return 80; // Nilai cadangan lebar standar 80 kolom
} // Menutup function ambilLebarKonsol

int hitungKolomTengah(int panjangTeks) { // Definisi function menghitung posisi X di tengah layar
    int kolom = (ambilLebarKonsol() - panjangTeks) / 2; // Rumus posisi tengah horizontal
    return (kolom < 0) ? 0 : kolom; // Mencegah nilai negatif
} // Menutup function hitungKolomTengah

void cetakTeksTengah(const char *teks) { // Definisi prosedur mencetak satu baris teks di tengah horizontal
    int kolom = hitungKolomTengah((int)strlen(teks)); // Menghitung kolom tengah sesuai panjang teks
    for (int i = 0; i < kolom; i++) printf(" "); // Mencetak spasi kiri agar teks berada di tengah
    printf("%s", teks); // Mencetak isi teks
} // Menutup prosedur cetakTeksTengah

void ambilWaktuSekarang(char *bufferWaktu, int ukuran) { // Definisi prosedur menulis string tanggal & jam ke array tujuan
    time_t detikEpoch = time(NULL); // Mengambil waktu sistem saat ini dalam detik
    struct tm *infoWaktu = localtime(&detikEpoch); // Mengonversi waktu ke struktur waktu lokal
    strftime(bufferWaktu, (size_t)ukuran, "%d-%m-%Y %H:%M:%S", infoWaktu); // Memformat waktu menjadi string tanpa newline
} // Menutup prosedur ambilWaktuSekarang

void jedaEnter(const char *pesan) { // Definisi prosedur menahan layar hingga tombol Enter ditekan
    printf("%s", pesan); // Mencetak pesan instruksi jeda
    fflush(stdout); // Memaksa teks tercetak langsung ke layar
    getchar(); // Menunggu satu kali penekanan tombol Enter
} // Menutup prosedur jedaEnter

void animasiPersentase() { // Definisi prosedur animasi loading persentase 0% sampai 100% dengan spinner
    const char simbolPutar[] = "|/-\\"; // Array char (string) berisi 4 karakter animasi putar
    char bufLoading[64]; // Buffer teks baris loading
    int persen; // Variabel penghitung persentase loading
    system("cls"); // Membersihkan layar konsol
    system("color 0B"); // Mengatur latar hitam (0) dan teks aqua/cyan terang (B)
    for (persen = 0; persen <= 100; persen += 10) { // Perulangan for dari 0 hingga 100 dengan kenaikan 10
        snprintf(bufLoading, sizeof(bufLoading), "Memuat Sistem ... %3d%% %c", persen, simbolPutar[(persen / 10) % 4]); // Membentuk teks loading
        pindahKursor(hitungKolomTengah((int)strlen(bufLoading)), 11); // Memposisikan kursor tepat di tengah horizontal layar
        printf("%s", bufLoading); // Mencetak persentase dan karakter spinner via modulo (%)
        fflush(stdout); // Memastikan tampilan langsung diperbarui di shell
        Sleep(90); // Menjeda eksekusi 90 ms antar tahap animasi
    } // Menutup perulangan for persentase
    Sleep(250); // Jeda singkat sebelum melanjutkan program
} // Menutup prosedur animasiPersentase

void animasiTitik(const char *awalan) { // Definisi prosedur animasi tiga titik berurutan
    printf("%s", awalan); // Mencetak teks awalan animasi
    for (int langkah = 0; langkah < 3; langkah++) { // Perulangan for 3 kali untuk 3 titik
        Sleep(200); // Menjeda 200 ms sebelum mencetak tiap titik
        printf("."); // Mencetak satu karakter titik '.'
        fflush(stdout); // Memaksa titik tampil langsung di konsol
    } // Menutup perulangan for titik
    printf("\n"); // Pindah baris setelah animasi selesai
} // Menutup prosedur animasiTitik

void bacaSandiBintang(char *sandi, int maksKarakter) { // Definisi prosedur membaca password dan menampilkan '*'
    int panjang = 0; // Variabel jumlah karakter password yang sudah diketik
    while (1) { // Loop tak terbatas hingga tombol Enter ditekan
        char tombol = (char)_getch(); // Membaca satu tombol keyboard tanpa menampilkan karakter aslinya
        if (tombol == '\r' || tombol == '\n') { // Mengecek apakah pengguna menekan Enter
            printf("\n"); // Pindah baris setelah password selesai dimasukkan
            break; // Keluar dari loop pembacaan password
        } else if (tombol == 8) { // Mengecek apakah tombol Backspace (kode ASCII 8) ditekan
            if (panjang > 0) { // Memastikan ada karakter yang bisa dihapus
                panjang--; // Mengurangi panjang password sebanyak 1
                printf("\b \b"); // Menghapus satu '*' di layar dengan mundur, spasi, lalu mundur lagi
                fflush(stdout); // Memperbarui tampilan konsol segera
            } // Menutup blok if penghapusan karakter
        } else if (panjang < maksKarakter - 1 && tombol >= 32 && tombol <= 126) { // Validasi kapasitas array dan karakter yang dapat dicetak
            sandi[panjang] = tombol; // Menyimpan karakter asli ke dalam array sandi
            panjang++; // Operator increment (++) menambah panjang sebanyak 1
            setWarnaTeks(0x8E); // Mengatur warna kuning terang di atas abu-abu (0x8E)
            printf("*"); // Menampilkan satu bintang '*' sebagai penyamaran
            setWarnaTeks(0x8F); // Mengembalikan warna putih terang di atas abu-abu (0x8F)
            fflush(stdout); // Memastikan bintang langsung muncul di layar
        } // Menutup percabangan pemrosesan tombol
    } // Menutup loop while bacaSandiBintang
    sandi[panjang] = '\0'; // Menambahkan karakter null '\0' sebagai penanda akhir string
} // Menutup prosedur bacaSandiBintang

int prosesLogin() { // Definisi function autentikasi login dengan username "admin" dan password "123"
    const char userValid[] = "admin"; // Array char (string) username yang benar
    const char passValid[] = "123"; // Array char (string) password yang benar
    const char judulLogin[] = "=== HALAMAN LOGIN TUGAS AKHIR ==="; // Judul login
    char inputUsername[30]; // Array char menampung input username
    char inputPassword[30]; // Array char menampung input password

    system("cls"); // Membersihkan layar konsol
    system("color 8F"); // Mengatur latar abu-abu (8) dan teks putih terang (F)

    int kolomJudul = hitungKolomTengah((int)strlen(judulLogin)); // Posisi X judul di tengah layar
    int kolomForm = hitungKolomTengah(25); // Posisi X form username & password di tengah layar

    while (1) { // Loop while terus meminta input sampai username dan password cocok
        pindahKursor(kolomJudul, 8); // Memindahkan kursor ke posisi judul login di tengah
        setWarnaTeks(0x8E); // Mengatur warna kuning terang pada judul login
        printf("%s", judulLogin); // Mencetak judul halaman login
        setWarnaTeks(0x8F); // Mengembalikan warna putih terang

        pindahKursor(kolomForm, 10); // Memindahkan kursor ke baris input username di tengah
        printf("Username : "); // Mencetak label username
        fflush(stdout); // Memastikan label tampil sebelum fgets()
        if (!fgets(inputUsername, sizeof(inputUsername), stdin)) return 0; // Membaca username; keluar jika gagal
        inputUsername[strcspn(inputUsername, "\r\n")] = '\0'; // Menghapus karakter newline di akhir username

        pindahKursor(kolomForm, 11); // Memindahkan kursor ke baris input password di tengah
        printf("Password : "); // Mencetak label password
        fflush(stdout); // Memastikan label tampil sebelum bacaSandiBintang()
        bacaSandiBintang(inputPassword, sizeof(inputPassword)); // Membaca password dengan tampilan '*'

        if (strcmp(inputUsername, userValid) == 0 && strcmp(inputPassword, passValid) == 0) { // Membandingkan string dengan strcmp() dan operator AND (&&)
            const char msgSukses[] = "Login berhasil! Mengalihkan..."; // Pesan sukses
            pindahKursor(hitungKolomTengah((int)strlen(msgSukses)), 13); // Memindahkan kursor ke tengah baris pesan sukses
            setWarnaTeks(0x8A); // Mengatur warna hijau terang pada pesan sukses
            printf("%s", msgSukses); // Menampilkan pesan login berhasil
            setWarnaTeks(0x8F); // Mengembalikan warna standar
            Sleep(800); // Jeda 800 ms sebelum masuk ke animasi loading
            return 1; // Mengembalikan nilai 1 ke main() sebagai tanda login sukses
        } else { // Jalur alternatif if-else jika username atau password salah
            const char msgGagal[] = "Username atau Password salah! Silakan coba lagi."; // Pesan gagal
            int kolomGagal = hitungKolomTengah((int)strlen(msgGagal)); // Posisi X tengah pesan gagal
            pindahKursor(kolomGagal, 13); // Memindahkan kursor ke baris pesan gagal di tengah
            setWarnaTeks(0x8C); // Mengatur warna merah terang pada pesan gagal
            printf("%s", msgGagal); // Menampilkan pesan kesalahan login
            setWarnaTeks(0x8F); // Mengembalikan warna standar
            Sleep(1000); // Jeda 1000 ms agar pesan terbaca
            pindahKursor(kolomGagal, 13); // Kembali ke baris pesan gagal untuk membersihkannya
            printf("                                                 "); // Menimpa baris pesan lama dengan spasi
        } // Menutup blok if-else pengecekan kredensial
    } // Menutup perulangan while login
} // Menutup function prosesLogin

void cetakDaftarMenu() { // Definisi prosedur menampilkan list menu 1 sampai 7 dengan bingkai bintang
    const char *barisMenu[] = { // Baris bingkai menu 1 sampai 7
        "***********************************************",
        "*                   KELOMPOK                  *",
        "***********************************************",
        "*                   Menu :                    *",
        "* 1. Rumah Pola                               *",
        "* 2. restaurant                               *",
        "* 3. Batu Gunting Kertas                      *",
        "* 4. Bendera                                  *",
        "* 5. data mahasiswa                           *",
        "* 6. author                                   *",
        "* 7. exit                                     *",
        "***********************************************"
    }; // Menutup array barisMenu
    int jumlahBaris = (int)(sizeof(barisMenu) / sizeof(barisMenu[0])); // Menghitung jumlah baris menu
    int kolomTengah = hitungKolomTengah((int)strlen(barisMenu[0])); // Menghitung posisi X tengah bingkai menu

    setWarnaTeks(0x1F); // Mengatur warna putih terang di atas latar biru (0x1F)
    printf("\n"); // Baris kosong atas
    for (int i = 0; i < jumlahBaris; i++) { // Perulangan mencetak tiap baris menu di tengah layar
        pindahKursor(kolomTengah, 2 + i); // Memindahkan kursor ke posisi tengah
        printf("%s\n", barisMenu[i]); // Mencetak baris menu
    } // Menutup loop cetakDaftarMenu
} // Menutup prosedur cetakDaftarMenu

void fiturRumahPola() { // Definisi prosedur fitur 1: Rumah Pola dengan animasi cetak baris
    char tombolUlang[10]; // Array char untuk menampung pilihan ulang ('U') atau kembali ('K')
    char simbolBahan[10]; // Array char untuk karakter pembentuk rumah

    do { // Perulangan do-while agar fitur Rumah Pola dapat diulang
        int tinggiAtap = 0, tinggiBadan = 0; // Variabel lokal int untuk dimensi atap dan badan rumah
        char karakterRumah; // Variabel char karakter tunggal yang dipakai menggambar pola

        system("cls"); // Membersihkan layar konsol
        system("color 2F"); // Mengatur latar hijau (2) dan teks putih terang (F)
        setWarnaTeks(0x2E); // Mengatur warna kuning terang pada header fitur
        printf("\n"); // Jarak atas
        cetakTeksTengah("=== 1. RUMAH POLA ==="); // Mencetak judul fitur Rumah Pola di tengah
        printf("\n\n"); // Jarak bawah judul
        setWarnaTeks(0x2F); // Mengembalikan warna putih terang di atas hijau

        int kolomInput = hitungKolomTengah(50); // Posisi X tengah blok input/pola rumah

        while (tinggiAtap < 2) { // Perulangan while validasi tinggi atap minimal 2
            char buf[20]; // Array char penampung input tinggi atap
            pindahKursor(kolomInput, 5); // Memindahkan kursor ke posisi tengah
            printf("Masukkan tinggi atap (min 2)  : "); // Prompt input tinggi atap
            fgets(buf, sizeof(buf), stdin); // Membaca input tinggi atap
            tinggiAtap = atoi(buf); // Mengonversi string ke integer
            if (tinggiAtap < 2) { // Pesan validasi jika kurang dari 2
                pindahKursor(kolomInput, 6); // Pindah ke baris pesan error
                printf("[!] Tinggi atap minimal 2!                    "); // Pesan validasi jika kurang dari 2
            } // Menutup blok if
        } // Menutup loop validasi tinggi atap

        while (tinggiBadan < 1) { // Perulangan while validasi tinggi badan minimal 1
            char buf[20]; // Array char penampung input tinggi badan
            pindahKursor(kolomInput, 6); // Memindahkan kursor ke posisi tengah
            printf("Masukkan tinggi badan (min 1) : "); // Prompt input tinggi badan
            fgets(buf, sizeof(buf), stdin); // Membaca input tinggi badan
            tinggiBadan = atoi(buf); // Mengonversi string ke integer
            if (tinggiBadan < 1) { // Pesan validasi jika kurang dari 1
                pindahKursor(kolomInput, 7); // Pindah ke baris pesan error
                printf("[!] Tinggi badan minimal 1!                   "); // Pesan validasi jika kurang dari 1
            } // Menutup blok if
        } // Menutup loop validasi tinggi badan

        pindahKursor(kolomInput, 7); // Memindahkan kursor ke posisi tengah
        printf("Masukkan karakter pola        : "); // Prompt input karakter pembentuk rumah
        fgets(simbolBahan, sizeof(simbolBahan), stdin); // Membaca string karakter pola
        karakterRumah = (simbolBahan[0] != '\n' && simbolBahan[0] != '\0') ? simbolBahan[0] : '*'; // Memilih karakter pertama atau '*' sebagai default

        int lebarBadan = 2 * tinggiAtap - 1; // Menghitung lebar badan rumah sejajar dengan alas atap
        int kolomRumah = hitungKolomTengah(lebarBadan); // Menghitung posisi X tengah untuk gambar rumah
        int barisSaatIni = 9; // Baris awal gambar rumah

        setWarnaTeks(0x2E); // Mengatur warna kuning terang untuk bagian atap
        for (int baris = 1; baris <= tinggiAtap; baris++) { // Perulangan for luar membentuk baris atap
            int lebarBarisAtap = 2 * baris - 1; // Lebar karakter atap baris ini
            pindahKursor(hitungKolomTengah(lebarBarisAtap), barisSaatIni); // Posisi tengah per baris atap
            for (int bintang = 0; bintang < lebarBarisAtap; bintang++) { // Perulangan for mencetak karakter atap
                printf("%c", karakterRumah); // Mencetak karakter pola atap
            } // Menutup loop karakter atap
            printf("\n"); // Pindah baris setelah satu baris atap selesai
            fflush(stdout); // Memaksa baris tampil langsung di konsol
            Sleep(110); // Jeda 110 ms untuk efek animasi cetak per baris
            barisSaatIni++; // Menambah baris berikutnya
        } // Menutup loop luar atap

        setWarnaTeks(0x2F); // Mengatur warna putih terang untuk badan rumah
        for (int r = 0; r < tinggiBadan; r++) { // Perulangan for luar membentuk baris badan rumah
            pindahKursor(kolomRumah, barisSaatIni); // Memposisikan badan rumah tepat di bawah atap di tengah layar
            for (int c = 0; c < lebarBadan; c++) { // Perulangan for dalam membentuk kolom badan rumah
                int diTepi = (r == 0 || r == tinggiBadan - 1 || c == 0 || c == lebarBadan - 1); // Mengecek apakah posisi berada di bingkai luar
                int diPintu = (r >= tinggiBadan - 1 && c >= lebarBadan / 2 - 1 && c <= lebarBadan / 2); // Mengecek posisi bukaan pintu di bagian bawah tengah
                if (diPintu) { // Percabangan if untuk bagian pintu
                    printf(" "); // Mengosongkan bagian pintu agar terlihat seperti pintu
                } else if (diTepi) { // Jalur else if untuk dinding tepi rumah
                    printf("%c", karakterRumah); // Mencetak karakter dinding tepi
                } else { // Jalur else untuk ruang dalam badan rumah
                    printf("."); // Mencetak titik di bagian dalam badan rumah
                } // Menutup percabangan if-else sel badan rumah
            } // Menutup loop kolom badan rumah
            printf("\n"); // Pindah baris setelah satu baris badan selesai
            fflush(stdout); // Memaksa baris tampil langsung di konsol
            Sleep(110); // Jeda 110 ms untuk animasi baris badan
            barisSaatIni++; // Menambah baris berikutnya
        } // Menutup loop baris badan rumah

        while (1) { // Loop while validasi pilihan ulang atau kembali ke list menu
            pindahKursor(hitungKolomTengah(54), barisSaatIni + 1); // Memindahkan kursor ke tengah
            printf("Tekan U untuk ulang, K untuk kembali ke list menu: "); // Prompt pilihan navigasi
            fgets(tombolUlang, sizeof(tombolUlang), stdin); // Membaca input pilihan
            char huruf = (char)toupper((unsigned char)tombolUlang[0]); // Mengubah huruf ke kapital dengan toupper()
            if (huruf == 'U' || huruf == 'K') { // Mengecek apakah input 'U' atau 'K'
                tombolUlang[0] = huruf; // Menyimpan huruf kapital ke elemen indeks 0
                break; // Keluar dari loop validasi navigasi
            } // Menutup blok if validasi huruf
            pindahKursor(hitungKolomTengah(44), barisSaatIni + 2); // Pindah ke tengah
            printf("[!] Input tidak valid! Masukkan U atau K.   "); // Pesan error jika huruf bukan U/K
        } // Menutup loop validasi navigasi
    } while (tombolUlang[0] == 'U'); // Mengulang fitur Rumah Pola jika pengguna memilih 'U'
} // Menutup prosedur fiturRumahPola

int hitungTotalItem(int hargaSatuan, int jumlahPorsi) { // Definisi function bertipe int dengan pass by value
    return hargaSatuan * jumlahPorsi; // Mengembalikan hasil perkalian harga dan porsi ke pemanggil
} // Menutup function hitungTotalItem

void fiturRestaurant() { // Definisi prosedur fitur 2: restaurant menggunakan array, function, dan waktu
    const char *namaHidangan[6] = { // Array pointer string berisi daftar nama hidangan (indeks 1-5)
        "", "Nasi Goreng", "Mie Goreng", "Ayam Bakar", "Es Teh Manis", "Es Jeruk"
    }; // Menutup inisialisasi array namaHidangan
    int hargaHidangan[6] = {0, 15000, 12000, 22000, 5000, 7000}; // Array int berisi harga masing-masing hidangan
    int jumlahPesan[6] = {0}; // Array int inisialisasi semua elemen 0 untuk menyimpan jumlah porsi tiap menu
    char bufAngka[20], bufKonfirmasi[10], waktuStruk[30]; // Array string untuk input dan waktu transaksi

    int kolomBlok = hitungKolomTengah(52); // Posisi X tengah blok restoran

    while (1) { // Loop while utama fitur restaurant
        system("cls"); // Membersihkan layar konsol
        system("color 4F"); // Mengatur latar merah (4) dan teks putih terang (F)
        setWarnaTeks(0x4E); // Mengatur warna kuning terang di atas latar merah (0x4E)
        printf("\n"); // Jarak atas
        cetakTeksTengah("=== 2. RESTAURANT ==="); // Mencetak judul fitur restaurant di tengah
        printf("\n\n"); // Jarak bawah judul
        setWarnaTeks(0x4F); // Mengembalikan warna putih terang di atas merah

        int baris = 4; // Baris awal daftar menu restoran
        for (int idx = 1; idx <= 5; idx++) { // Perulangan for menampilkan hidangan indeks 1 sampai 5 tanpa garis tabel
            pindahKursor(kolomBlok, baris++); // Memindahkan kursor ke tengah
            printf("%d. %-16s Rp %d\n", idx, namaHidangan[idx], hargaHidangan[idx]); // Mencetak daftar menu restoran
        } // Menutup loop tampilan menu restoran
        pindahKursor(kolomBlok, baris + 1); // Pindah ke baris opsi aksi
        printf("88. Reset Pesanan | 99. Cetak Struk & Selesai\n\n"); // Menampilkan opsi aksi transaksi

        pindahKursor(kolomBlok, baris + 3); // Pindah ke baris prompt
        printf("Pilih nomor menu / aksi : "); // Prompt input nomor menu atau aksi
        fgets(bufAngka, sizeof(bufAngka), stdin); // Membaca input pilihan
        int kodePilihan = atoi(bufAngka); // Mengonversi input string ke integer

        if (kodePilihan >= 1 && kodePilihan <= 5) { // Percabangan if jika memilih hidangan 1 sampai 5
            pindahKursor(kolomBlok, baris + 4); // Pindah ke baris jumlah porsi
            printf("Masukkan jumlah porsi   : "); // Prompt input jumlah porsi
            fgets(bufAngka, sizeof(bufAngka), stdin); // Membaca jumlah porsi
            int porsi = atoi(bufAngka); // Mengonversi jumlah porsi ke integer
            if (porsi > 0) { // Validasi jumlah porsi harus lebih dari 0
                jumlahPesan[kodePilihan] += porsi; // Menambahkan porsi ke array jumlahPesan memakai +=
                pindahKursor(kolomBlok, baris + 5); // Pindah ke baris konfirmasi
                setWarnaTeks(0x4A); // Mengatur warna hijau terang di atas merah
                printf("[OK] %s x%d ditambahkan.\n", namaHidangan[kodePilihan], porsi); // Konfirmasi penambahan item
                setWarnaTeks(0x4F); // Mengembalikan warna standar
                Sleep(700); // Jeda singkat agar notifikasi terbaca
            } else { // Jalur else jika porsi <= 0
                pindahKursor(kolomBlok, baris + 5); // Pindah ke baris peringatan
                printf("[!] Jumlah porsi harus lebih dari 0!\n"); // Pesan jumlah porsi tidak valid
                Sleep(800); // Jeda singkat
            } // Menutup blok if validasi porsi
        } else if (kodePilihan == 88) { // Cabang reset seluruh jumlah pesanan menjadi 0
            for (int idx = 1; idx <= 5; idx++) { // Perulangan for mengosongkan array jumlahPesan
                jumlahPesan[idx] = 0; // Mengatur ulang jumlah pesanan ke 0
            } // Menutup loop reset
            pindahKursor(kolomBlok, baris + 4); // Pindah ke baris konfirmasi reset
            printf("Pesanan berhasil direset!\n"); // Pesan konfirmasi reset
            Sleep(800); // Jeda singkat
        } else if (kodePilihan == 99) { // Cabang cetak struk dan menyelesaikan pesanan
            long totalTagihan = 0; // Variabel long untuk menampung akumulasi total tagihan
            ambilWaktuSekarang(waktuStruk, sizeof(waktuStruk)); // Mengambil waktu transaksi saat ini
            system("cls"); // Membersihkan layar untuk menampilkan struk
            setWarnaTeks(0x4E); // Mengatur warna kuning terang pada struk
            printf("\n"); // Jarak atas
            cetakTeksTengah("STRUK PEMBAYARAN"); // Judul struk pembayaran di tengah tanpa garis pembatas
            printf("\n"); // Pindah baris
            char bufWaktu[64]; // Buffer baris waktu
            snprintf(bufWaktu, sizeof(bufWaktu), "Waktu: %s", waktuStruk); // Menyusun teks waktu
            cetakTeksTengah(bufWaktu); // Menampilkan timestamp transaksi di tengah
            printf("\n\n"); // Jarak bawah waktu
            setWarnaTeks(0x4F); // Mengembalikan warna putih terang

            int barisStruk = 5; // Baris awal rincian struk
            for (int idx = 1; idx <= 5; idx++) { // Perulangan for mencetak item yang dipesan saja
                if (jumlahPesan[idx] > 0) { // Mengecek apakah item ini dipesan
                    int subtotalItem = hitungTotalItem(hargaHidangan[idx], jumlahPesan[idx]); // Memanggil function hitungTotalItem
                    totalTagihan += subtotalItem; // Menambahkan subtotalItem ke totalTagihan
                    pindahKursor(kolomBlok, barisStruk++); // Pindah ke posisi tengah baris struk
                    printf("%-16s x%-2d = Rp %ld\n", namaHidangan[idx], jumlahPesan[idx], subtotalItem); // Mencetak rincian baris struk
                } // Menutup blok if jumlahPesan > 0
            } // Menutup loop pencetakan item struk
            pindahKursor(kolomBlok, barisStruk + 1); // Pindah ke baris total bayar
            printf("Total Bayar : Rp %ld\n\n", totalTagihan); // Menampilkan total akhir pembayaran
            pindahKursor(kolomBlok, barisStruk + 3); // Pindah ke baris konfirmasi keluar
            printf("Kembali ke list menu? (Y/T) : "); // Menanyakan apakah ingin langsung kembali ke list menu
            fgets(bufKonfirmasi, sizeof(bufKonfirmasi), stdin); // Membaca jawaban konfirmasi
            if (tolower((unsigned char)bufKonfirmasi[0]) == 'y') { // Mengecek jika jawaban 'y' atau 'Y'
                return; // Keluar dari prosedur restaurant dan kembali ke list menu
            } // Menutup blok if konfirmasi keluar
        } else { // Jalur else jika nomor menu di luar pilihan yang tersedia
            pindahKursor(kolomBlok, baris + 4); // Pindah ke baris pesan error
            printf("[!] Menu tidak tersedia!\n"); // Pesan menu tidak tersedia
            Sleep(800); // Jeda singkat
        } // Menutup blok percabangan pilihan menu restoran
    } // Menutup loop while fiturRestaurant
} // Menutup prosedur fiturRestaurant

void fiturBatuGuntingKertas() { // Definisi prosedur fitur 3: Batu Gunting Kertas dengan animasi suit
    const char *labelSuit[4] = {"", "Batu", "Gunting", "Kertas"}; // Array pointer string nama pilihan suit (indeks 1-3)
    char bufPilihan[15], bufMainLagi[10]; // Array string untuk input pilihan dan main ulang

    srand((unsigned int)time(NULL)); // Menginisialisasi seed generator angka acak berdasarkan waktu saat ini
    int kolomSuit = hitungKolomTengah(42); // Posisi X tengah blok permainan suit

    do { // Perulangan do-while agar pemain bisa bermain berulang kali
        system("cls"); // Membersihkan layar konsol
        system("color 3F"); // Mengatur latar aqua/cyan (3) dan teks putih terang (F)
        setWarnaTeks(0x3E); // Mengatur warna kuning terang pada header permainan
        printf("\n"); // Jarak atas
        cetakTeksTengah("=== 3. BATU GUNTING KERTAS ==="); // Mencetak judul fitur di tengah
        printf("\n\n"); // Jarak bawah judul
        setWarnaTeks(0x3F); // Mengembalikan warna putih terang di atas cyan

        pindahKursor(kolomSuit, 4); printf("1. Batu\n"); // Pilihan 1
        pindahKursor(kolomSuit, 5); printf("2. Gunting\n"); // Pilihan 2
        pindahKursor(kolomSuit, 6); printf("3. Kertas\n"); // Pilihan 3
        pindahKursor(kolomSuit, 7); printf("Masukkan pilihan (1-3) : "); // Prompt input pilihan pemain
        fgets(bufPilihan, sizeof(bufPilihan), stdin); // Membaca input pilihan pemain
        int pilihanPemain = atoi(bufPilihan); // Mengonversi input ke integer

        if (pilihanPemain < 1 || pilihanPemain > 3) { // Validasi pilihan agar berada di antara 1 sampai 3
            pindahKursor(kolomSuit, 8); // Pindah ke baris pesan error
            printf("[!] Pilihan tidak valid!\n"); // Pesan error pilihan di luar rentang
            Sleep(800); // Jeda singkat
            continue; // Mengulang putaran permainan
        } // Menutup blok if validasi pilihanPemain

        pindahKursor(kolomSuit, 9); // Indentasi sebelum animasi suit di tengah
        const char *tahapan[] = {"Suit...", "Batu...", "Gunting...", "Kertas..."}; // Array string tahapan animasi
        for (int t = 0; t < 4; t++) { // Perulangan for menampilkan 4 tahap animasi suit
            setWarnaTeks(0x3E); // Mengatur warna kuning terang untuk teks animasi
            printf("%s ", tahapan[t]); // Mencetak tahapan animasi
            setWarnaTeks(0x3F); // Mengembalikan warna standar
            fflush(stdout); // Memaksa teks animasi muncul langsung
            Sleep(220); // Jeda 220 ms antar tahap
        } // Menutup loop animasi tahapan
        printf("\n\n"); // Pindah dua baris setelah animasi selesai

        int pilihanKomputer = (rand() % 3) + 1; // Menghasilkan pilihan acak komputer 1 sampai 3 menggunakan modulo (%)
        pindahKursor(kolomSuit, 11); printf("Pilihan Kamu     : %s\n", labelSuit[pilihanPemain]); // Menampilkan pilihan pemain
        pindahKursor(kolomSuit, 12); printf("Pilihan Komputer : %s\n", labelSuit[pilihanKomputer]); // Menampilkan pilihan komputer

        pindahKursor(kolomSuit, 13); // Pindah ke baris hasil
        if (pilihanPemain == pilihanKomputer) { // Percabangan if jika hasil seri
            setWarnaTeks(0x3E); // Mengatur warna kuning terang untuk hasil seri
            printf("Hasil            : SERI!\n"); // Mencetak hasil seri
        } else if ((pilihanPemain == 1 && pilihanKomputer == 2) || // Batu (1) mengalahkan Gunting (2)
                   (pilihanPemain == 2 && pilihanKomputer == 3) || // Gunting (2) mengalahkan Kertas (3)
                   (pilihanPemain == 3 && pilihanKomputer == 1)) { // Kertas (3) mengalahkan Batu (1)
            setWarnaTeks(0x3A); // Mengatur warna hijau terang untuk hasil menang
            printf("Hasil            : KAMU MENANG!\n"); // Mencetak hasil menang
        } else { // Jalur else jika pemain kalah
            setWarnaTeks(0x3C); // Mengatur warna merah terang untuk hasil kalah
            printf("Hasil            : KOMPUTER MENANG!\n"); // Mencetak hasil kalah
        } // Menutup blok percabangan hasil suit
        setWarnaTeks(0x3F); // Mengembalikan warna standar fitur

        pindahKursor(kolomSuit, 15); // Pindah ke baris main lagi
        printf("Main lagi? (Y/T) : "); // Prompt tanya main lagi
        fgets(bufMainLagi, sizeof(bufMainLagi), stdin); // Membaca jawaban main lagi
    } while (tolower((unsigned char)bufMainLagi[0]) == 'y'); // Mengulang jika pengguna menjawab 'y' atau 'Y'
} // Menutup prosedur fiturBatuGuntingKertas

void fiturBendera() { // Definisi prosedur fitur 4: Bendera polos tanpa garis outline dan warna menyatu
    char bufTinggi[20]; // Array char menampung input tinggi per bagian bendera
    system("cls"); // Membersihkan layar konsol sebelum menggambar bendera
    system("color 0F"); // Mengatur latar belakang hitam (0) dan teks putih terang (F)

    setWarnaTeks(0x0B); // Mengatur warna cyan terang pada judul fitur
    printf("\n"); // Jarak atas
    cetakTeksTengah("=== 4. BENDERA ==="); // Mencetak judul fitur Bendera di tengah
    printf("\n\n"); // Jarak bawah judul
    setWarnaTeks(0x0F); // Mengembalikan warna standar konsol

    int kolomPrompt = hitungKolomTengah(46); // Posisi X tengah prompt tinggi bendera
    pindahKursor(kolomPrompt, 4); // Pindah ke baris prompt
    printf("Masukkan tinggi tiap bagian (min 1) : "); // Prompt tinggi bagian atas dan bawah bendera
    fgets(bufTinggi, sizeof(bufTinggi), stdin); // Membaca input tinggi bendera
    int tinggiBagian = atoi(bufTinggi); // Mengonversi input string menjadi integer
    if (tinggiBagian < 1) tinggiBagian = 3; // Menetapkan tinggi default 3 jika input kurang dari 1

    int lebarBendera = tinggiBagian * 6; // Menghitung lebar bendera proporsional terhadap tinggi
    int kolomBendera = hitungKolomTengah(lebarBendera); // Posisi X tengah bendera
    int barisBendera = 6; // Baris awal bendera

    for (int b = 0; b < tinggiBagian; b++) { // Perulangan for mencetak bagian atas bendera tanpa garis outline
        pindahKursor(kolomBendera, barisBendera++); // Posisi X tengah tiap baris bendera
        setWarnaTeks(0xCF); // Mengatur latar merah terang (C) dan teks putih (F)
        for (int k = 0; k < lebarBendera; k++) printf(" "); // Mencetak blok warna bagian atas selebar bendera
        setWarnaTeks(0x0F); // Mengembalikan warna konsol standar
        printf("\n"); // Pindah baris setelah satu baris bagian atas
        fflush(stdout); // Memaksa baris langsung tampil di konsol
        Sleep(100); // Jeda 100 ms untuk efek animasi baris demi baris
    } // Menutup loop bagian atas bendera

    for (int b = 0; b < tinggiBagian; b++) { // Perulangan for mencetak bagian bawah menyatu langsung tanpa garis pembatas
        pindahKursor(kolomBendera, barisBendera++); // Posisi X tengah tiap baris bendera bagian bawah
        setWarnaTeks(0xF0); // Mengatur latar putih terang (F) dan teks hitam (0)
        for (int k = 0; k < lebarBendera; k++) printf(" "); // Mencetak blok warna bagian bawah selebar bendera
        setWarnaTeks(0x0F); // Mengembalikan warna konsol standar
        printf("\n"); // Pindah baris setelah satu baris bagian bawah
        fflush(stdout); // Memaksa baris langsung tampil di konsol
        Sleep(100); // Jeda 100 ms untuk efek animasi baris demi baris
    } // Menutup loop bagian bawah bendera

    pindahKursor(0, barisBendera + 1); // Pindah ke baris bawah bendera
    cetakTeksTengah("Tekan ENTER untuk kembali ke list menu..."); // Teks jeda di tengah layar
    fflush(stdout); // Memaksa teks tampil langsung
    getchar(); // Menunggu satu kali penekanan tombol Enter
} // Menutup prosedur fiturBendera

typedef struct { // Mendefinisikan tipe struktur data Mahasiswa menggunakan typedef struct
    char nim[20]; // Field string menyimpan NIM mahasiswa
    char nama[40]; // Field string menyimpan nama mahasiswa
    float ipk; // Field float menyimpan nilai IPK mahasiswa
    char waktuCatat[30]; // Field string menyimpan waktu pencatatan data
} Mahasiswa; // Nama alias struktur Mahasiswa

void fiturDataMahasiswa() { // Definisi prosedur fitur 5: data mahasiswa dengan array struct dan file handling
    Mahasiswa daftarMhs[KAPASITAS_DATA]; // Array bertipe struktur Mahasiswa untuk menampung data di memori
    int jumlahMhs = 0; // Variabel penghitung jumlah data mahasiswa yang tersimpan di array
    char bufMenu[15], bufAngka[20]; // Array string untuk membaca pilihan menu dan input angka
    int kolomData = hitungKolomTengah(50); // Posisi X tengah blok data mahasiswa

    while (1) { // Loop while utama sub-menu data mahasiswa
        system("cls"); // Membersihkan layar konsol
        system("color 5F"); // Mengatur latar ungu (5) dan teks putih terang (F)
        setWarnaTeks(0x5E); // Mengatur warna kuning terang pada header fitur
        printf("\n"); // Jarak atas
        cetakTeksTengah("=== 5. DATA MAHASISWA ==="); // Mencetak judul fitur data mahasiswa di tengah
        printf("\n\n"); // Jarak bawah judul
        setWarnaTeks(0x5F); // Mengembalikan warna standar fitur

        pindahKursor(kolomData, 4); printf("1. Tambah & Simpan ke File\n"); // Opsi 1: input data lalu simpan ke file teks
        pindahKursor(kolomData, 5); printf("2. Tampilkan Data di Memori\n"); // Opsi 2: tampilkan data dari array struct
        pindahKursor(kolomData, 6); printf("3. Baca Riwayat dari File (data_mhs.txt)\n"); // Opsi 3: baca isi file teks menggunakan fopen("r")
        pindahKursor(kolomData, 7); printf("4. Kembali ke List Menu\n"); // Opsi 4: keluar ke menu utama
        pindahKursor(kolomData, 8); printf("Pilih aksi (1-4) : "); // Prompt input aksi sub-menu
        fgets(bufMenu, sizeof(bufMenu), stdin); // Membaca input pilihan sub-menu
        int aksi = atoi(bufMenu); // Mengonversi input ke integer

        if (aksi == 1) { // Cabang tambah data mahasiswa dan simpan ke file
            if (jumlahMhs >= KAPASITAS_DATA) { // Mengecek apakah array sudah mencapai batas maksimum
                pindahKursor(kolomData, 10); // Pindah ke baris pesan
                printf("[!] Kapasitas data penuh!\n"); // Pesan kapasitas penuh
                Sleep(900); // Jeda singkat
                continue; // Kembali ke awal loop sub-menu
            } // Menutup blok if kapasitas penuh

            pindahKursor(kolomData, 10); // Pindah ke baris input NIM
            printf("Masukkan NIM         : "); // Prompt input NIM
            fgets(daftarMhs[jumlahMhs].nim, sizeof(daftarMhs[jumlahMhs].nim), stdin); // Membaca NIM ke field struct
            daftarMhs[jumlahMhs].nim[strcspn(daftarMhs[jumlahMhs].nim, "\r\n")] = '\0'; // Menghapus newline pada NIM

            pindahKursor(kolomData, 11); // Pindah ke baris input Nama
            printf("Masukkan Nama        : "); // Prompt input nama mahasiswa
            fgets(daftarMhs[jumlahMhs].nama, sizeof(daftarMhs[jumlahMhs].nama), stdin); // Membaca nama lengkap ke field struct
            daftarMhs[jumlahMhs].nama[strcspn(daftarMhs[jumlahMhs].nama, "\r\n")] = '\0'; // Menghapus newline pada nama

            pindahKursor(kolomData, 12); // Pindah ke baris input IPK
            printf("Masukkan IPK (0-4)   : "); // Prompt input IPK
            fgets(bufAngka, sizeof(bufAngka), stdin); // Membaca input IPK sebagai string
            float nilaiIpk = (float)atof(bufAngka); // Mengonversi string ke float menggunakan atof()
            if (nilaiIpk < 0.0f) nilaiIpk = 0.0f; // Membatasi nilai minimum IPK ke 0.0
            if (nilaiIpk > 4.0f) nilaiIpk = 4.0f; // Membatasi nilai maksimum IPK ke 4.0
            daftarMhs[jumlahMhs].ipk = nilaiIpk; // Menyimpan IPK yang sudah divalidasi ke field struct

            ambilWaktuSekarang(daftarMhs[jumlahMhs].waktuCatat, sizeof(daftarMhs[jumlahMhs].waktuCatat)); // Mencatat waktu input data

            FILE *berkas = fopen("data_mhs.txt", "a"); // Membuka file teks dengan mode "a" (append) agar data lama aman
            if (berkas != NULL) { // Memeriksa apakah file berhasil dibuka sebelum ditulis
                fprintf(berkas, "%s | %s | %.2f | %s\n", // Menulis satu baris data terformat ke file teks
                        daftarMhs[jumlahMhs].nim,
                        daftarMhs[jumlahMhs].nama,
                        daftarMhs[jumlahMhs].ipk,
                        daftarMhs[jumlahMhs].waktuCatat); // Argumen nilai field yang ditulis ke file
                fclose(berkas); // Menutup file agar perubahan tersimpan permanen di disk
            } // Menutup blok if berkas != NULL

            jumlahMhs++; // Menambah jumlah data mahasiswa di memori sebanyak 1
            pindahKursor(kolomData, 14); // Pindah ke baris animasi simpan
            animasiTitik("Menyimpan data"); // Animasi proses penyimpanan
            pindahKursor(kolomData, 15); // Pindah ke baris konfirmasi
            setWarnaTeks(0x5A); // Mengatur warna hijau terang pada pesan berhasil
            printf("Data berhasil ditambahkan dan disimpan!\n"); // Notifikasi sukses
            setWarnaTeks(0x5F); // Mengembalikan warna standar
            Sleep(900); // Jeda singkat
        } else if (aksi == 2) { // Cabang menampilkan data mahasiswa yang tersimpan di array
            printf("\n"); // Jarak
            cetakTeksTengah("=== DATA DI MEMORI ==="); // Header daftar data memori di tengah
            printf("\n"); // Pindah baris
            if (jumlahMhs == 0) { // Mengecek jika belum ada data di array
                cetakTeksTengah("Belum ada data mahasiswa di sesi ini."); // Pesan data kosong di tengah
                printf("\n"); // Pindah baris
            } else { // Jalur else jika terdapat data mahasiswa
                for (int idx = 0; idx < jumlahMhs; idx++) { // Perulangan for menelusuri seluruh elemen array
                    char barisMhs[120]; // Buffer baris data mahasiswa
                    snprintf(barisMhs, sizeof(barisMhs), "%d. [%s] %s - IPK: %.2f (%s)",
                             idx + 1, daftarMhs[idx].nim, daftarMhs[idx].nama,
                             daftarMhs[idx].ipk, daftarMhs[idx].waktuCatat); // Menyusun teks mahasiswa
                    cetakTeksTengah(barisMhs); // Mencetak di tengah layar
                    printf("\n"); // Pindah baris
                } // Menutup loop tampilan data memori
            } // Menutup blok if-else jumlahMhs == 0
            printf("\n"); // Baris kosong
            cetakTeksTengah("Tekan ENTER untuk melanjutkan..."); // Pesan jeda di tengah
            fflush(stdout); // Memaksa teks tampil
            getchar(); // Menunggu Enter
        } else if (aksi == 3) { // Cabang membaca isi berkas data_mhs.txt
            FILE *berkasBaca = fopen("data_mhs.txt", "r"); // Membuka file teks dengan mode "r" (read)
            printf("\n"); // Jarak
            cetakTeksTengah("=== ISI FILE data_mhs.txt ==="); // Header isi file di tengah
            printf("\n"); // Pindah baris
            if (berkasBaca == NULL) { // Mengecek jika file belum ada atau gagal dibuka
                cetakTeksTengah("File data_mhs.txt belum tersedia."); // Pesan file tidak ditemukan di tengah
                printf("\n"); // Pindah baris
            } else { // Jalur else jika file berhasil dibuka
                char barisFile[150]; // Array char menampung satu baris isi file
                while (fgets(barisFile, sizeof(barisFile), berkasBaca) != NULL) { // Membaca baris demi baris sampai EOF
                    barisFile[strcspn(barisFile, "\r\n")] = '\0'; // Menghapus newline agar bisa dicetak rata tengah
                    cetakTeksTengah(barisFile); // Mencetak baris dari file ke layar di tengah
                    printf("\n"); // Pindah baris
                } // Menutup loop pembacaan file
                fclose(berkasBaca); // Menutup file setelah selesai dibaca
            } // Menutup blok if-else berkasBaca
            printf("\n"); // Baris kosong
            cetakTeksTengah("Tekan ENTER untuk melanjutkan..."); // Pesan jeda di tengah
            fflush(stdout); // Memaksa teks tampil
            getchar(); // Menunggu Enter
        } else if (aksi == 4) { // Cabang keluar dari sub-menu data mahasiswa ke list menu utama
            return; // Kembali ke menu utama
        } else { // Jalur else jika pilihan sub-menu tidak valid
            pindahKursor(kolomData, 10); // Pindah ke baris pesan
            printf("[!] Pilihan tidak tersedia!\n"); // Pesan pilihan tidak valid
            Sleep(800); // Jeda singkat
        } // Menutup blok percabangan sub-menu data mahasiswa
    } // Menutup loop while fiturDataMahasiswa
} // Menutup prosedur fiturDataMahasiswa

void fiturAuthor() { // Definisi prosedur fitur 6: author dengan bingkai ==== dan 1 ketua + 4 anggota
    const char *barisInfo[] = { // Array pointer string memakai bingkai ==== untuk About Us / Author
        "=========================================",
        "                AUTHOR                   ",
        "=========================================",
        "Ketua gay : Amsal (672026101)",
        "Anggota 1 : Rajezka (672026089)",
        "Anggota 2 : Ruben (672026099)",
        "Anggota 3 : Rehan (672026094)",
        "Anggota 4 : Moses (672026091)",
        "========================================="
    }; // Menutup inisialisasi array barisInfo
    int totalBaris = (int)(sizeof(barisInfo) / sizeof(barisInfo[0])); // Menghitung jumlah baris pada array barisInfo
    int kolomTengah = hitungKolomTengah((int)strlen(barisInfo[0])); // Posisi X tengah bingkai author

    system("cls"); // Membersihkan layar konsol sebelum menampilkan daftar author
    system("color 6F"); // Mengatur latar belakang warna 6 dan teks putih terang (F)
    printf("\n\n"); // Memberi jarak vertikal dari bagian atas layar

    for (int b = 0; b < totalBaris; b++) { // Perulangan for menelusuri tiap baris informasi author
        pindahKursor(kolomTengah, 2 + b); // Memposisikan baris informasi tepat di tengah horizontal layar
        if (b == 1) { // Percabangan if untuk mewarnai baris judul ABOUT US / AUTHOR
            setWarnaTeks(0x6E); // Mengatur warna kuning terang pada judul
        } else if (b == 3) { // Jalur else if untuk menyorot baris Ketua kelompok
            setWarnaTeks(0x6A); // Mengatur warna hijau terang pada baris Ketua
        } else { // Jalur else untuk baris bingkai ==== dan anggota
            setWarnaTeks(0x6F); // Mengatur warna putih terang pada baris lainnya
        } // Menutup percabangan pewarnaan baris author
        for (int k = 0; barisInfo[b][k] != '\0'; k++) { // Perulangan for menelusuri tiap karakter string sampai '\0'
            printf("%c", barisInfo[b][k]); // Mencetak satu karakter ke konsol
            fflush(stdout); // Memaksa karakter tampil langsung sebelum jeda Sleep
            Sleep(10); // Menjeda 10 ms per karakter untuk efek animasi muncul bertahap
        } // Menutup loop pencetakan karakter per baris
        printf("\n"); // Pindah baris setelah satu baris informasi selesai dicetak
    } // Menutup loop seluruh baris author

    setWarnaTeks(0x6F); // Mengembalikan atribut warna ke standar fitur
    printf("\n"); // Memberi baris kosong pemisah
    pindahKursor(0, 12); // Pindah ke baris pesan jeda
    cetakTeksTengah("Tekan ENTER untuk kembali ke list menu..."); // Teks jeda di tengah layar
    fflush(stdout); // Memaksa teks tampil
    getchar(); // Menahan layar hingga pengguna menekan Enter
} // Menutup prosedur fiturAuthor

void fiturKeluar() { // Definisi prosedur fitur 7: exit dengan animasi hitung mundur
    system("cls"); // Membersihkan layar konsol
    system("color 0A"); // Mengatur latar hitam (0) dan teks hijau terang (A)
    const char p1[] = "Terima kasih telah menggunakan program!"; // Pesan penutup 1
    const char p2[] = "Program Tugas Akhir Bahasa C - Selesai."; // Pesan penutup 2
    pindahKursor(hitungKolomTengah((int)strlen(p1)), 9); // Memindahkan kursor ke posisi tengah
    printf("%s", p1); // Mencetak pesan penutup
    pindahKursor(hitungKolomTengah((int)strlen(p2)), 10); // Memindahkan kursor ke baris berikutnya di tengah
    printf("%s", p2); // Mencetak keterangan penutup

    char bufHitung[64]; // Buffer teks hitung mundur
    for (int detik = 3; detik >= 1; detik--) { // Perulangan for hitung mundur dari 3 ke 1
        snprintf(bufHitung, sizeof(bufHitung), "Menutup program dalam %d detik...", detik); // Menyusun teks hitung mundur
        pindahKursor(hitungKolomTengah((int)strlen(bufHitung)), 12); // Memposisikan kursor di tengah pada baris hitung mundur
        printf("%s", bufHitung); // Menampilkan sisa detik sebelum keluar
        fflush(stdout); // Memaksa teks tampil langsung di konsol
        Sleep(1000); // Menjeda 1000 ms (1 detik) tiap hitungan mundur
    } // Menutup loop hitung mundur

    pindahKursor(0, 14); // Memindahkan kursor ke baris bawah sebelum keluar
    exit(0); // Menghentikan eksekusi program dan mengembalikan kode keluar 0
} // Menutup prosedur fiturKeluar