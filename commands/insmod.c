// VIBRION OS - insmod - muat pengandar kernel
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

static char keluaran[4096];

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen < 2) { write(2, "cara pakai: insmod PENGANDAR.drv\n", sizeof("cara pakai: insmod PENGANDAR.drv\n") - 1); return 2; }
    int n = kcmd("insmod", argumen[1], keluaran, sizeof(keluaran));
    if (n < 0) return 1;
    write(1, keluaran, n);
    return 0;
}
