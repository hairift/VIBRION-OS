// VIBRION OS - meminfo - periksa penggunaan memori
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    sys_info_t sistem;
    sys_info(&sistem);
    print("Memori dinamis kernel");
    printf("  terpakai  %d KiB\n", sistem.heap_used / 1024);
    printf("  tersedia  %d KiB\n", sistem.heap_free / 1024);
    print("RAM aplikasi (halaman 4 KiB)");
    printf("  terpakai  %d MiB\n", sistem.frames_used / 256);
    printf("  tersedia  %d MiB\n", sistem.frames_free / 256);
    return 0;
}
