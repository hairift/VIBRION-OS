// VIBRION OS - mv - pindahkan atau ubah nama
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

static void lapor_galat(const char* jalur, const char* pesan) {
    write(2, "mv: ", sizeof("mv: ") - 1);
    write(2, jalur, strlen(jalur)); write(2, ": ", sizeof(": ") - 1);
    write(2, pesan, strlen(pesan)); write(2, "\n", sizeof("\n") - 1);
}

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen != 3) { write(2, "cara pakai: mv SUMBER TUJUAN\n", sizeof("cara pakai: mv SUMBER TUJUAN\n") - 1); return 2; }
    const char* sumber = argumen[1];
    int jenis; uint32_t ukuran;
    char tujuan[256];
    if (strlen(argumen[2]) > 200) { lapor_galat(argumen[2], "nama terlalu panjang"); return 1; }
    strcpy(tujuan, argumen[2]);
    if (file_lstat(sumber, &jenis, &ukuran) != 0) { lapor_galat(sumber, "berkas tidak ditemukan"); return 1; }
    if (file_stat(tujuan, &jenis, &ukuran) == 0 && jenis == 1) {    // ke dalam direktori
        int n = strlen(sumber);
        while (n > 1 && sumber[n - 1] == '/') n--;       // hapus garis miring penutup
        int s = n;
        while (s > 0 && sumber[s - 1] != '/') s--;
        n = strlen(tujuan);
        if (n + strlen(sumber + s) + (n && tujuan[n - 1] != '/') >= sizeof(tujuan)) {
            lapor_galat(tujuan, "jalur terlalu panjang");
            return 1;
        }
        if (n && tujuan[n - 1] != '/') strcat(tujuan, "/");
        strcat(tujuan, sumber + s);
        n = strlen(tujuan);
        while (n > 1 && tujuan[n - 1] == '/') tujuan[--n] = '\0';
    }
    int hasil = rename(sumber, tujuan);
    if (hasil == 0) return 0;
    lapor_galat(hasil == -4 ? sumber : tujuan,
         hasil == -1 ? "tujuan berupa direktori" :
         hasil == -2 ? "direktori tidak ditemukan" :
         hasil == -4 ? "direktori tidak dapat dipindah ke dalam dirinya sendiri" : "gagal memindahkan");
    return 1;
}
