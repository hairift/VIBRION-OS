// VIBRION OS - uname - lihat versi sistem
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "../identitas.h"
#include "stdio.h"

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    print("VIBRION OS " VERSI_VIBRION " i686");
    print("Pengembang VIBRION OS: " PENGEMBANG_VIBRION);
    return 0;
}
