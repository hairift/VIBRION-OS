// VIBRION OS - kill - kirim sinyal ke proses
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"
#include "string.h"
#include "signal.h"

static void tulis(int deskriptor, const char* s) { write(deskriptor, s, strlen(s)); }

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen < 2) { tulis(2, "cara pakai: kill [-SINYAL] PID...   kill -l\n"); return 2; }
    if (strcmp(argumen[1], "-l") == 0) {
        for (int i = 1; i < 32; i++) {
            char n[12];
            itoa(i, n, 10);
            tulis(1, n); tulis(1, ") SIG"); tulis(1, signal_name(i)); tulis(1, "\n");
        }
        return 0;
    }
    int sinyal = SIGTERM, pertama = 1;
    if (argumen[1][0] == '-' && !(argumen[1][1] >= '0' && argumen[1][1] <= '9' && jumlah_argumen == 2)) {
        sinyal = signal_number(argumen[1] + 1);
        if (sinyal < 0) { tulis(2, "kill: "); tulis(2, argumen[1] + 1); tulis(2, ": sinyal tidak dikenal\n"); return 2; }
        pertama = 2;
    }
    if (pertama >= jumlah_argumen) { tulis(2, "cara pakai: kill [-SINYAL] PID...\n"); return 2; }
    int status = 0;
    for (int i = pertama; i < jumlah_argumen; i++) {
        if (kill(atoi(argumen[i]), sinyal) != 0) {
            tulis(2, "kill: "); tulis(2, argumen[i]); tulis(2, ": proses tidak ditemukan\n");
            status = 1;
        }
    }
    return status;
}
