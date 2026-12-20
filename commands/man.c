// VIBRION OS - man - baca manual sistem
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"
#include "string.h"
#include "fcntl.h"

#define FOLDER_MANUAL  "/system/man/"
#define BATAS_HALAMAN 16384
#define JUMLAH_NAMA    128
#define PANJANG_NAMA 32

static char halaman[BATAS_HALAMAN + 1];
static char daftar_nama[JUMLAH_NAMA][PANJANG_NAMA];

static void tulis(int deskriptor, const char* s) { write(deskriptor, s, strlen(s)); }

// Kembalikan panjang halaman atau -1 jika tidak tersedia.
static int muat(const char* nama) {
    char jalur[96];
    if (strlen(nama) > 40 || strchr(nama, '/')) return -1;
    strcpy(jalur, FOLDER_MANUAL);
    strcat(jalur, nama);
    int deskriptor = open(jalur, O_RDONLY);
    if (deskriptor < 0) return -1;
    int n = 0, r;
    while (n < BATAS_HALAMAN && (r = read(deskriptor, halaman + n, BATAS_HALAMAN - n)) > 0) n += r;
    close(deskriptor);
    halaman[n] = '\0';
    return n;
}

// Ambil ringkasan setelah tanda hubung pada baris di bawah NAMA.

static void ringkas(char* keluaran, int batas) {
    keluaran[0] = '\0';
    char* teks = strstr(halaman, "NAMA\n");
    if (!teks) return;
    teks += 5;
    char* akhir = strchr(teks, '\n');
    char* pemisah = strstr(teks, " - ");
    if (!pemisah || (akhir && pemisah > akhir)) return;
    pemisah += 3;
    int k = 0;
    while (pemisah[k] && pemisah[k] != '\n' && k < batas - 1) { keluaran[k] = pemisah[k]; k++; }
    keluaran[k] = '\0';
}

static char huruf_kecil(char c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }

static int memuat(const char* s, const char* w) {
    for (; *s; s++) {
        int k = 0;
        while (w[k] && s[k] && huruf_kecil(s[k]) == huruf_kecil(w[k])) k++;
        if (!w[k]) return 1;
    }
    return 0;
}

// Tampilkan satu baris per halaman yang cocok.
static int tampilkan_daftar(const char* kata) {
    int n = list_dir(FOLDER_MANUAL, &daftar_nama[0][0], PANJANG_NAMA, JUMLAH_NAMA);
    if (n <= 0) { tulis(2, "man: tidak ada manual di " FOLDER_MANUAL "\n"); return 1; }
    for (int i = 1; i < n; i++) {                 // Urutkan secara alfabetis.
        char t[PANJANG_NAMA];
        strcpy(t, daftar_nama[i]);
        int j = i - 1;
        while (j >= 0 && strcmp(daftar_nama[j], t) > 0) { strcpy(daftar_nama[j + 1], daftar_nama[j]); j--; }
        strcpy(daftar_nama[j + 1], t);
    }
    int ditemukan = 0;
    for (int i = 0; i < n; i++) {
        char ringkasan[80];
        if (muat(daftar_nama[i]) < 0) continue;
        ringkas(ringkasan, sizeof(ringkasan));
        if (kata && !memuat(daftar_nama[i], kata) && !memuat(ringkasan, kata)) continue;
        tulis(1, "  ");
        tulis(1, daftar_nama[i]);
        for (int k = strlen(daftar_nama[i]); k < 11; k++) tulis(1, " ");
        tulis(1, ringkasan);
        tulis(1, "\n");
        ditemukan++;
    }
    if (kata && !ditemukan) { tulis(2, "man: tidak ditemukan "); tulis(2, kata); tulis(2, "\n"); return 1; }
    if (!kata) tulis(1, "Ketik man NAMA untuk membuka halaman.\n");
    return 0;
}

// Sorot judul bagian ketika keluaran menuju terminal.
static void tampilkan(void) {
    int terminal = isatty(1);
    char* teks = halaman;
    while (*teks) {
        char* akhir = strchr(teks, '\n');
        int panjang = akhir ? (int)(akhir - teks) : (int)strlen(teks);
        int judul = terminal && panjang > 0 && teks[0] != ' ';
        if (judul) tulis(1, "\033[97m");
        write(1, teks, panjang);
        if (judul) tulis(1, "\033[0m");
        tulis(1, "\n");
        if (!akhir) break;
        teks = akhir + 1;
    }
}

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen < 2) return tampilkan_daftar(0);
    if (strcmp(argumen[1], "-k") == 0) {
        if (jumlah_argumen < 3) { tulis(2, "cara pakai: man -k KATA\n"); return 2; }
        return tampilkan_daftar(argumen[2]);
    }
    int status = 0;
    for (int i = 1; i < jumlah_argumen; i++) {
        if (muat(argumen[i]) < 0) {
            tulis(2, "man: tidak ada halaman untuk "); tulis(2, argumen[i]); tulis(2, " (ketik man untuk daftar)\n");
            status = 1;
            continue;
        }
        if (i > 1) tulis(1, "\n");
        tampilkan();
    }
    return status;
}
