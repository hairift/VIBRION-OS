// VIBRION OS - grep - cari baris berisi teks
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

static char penyangga[4096];
static char baris[1024];
static int  panjang = 0, ditemukan = 0, abaikan_kapital = 0;
static const char* dicari;

// Ubah huruf kapital Latin-9 menjadi huruf kecil.
static unsigned char huruf_kecil(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    if (c >= 0xC0 && c <= 0xDE && c != 0xD7) return c + 32;
    return c;
}

static int memuat(const char* s, const char* t) {
    if (!abaikan_kapital) return strstr(s, t) != 0;
    for (; *s; s++) {
        int k = 0;
        while (t[k] && s[k] && huruf_kecil((unsigned char)s[k]) == huruf_kecil((unsigned char)t[k])) k++;
        if (!t[k]) return 1;
    }
    return !*t;
}

static void akhir_baris(void) {
    baris[panjang] = '\0';
    if (memuat(baris, dicari)) {
        write(1, baris, panjang);
        write(1, "\n", 1);
        ditemukan++;
    }
    panjang = 0;
}

static void pindai(const char* p, int n) {
    for (int i = 0; i < n; i++) {
        if (p[i] == '\n') akhir_baris();
        else if (panjang < (int)sizeof(baris) - 1) baris[panjang++] = p[i];
    }
}

int main(int jumlah_argumen, char** argumen) {
    int pertama = 1;
    if (jumlah_argumen > 1 && strcmp(argumen[1], "-i") == 0) { abaikan_kapital = 1; pertama = 2; }
    if (jumlah_argumen <= pertama) { write(2, "cara pakai: grep [-i] TEKS [BERKAS...]\n", sizeof("cara pakai: grep [-i] TEKS [BERKAS...]\n") - 1); return 2; }
    dicari = argumen[pertama];
    if (jumlah_argumen <= pertama + 1) {
        int n;
        while ((n = read(0, penyangga, sizeof(penyangga))) > 0) pindai(penyangga, n);
    } else {
        for (int i = pertama + 1; i < jumlah_argumen; i++) {
            uint32_t ukuran = 0, dibaca = 0;
            int n = load_file_part(argumen[i], penyangga, 0, sizeof(penyangga), &ukuran);
            if (n < 0) { write(2, "grep: berkas tidak ditemukan\n", sizeof("grep: berkas tidak ditemukan\n") - 1); continue; }
            while (n > 0) {
                pindai(penyangga, n);
                dibaca += n;
                if (dibaca >= ukuran) break;
                n = load_file_part(argumen[i], penyangga, dibaca, sizeof(penyangga), &ukuran);
            }
            if (panjang) akhir_baris();
        }
    }
    if (panjang) akhir_baris();
    return ditemukan ? 0 : 1;
}
