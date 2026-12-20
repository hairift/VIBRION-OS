// VIBRION OS - theme - lihat atau ubah tema
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

int main(int jumlah_argumen, char** argumen) {
    char jalur[128];
    if (jumlah_argumen < 2) {
        theme_get(jalur);
        print(jalur);
        return 0;
    }
    const char *awalan = strchr(argumen[1], '/') ? "" : "/system/themes/";
    int n = strlen(argumen[1]);
    const char *akhiran = n >= 5 && !strcmp(argumen[1]+n-5, ".json") ? "" : ".json";
    if (!n || strlen(awalan) + n + strlen(akhiran) >= sizeof(jalur)) {
        print("theme: jalur kosong atau terlalu panjang");
        return 2;
    }
    strcpy(jalur, awalan);
    strcat(jalur, argumen[1]);
    strcat(jalur, akhiran);
    if (theme_set(jalur) != 0) {
        write(2, "theme: ", sizeof("theme: ") - 1); write(2, jalur, strlen(jalur));
        write(2, ": tema tidak ditemukan atau tidak valid\n", sizeof(": tema tidak ditemukan atau tidak valid\n") - 1);
        return 1;
    }
    int de = desktop_pid();
    if (de) {
        msg_t m;
        m.type = THEME_CHANGED;
        msg_send(de, &m);
    }
    return 0;
}
