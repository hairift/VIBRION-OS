// VIBRION OS - theme - lihat atau ubah tema
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

int main(int jumlah_argumen, char** argumen) {
    char path[128];
    if (jumlah_argumen < 2) {
        theme_get(path);
        print(path);
        return 0;
    }
    if (strchr(argumen[1], '/')) strcpy(path, argumen[1]);
    else { strcpy(path, "/system/themes/"); strcat(path, argumen[1]); }
    int n = strlen(path);
    if (n < 5 || strcmp(path + n - 5, ".json") != 0) strcat(path, ".json");
    if (theme_set(path) != 0) {
        write(2, "theme: ", sizeof("theme: ") - 1); write(2, path, strlen(path));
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
