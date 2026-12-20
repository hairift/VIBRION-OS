// VIBRION OS - dmesg - baca catatan kernel
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    static char penyangga[16384];
    int n = klog_read(penyangga, sizeof(penyangga));
    write(1, penyangga, n);
    return 0;
}
