// VIBRION OS - ps - daftar proses
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

// A number right-aligned in w columns (printf has no "%5d")
static void number(char* dst, int v, int w) {
    char t[12];
    int k = 0;
    do { t[k++] = (char)('0' + v % 10); v /= 10; } while (v && k < 11);
    int n = 0;
    while (n + k < w) dst[n++] = ' ';
    while (k) dst[n++] = t[--k];
    dst[n] = '\0';
}

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    proc_info_t* p;
    int n = proc_list_all(&p);
    static const char* state[4] = { "ready  ", "waiting", "done   ", "stopped" };
    print("  PID  PPID STATE      TIME  NAME");
    for (int i = 0; i < n; i++) {
        int s = (p[i].state >= 0 && p[i].state <= 3) ? p[i].state : 0;
        char line[80], a[8], b[8];
        number(a, p[i].pid, 5);
        number(b, p[i].parent, 6);
        char t[12];
        number(t, (int)(p[i].cpu_ticks / 100), 6);    // seconds of processor time
        strcpy(line, a); strcat(line, b); strcat(line, " ");
        strcat(line, state[s]); strcat(line, t); strcat(line, "s  "); strcat(line, p[i].name);
        print(line);
    }
    return 0;
}
