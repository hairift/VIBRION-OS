// VIBRION OS - desktop - buka antarmuka grafis
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

#define DESKTOP "/system/de.edxi"

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    if (desktop_pid() > 0) {
        const char* e = "desktop: desktop sudah berjalan\n";
        write(2, e, strlen(e));
        return 1;
    }
    int pid = spawn(DESKTOP, "de", -1, -1, -1);
    if (pid < 0) {
        const char* e = "desktop: tidak menemukan " DESKTOP "\n";
        write(2, e, strlen(e));
        return 1;
    }
    int kode_keluar = 0;
    waitpid(pid, &kode_keluar);
    return 0;
}
