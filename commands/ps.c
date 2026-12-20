// VIBRION OS - ps - daftar proses
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

// Tulis angka rata kanan sesuai lebar kolom.
static void angka(char* tujuan, int v, int w) {
    char t[12];
    int k = 0;
    do { t[k++] = (char)('0' + v % 10); v /= 10; } while (v && k < 11);
    int n = 0;
    while (n + k < w) tujuan[n++] = ' ';
    while (k) tujuan[n++] = t[--k];
    tujuan[n] = '\0';
}

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    proc_info_t* proses;
    int n = proc_list_all(&proses);
    static const char* keadaan[4] = { "siap    ", "menunggu", "selesai ", "terhenti" };
    print("  PID  PPID STATUS    WAKTU  NAMA");
    for (int i = 0; i < n; i++) {
        int s = (proses[i].state >= 0 && proses[i].state <= 3) ? proses[i].state : 0;
        char baris[192], a[16], b[16];
        angka(a, proses[i].pid, 5);
        angka(b, proses[i].parent, 6);
        char t[12];
        angka(t, (int)(proses[i].cpu_ticks / 100), 6);    // Waktu prosesor dalam detik.
        strcpy(baris, a); strcat(baris, b); strcat(baris, " ");
        strcat(baris, keadaan[s]); strcat(baris, t); strcat(baris, "s  "); strcat(baris, proses[i].name);
        print(baris);
    }
    return 0;
}
