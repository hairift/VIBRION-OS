// VIBRION OS - ln - buat tautan keras atau simbolis
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

static void lapor_galat(const char* jalur, const char* pesan) {
    write(2, "ln: ", sizeof("ln: ") - 1);
    write(2, jalur, strlen(jalur)); write(2, ": ", sizeof(": ") - 1);
    write(2, pesan, strlen(pesan)); write(2, "\n", sizeof("\n") - 1);
}

int main(int jumlah_argumen, char** argumen) {
    int simbolis = 0, i = 1;
    if (jumlah_argumen > 1 && strcmp(argumen[1], "-s") == 0) { simbolis = 1; i = 2; }
    if (jumlah_argumen - i != 2) { write(2, "cara pakai: ln [-s] TARGET NAMA\n", sizeof("cara pakai: ln [-s] TARGET NAMA\n") - 1); return 2; }
    const char* sasaran = argumen[i];
    char nama[256];
    int jenis; uint32_t ukuran;
    if (strlen(argumen[i + 1]) > 200) { lapor_galat(argumen[i + 1], "nama terlalu panjang"); return 1; }
    strcpy(nama, argumen[i + 1]);
    if (file_stat(nama, &jenis, &ukuran) == 0 && jenis == 1) {    // ke dalam direktori
        int n = strlen(sasaran);
        while (n > 1 && sasaran[n - 1] == '/') n--;
        int s = n;
        while (s > 0 && sasaran[s - 1] != '/') s--;
        int k = strlen(nama);
        if (k + (k && nama[k - 1] != '/') + (n - s) >= sizeof(nama)) {
            lapor_galat(nama, "jalur terlalu panjang");
            return 1;
        }
        if (k && nama[k - 1] != '/') strcat(nama, "/");
        k = strlen(nama);
        for (int j = s; j < n; j++) nama[k++] = sasaran[j];
        nama[k] = '\0';
    }
    if (!simbolis && file_lstat(sasaran, &jenis, &ukuran) != 0) { lapor_galat(sasaran, "berkas tidak ditemukan"); return 1; }
    int hasil = simbolis ? symlink(sasaran, nama) : link(sasaran, nama);
    if (hasil == 0) return 0;
    lapor_galat(hasil == -1 ? sasaran : nama,
         hasil == -1 ? "direktori hanya mendukung tautan simbolis (ln -s)" :
         hasil == -2 ? "direktori tidak ditemukan" :
         hasil == -3 ? "sudah ada" : "gagal membuat tautan");
    return 1;
}
