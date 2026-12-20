// VIBRION OS - ls - daftar isi direktori
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

#define BATAS_NAMA 128
#define PANJANG_NAMA      64

static char daftar_nama[BATAS_NAMA][PANJANG_NAMA];
static int terminal = 0;

static int tampilkan_daftar(const char* direktori) {
    if (!*direktori || strlen(direktori) >= 128) {
        print("ls: jalur kosong atau terlalu panjang");
        return 1;
    }
    int n = list_dir(direktori, &daftar_nama[0][0], PANJANG_NAMA, BATAS_NAMA);
    if (n < 0) {
        write(2, "ls: ", sizeof("ls: ") - 1); write(2, direktori, strlen(direktori));
        write(2, ": direktori tidak ditemukan\n", sizeof(": direktori tidak ditemukan\n") - 1);
        return 1;
    }
    // Urutkan nama secara alfabetis dengan pengurutan sisip.
    for (int i = 1; i < n; i++) {
        char t[PANJANG_NAMA];
        strcpy(t, daftar_nama[i]);
        int j = i - 1;
        while (j >= 0 && strcmp(daftar_nama[j], t) > 0) { strcpy(daftar_nama[j + 1], daftar_nama[j]); j--; }
        strcpy(daftar_nama[j + 1], t);
    }
    for (int i = 0; i < n; i++) {
        int folder = 0;
        if (terminal) {
            char jalur[192];
            uint32_t ukuran;
            strcpy(jalur, direktori);
            if (jalur[strlen(jalur) - 1] != '/') strcat(jalur, "/");
            strcat(jalur, daftar_nama[i]);
            int jenis = 0;
            if (file_lstat(jalur, &jenis, &ukuran) == 0 && jenis == 2) {
                char sasaran[256];
                if (readlink(jalur, sasaran, sizeof(sasaran)) < 0) sasaran[0] = '\0';
                write(1, "\033[1;36m", 7);
                write(1, daftar_nama[i], strlen(daftar_nama[i]));
                write(1, "\033[0m -> ", sizeof("\033[0m -> ") - 1);
                write(1, sasaran, strlen(sasaran));
                write(1, "\n", 1);
                continue;
            }
            folder = (jenis == 1);
        }
        if (folder) write(1, "\033[1;34m", 7);
        write(1, daftar_nama[i], strlen(daftar_nama[i]));
        if (folder) write(1, "/\033[0m", 5);
        write(1, "\n", 1);
    }
    return 0;
}

int main(int jumlah_argumen, char** argumen) {
    terminal = isatty(1);
    if (jumlah_argumen < 2) return tampilkan_daftar(".");
    int status = 0;
    for (int i = 1; i < jumlah_argumen; i++) {
        if (jumlah_argumen > 2) { write(1, argumen[i], strlen(argumen[i])); write(1, ":\n", 2); }
        if (tampilkan_daftar(argumen[i])) status = 1;
    }
    return status;
}
