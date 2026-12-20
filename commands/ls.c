// VIBRION OS - ls - daftar isi direktori
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

#define MAX_NAMES 128
#define NAME      64

static char names[MAX_NAMES][NAME];
static int tty = 0;

static int list(const char* where) {
    int n = list_dir(where, &names[0][0], NAME, MAX_NAMES);
    if (n < 0) {
        write(2, "ls: ", sizeof("ls: ") - 1); write(2, where, strlen(where));
        write(2, ": direktori tidak ditemukan\n", sizeof(": direktori tidak ditemukan\n") - 1);
        return 1;
    }
    // Alphabetical order (insertion sort: they are few)
    for (int i = 1; i < n; i++) {
        char t[NAME];
        strcpy(t, names[i]);
        int j = i - 1;
        while (j >= 0 && strcmp(names[j], t) > 0) { strcpy(names[j + 1], names[j]); j--; }
        strcpy(names[j + 1], t);
    }
    for (int i = 0; i < n; i++) {
        int dir = 0;
        if (tty) {
            char path[192];
            uint32_t size;
            strcpy(path, where);
            if (path[strlen(path) - 1] != '/') strcat(path, "/");
            strcat(path, names[i]);
            int type = 0;
            if (file_lstat(path, &type, &size) == 0 && type == 2) {
                char to[256];
                if (readlink(path, to, sizeof(to)) < 0) to[0] = '\0';
                write(1, "\033[1;36m", 7);
                write(1, names[i], strlen(names[i]));
                write(1, "\033[0m -> ", 9);
                write(1, to, strlen(to));
                write(1, "\n", 1);
                continue;
            }
            dir = (type == 1);
        }
        if (dir) write(1, "\033[1;34m", 7);
        write(1, names[i], strlen(names[i]));
        if (dir) write(1, "/\033[0m", 5);
        write(1, "\n", 1);
    }
    return 0;
}

int main(int jumlah_argumen, char** argumen) {
    tty = isatty(1);
    if (jumlah_argumen < 2) return list(".");
    int status = 0;
    for (int i = 1; i < jumlah_argumen; i++) {
        if (jumlah_argumen > 2) { write(1, argumen[i], strlen(argumen[i])); write(1, ":\n", 2); }
        if (list(argumen[i])) status = 1;
    }
    return status;
}
