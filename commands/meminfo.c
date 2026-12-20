// VIBRION OS - meminfo - periksa penggunaan memori
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    sys_info_t s;
    sys_info(&s);
    print("Kernel heap:");
    printf("  used  %d KB\n", s.heap_used / 1024);
    printf("  free  %d KB\n", s.heap_free / 1024);
    print("App RAM (4 KB pages):");
    printf("  used  %d MB\n", s.frames_used / 256);
    printf("  free  %d MB\n", s.frames_free / 256);
    return 0;
}
