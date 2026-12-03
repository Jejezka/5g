#ifndef HELPER_H
#define HELPER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <conio.h>
#include <windows.h>

#define MAX 100

struct Mhs {
    char nama[50];
    float nilai;
    char wkt[30];
};

extern struct Mhs mhs[MAX];
extern int nMhs;

void tunggu() {
    char b[10];
    printf("\nTekan ENTER untuk kembali...");
    fgets(b, sizeof(b), stdin);
}

void bacaStr(char s[], int n) {
    int p;
    fgets(s, n, stdin);
    p = strlen(s);
    if (p > 0 && s[p - 1] == '\n') {
        s[p - 1] = '\0';
    }
}

long bacaInt(const char p[], long min) {
    char b[30];
    long v;
    int ok = 0;
    while (ok == 0) {
        printf("%s", p);
        if (scanf("%ld", &v) == 1) {
            getchar();
            if (v >= min) {
                ok = 1;
            } else {
                printf("Input tidak valid!\n");
            }
        } else {
            bacaStr(b, 30);
            printf("Input tidak valid!\n");
        }
    }
    return v;
}

void waktu(char s[]) {
    time_t t = time(NULL);
    strftime(s, 30, "%d-%m-%Y %H:%M:%S", localtime(&t));
}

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

int login() {
    char u[30], p[30], ch;
    int i, sukses = 0;
    system("color 8f");
    system("cls");
    printf("\t\t\t\tSELAMAT DATANG DI TUGAS RANCANG KELOMPOK\n\n");
    while (sukses == 0) {
        printf("\t\t\t\tUSERNAME : ");
        bacaStr(u, 30);
        printf("\t\t\t\tPASSWORD : ");
        i = 0;
        ch = 0;
        while (ch != 13) {
            ch = _getch();
            if (ch == 8 && i > 0) {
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

#endif