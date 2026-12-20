// VIBRION OS - kill - kirim sinyal ke proses
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"
#include "string.h"
#include "signal.h"

static void say(int fd, const char* s) { write(fd, s, strlen(s)); }

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen < 2) { say(2, "cara pakai: kill [-SINYAL] PID...   kill -l\n"); return 2; }
    if (strcmp(argumen[1], "-l") == 0) {
        for (int i = 1; i < 32; i++) {
            char n[12];
            itoa(i, n, 10);
            say(1, n); say(1, ") SIG"); say(1, signal_name(i)); say(1, "\n");
        }
        return 0;
    }
    int sig = SIGTERM, first = 1;
    if (argumen[1][0] == '-' && !(argumen[1][1] >= '0' && argumen[1][1] <= '9' && jumlah_argumen == 2)) {
        sig = signal_number(argumen[1] + 1);
        if (sig < 0) { say(2, "kill: "); say(2, argumen[1] + 1); say(2, ": sinyal tidak dikenal\n"); return 2; }
        first = 2;
    }
    if (first >= jumlah_argumen) { say(2, "cara pakai: kill [-SINYAL] PID...\n"); return 2; }
    int status = 0;
    for (int i = first; i < jumlah_argumen; i++) {
        if (kill(atoi(argumen[i]), sig) != 0) {
            say(2, "kill: "); say(2, argumen[i]); say(2, ": proses tidak ditemukan\n");
            status = 1;
        }
    }
    return status;
}
