// VIBRION OS - time - lihat tanggal dan waktu aktif
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    rtc_time_t t;
    get_time(&t);
    sys_info_t s;
    sys_info(&s);
    unsigned int sec = s.uptime_ticks / 100;
    // Due cifre per ciascuno (printf non conosce "%02d")
    char r[40];
    int v[6] = { t.day, t.month, t.year, t.hour, t.minute, t.second };
    const char* sep = "//\0::";
    int k = 0;
    for (int i = 0; i < 6; i++) {
        if (i == 2) { r[k++] = '2'; r[k++] = '0'; }
        r[k++] = (char)('0' + (v[i] / 10) % 10);
        r[k++] = (char)('0' + v[i] % 10);
        if (i < 5) r[k++] = (i == 2) ? ' ' : sep[i];
    }
    r[k] = '\0';
    print(r);
    printf("up for %d min %d s\n", sec / 60, sec % 60);
    return 0;
}
