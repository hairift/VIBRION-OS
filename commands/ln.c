// VIBRION OS - ln - buat tautan keras atau simbolis
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

static void lapor_galat(const char* jalur, const char* pesan) {
    write(2, "ln: ", sizeof("ln: ") - 1);
    write(2, jalur, strlen(jalur)); write(2, ": ", sizeof(": ") - 1);
    write(2, pesan, strlen(pesan)); write(2, "\n", sizeof("\n") - 1);
}

int main(int jumlah_argumen, char** argumen) {
    int sym = 0, i = 1;
    if (jumlah_argumen > 1 && strcmp(argumen[1], "-s") == 0) { sym = 1; i = 2; }
    if (jumlah_argumen - i != 2) { write(2, "cara pakai: ln [-s] TARGET NAMA\n", sizeof("cara pakai: ln [-s] TARGET NAMA\n") - 1); return 2; }
    const char* target = argumen[i];
    char name[256];
    int t; uint32_t sz;
    if (strlen(argumen[i + 1]) > 200) { lapor_galat(argumen[i + 1], "nama terlalu panjang"); return 1; }
    strcpy(name, argumen[i + 1]);
    if (file_stat(name, &t, &sz) == 0 && t == 1) {    // into a folder
        int n = strlen(target);
        while (n > 1 && target[n - 1] == '/') n--;
        int s = n;
        while (s > 0 && target[s - 1] != '/') s--;
        int k = strlen(name);
        if (k + (k && name[k - 1] != '/') + (n - s) >= sizeof(name)) {
            lapor_galat(name, "jalur terlalu panjang");
            return 1;
        }
        if (k && name[k - 1] != '/') strcat(name, "/");
        k = strlen(name);
        for (int j = s; j < n; j++) name[k++] = target[j];
        name[k] = '\0';
    }
    if (!sym && file_lstat(target, &t, &sz) != 0) { lapor_galat(target, "berkas tidak ditemukan"); return 1; }
    int r = sym ? symlink(target, name) : link(target, name);
    if (r == 0) return 0;
    lapor_galat(r == -1 ? target : name,
         r == -1 ? "direktori hanya mendukung tautan simbolis (ln -s)" :
         r == -2 ? "direktori tidak ditemukan" :
         r == -3 ? "sudah ada" : "gagal membuat tautan");
    return 1;
}
