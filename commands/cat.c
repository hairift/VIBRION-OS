// VIBRION OS - cat - tampilkan isi berkas
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

static char penyangga[4096];

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen < 2) {
        int n;
        while ((n = read(0, penyangga, sizeof(penyangga))) > 0) write(1, penyangga, n);
        return 0;
    }
    int status = 0;
    for (int i = 1; i < jumlah_argumen; i++) {
        uint32_t size = 0, letti = 0;
        int n = load_file_part(argumen[i], penyangga, 0, sizeof(penyangga), &size);
        if (n < 0) {
            write(2, "cat: ", sizeof("cat: ") - 1); write(2, argumen[i], strlen(argumen[i]));
            write(2, ": berkas tidak ditemukan\n", sizeof(": berkas tidak ditemukan\n") - 1);
            status = 1;
            continue;
        }
        // Il file si legge a pezzi: puo' essere piu' grande del buffer
        while (n > 0) {
            write(1, penyangga, n);
            letti += n;
            if (letti >= size) break;
            n = load_file_part(argumen[i], penyangga, letti, sizeof(penyangga), &size);
        }
    }
    return status;
}
