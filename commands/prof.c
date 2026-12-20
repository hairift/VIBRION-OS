// VIBRION OS - prof - ukur waktu eksekusi proses
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"
#include "string.h"

#define MAXS 4096
static uint32_t sampel[MAXS];

static void tulis(const char* t) { write(1, t, strlen(t)); }
static void hex(uint32_t v) {
    char b[11] = "0x";
    for (int i = 0; i < 8; i++) { int d = (v >> (28 - 4 * i)) & 15; b[2 + i] = (char)(d < 10 ? '0' + d : 'a' + d - 10); }
    b[10] = 0;
    tulis(b);
}

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen < 2) { tulis("cara pakai: prof PID [DETIK]\n"); return 2; }
    int pid = atoi(argumen[1]), detik = jumlah_argumen > 2 ? atoi(argumen[2]) : 5;
    if (detik < 1) detik = 1;
    if (profile_start(pid) != 0) { tulis("prof: gagal memulai\n"); return 1; }
    sleep_ticks((uint32_t)detik * 100);
    int n = profile_stop(sampel, MAXS);
    if (n > MAXS) n = MAXS;
    if (n <= 0) { tulis("prof: tidak ada sampel, periksa apakah proses masih berjalan\n"); return 1; }
    // Kelompokkan per 64 bita, lalu urutkan berdasarkan banyaknya sampel.
    for (int i = 0; i < n; i++) sampel[i] &= ~63u;
    static uint32_t alamat[MAXS]; static int jumlah[MAXS];
    int k = 0;
    for (int i = 0; i < n; i++) {
        int j = 0;
        while (j < k && alamat[j] != sampel[i]) j++;
        if (j == k) { alamat[k] = sampel[i]; jumlah[k] = 0; k++; }
        jumlah[j]++;
    }
    char b[16];
    itoa(n, b, 10);
    tulis(b); tulis(" sampel\n");
    for (int baris = 0; baris < 25 && baris < k; baris++) {
        int terbanyak = baris;
        for (int j = baris + 1; j < k; j++) if (jumlah[j] > jumlah[terbanyak]) terbanyak = j;
        uint32_t tk = alamat[baris]; int tc = jumlah[baris];
        alamat[baris] = alamat[terbanyak]; jumlah[baris] = jumlah[terbanyak];
        alamat[terbanyak] = tk; jumlah[terbanyak] = tc;
        itoa(jumlah[baris] * 100 / n, b, 10);
        int l = strlen(b);
        while (l++ < 3) tulis(" ");
        tulis(b); tulis("%  ");
        hex(alamat[baris]);
        if (alamat[baris] < 0x40000000u) tulis("  kernel");
        tulis("\n");
    }
    return 0;
}
