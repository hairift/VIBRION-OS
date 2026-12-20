// VIBRION OS - cp - salin berkas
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

static char penyangga[4096];

// Periksa jalur sebelum membuka tujuan karena O_TRUNC menghapus isi lama.
int salin(const char* sumber, const char* sasaran) {
    int jenis; uint32_t ukuran;
    char tujuan[256];
    if (strlen(sasaran) >= sizeof(tujuan)) { lapor_galat("cp", sasaran, "jalur terlalu panjang"); return 1; }
    strcpy(tujuan, sasaran);
    if (file_stat(sasaran, &jenis, &ukuran) == 0 && jenis == 1) {     // di dalam direktori
        const char* nama = strrchr(sumber, '/') ? strrchr(sumber, '/') + 1 : sumber;
        int panjang = strlen(tujuan);
        if (panjang + strlen(nama) + (panjang && tujuan[panjang - 1] != '/') >= sizeof(tujuan)) {
            lapor_galat("cp", sasaran, "jalur terlalu panjang");
            return 1;
        }
        if (panjang && tujuan[panjang - 1] != '/') strcat(tujuan, "/");
        strcat(tujuan, nama);
    }
    if (file_stat(sumber, &jenis, &ukuran) != 0) { lapor_galat("cp", sumber, "berkas tidak ditemukan"); return 1; }
    if (jenis == 1) { lapor_galat("cp", sumber, "berupa direktori"); return 1; }
    int sama = berkas_sama(sumber, tujuan);
    if (sama < 0) { lapor_galat("cp", sumber, "gagal memeriksa sumber"); return 1; }
    if (sama) { lapor_galat("cp", sumber, "sumber dan tujuan sama"); return 1; }
    int masukan = open(sumber, O_RDONLY);
    if (masukan < 0) { lapor_galat("cp", sumber, "gagal membaca"); return 1; }
    int keluaran = open(tujuan, O_WRONLY | O_CREAT | O_TRUNC);
    if (keluaran < 0) { close(masukan); lapor_galat("cp", tujuan, "gagal menulis"); return 1; }
    int panjang;
    int gagal = 0;
    while ((panjang = read(masukan, penyangga, sizeof(penyangga))) > 0) {
        int posisi = 0;
        while (posisi < panjang) {
            int jumlah = write(keluaran, penyangga + posisi, panjang - posisi);
            if (jumlah <= 0) { gagal = 1; break; }
            posisi += jumlah;
        }
        if (gagal) break;
    }
    close(masukan);
    if (close(keluaran) < 0) gagal = 1;
    if (panjang < 0 || gagal) {
        lapor_galat("cp", tujuan, "penyalinan tidak lengkap");
        return 1;
    }
    return 0;
}

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen != 3) { write(2, "cara pakai: cp SUMBER TUJUAN\n", sizeof("cara pakai: cp SUMBER TUJUAN\n") - 1); return 2; }
    return salin(argumen[1], argumen[2]);
}
