// VIBRION OS - echo - cetak teks
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

int main(int jumlah_argumen, char** argumen) {
    for (int i = 1; i < jumlah_argumen; i++) {
        if (i > 1) write(1, " ", 1);
        write(1, argumen[i], strlen(argumen[i]));
    }
    write(1, "\n", 1);
    return 0;
}
