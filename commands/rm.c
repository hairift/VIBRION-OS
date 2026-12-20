// VIBRION OS - rm - hapus berkas
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

static void lapor_galat(const char* perintah, const char* jalur, const char* pesan) {
    write(2, perintah, strlen(perintah)); write(2, ": ", sizeof(": ") - 1);
    write(2, jalur, strlen(jalur)); write(2, ": ", sizeof(": ") - 1);
    write(2, pesan, strlen(pesan)); write(2, "\n", sizeof("\n") - 1);
}

int main(int jumlah_argumen, char** argumen) {
    int ricorsivo = 0, status = 0, i = 1;
    if (jumlah_argumen > 1 && strcmp(argumen[1], "-r") == 0) { ricorsivo = 1; i = 2; }
    if (i >= jumlah_argumen) { write(2, "cara pakai: rm [-r] BERKAS...\n", sizeof("cara pakai: rm [-r] BERKAS...\n") - 1); return 2; }
    for (; i < jumlah_argumen; i++) {
        int t; uint32_t sz;
        // file_lstat: a symbolic link (type 2) is removed itself, never pesan it names
        if (file_lstat(argumen[i], &t, &sz) != 0) { lapor_galat("rm", argumen[i], "berkas tidak ditemukan"); status = 1; continue; }
        if (t == 1 && !ricorsivo) { lapor_galat("rm", argumen[i], "berupa direktori (use rm -r)"); status = 1; continue; }
        int r = (t == 1) ? rmdir_all(argumen[i]) : unlink(argumen[i]);
        if (r != 0) { lapor_galat("rm", argumen[i], "gagal menghapus"); status = 1; }
    }
    return status;
}
