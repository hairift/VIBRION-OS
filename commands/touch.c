// VIBRION OS - touch - buat berkas kosong
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"
#include "fcntl.h"

static void lapor_galat(const char* perintah, const char* jalur, const char* pesan) {
    write(2, perintah, strlen(perintah)); write(2, ": ", sizeof(": ") - 1);
    write(2, jalur, strlen(jalur)); write(2, ": ", sizeof(": ") - 1);
    write(2, pesan, strlen(pesan)); write(2, "\n", sizeof("\n") - 1);
}

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen < 2) { write(2, "cara pakai: touch BERKAS...\n", sizeof("cara pakai: touch BERKAS...\n") - 1); return 2; }
    int status = 0;
    for (int i = 1; i < jumlah_argumen; i++) {
        int t; uint32_t ukuran;
        if (file_stat(argumen[i], &t, &ukuran) == 0) continue;
        int deskriptor = open(argumen[i], O_WRONLY | O_CREAT);
        if (deskriptor < 0) { lapor_galat("touch", argumen[i], "gagal membuat"); status = 1; continue; }
        close(deskriptor);
    }
    return status;
}
