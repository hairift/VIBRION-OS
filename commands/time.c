// VIBRION OS - time - lihat tanggal dan waktu aktif
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    rtc_time_t jam;
    get_time(&jam);
    sys_info_t sistem;
    sys_info(&sistem);
    unsigned int detik = sistem.uptime_ticks / 100;
    // Susun dua digit secara manual karena printf belum mendukung lebar angka.
    char hasil[40];
    int v[6] = { jam.day, jam.month, jam.year, jam.hour, jam.minute, jam.second };
    const char* pemisah = "//\0::";
    int k = 0;
    for (int i = 0; i < 6; i++) {
        if (i == 2) { hasil[k++] = '2'; hasil[k++] = '0'; }
        hasil[k++] = (char)('0' + (v[i] / 10) % 10);
        hasil[k++] = (char)('0' + v[i] % 10);
        if (i < 5) hasil[k++] = (i == 2) ? ' ' : pemisah[i];
    }
    hasil[k] = '\0';
    print(hasil);
    printf("aktif selama %d menit %d detik\n", detik / 60, detik % 60);
    return 0;
}
