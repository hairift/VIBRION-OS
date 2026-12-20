// VIBRION OS - grep - cari baris berisi teks
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

static char buf[4096];
static char line[1024];
static int  len = 0, found = 0, nocase = 0;
static const char* wanted;

// Latin-9 letters to lower case: A-Z and the accented capitals
static unsigned char lower(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    if (c >= 0xC0 && c <= 0xDE && c != 0xD7) return c + 32;
    return c;
}

static int contains(const char* s, const char* t) {
    if (!nocase) return strstr(s, t) != 0;
    for (; *s; s++) {
        int k = 0;
        while (t[k] && s[k] && lower((unsigned char)s[k]) == lower((unsigned char)t[k])) k++;
        if (!t[k]) return 1;
    }
    return !*t;
}

static void end_of_line(void) {
    line[len] = '\0';
    if (contains(line, wanted)) {
        write(1, line, len);
        write(1, "\n", 1);
        found++;
    }
    len = 0;
}

static void scan(const char* p, int n) {
    for (int i = 0; i < n; i++) {
        if (p[i] == '\n') end_of_line();
        else if (len < (int)sizeof(line) - 1) line[len++] = p[i];
    }
}

int main(int jumlah_argumen, char** argumen) {
    int first = 1;
    if (jumlah_argumen > 1 && strcmp(argumen[1], "-i") == 0) { nocase = 1; first = 2; }
    if (jumlah_argumen <= first) { write(2, "cara pakai: grep [-i] TEKS [BERKAS...]\n", sizeof("cara pakai: grep [-i] TEKS [BERKAS...]\n") - 1); return 2; }
    wanted = argumen[first];
    if (jumlah_argumen <= first + 1) {
        int n;
        while ((n = read(0, buf, sizeof(buf))) > 0) scan(buf, n);
    } else {
        for (int i = first + 1; i < jumlah_argumen; i++) {
            uint32_t size = 0, done = 0;
            int n = load_file_part(argumen[i], buf, 0, sizeof(buf), &size);
            if (n < 0) { write(2, "grep: berkas tidak ditemukan\n", sizeof("grep: berkas tidak ditemukan\n") - 1); continue; }
            while (n > 0) {
                scan(buf, n);
                done += n;
                if (done >= size) break;
                n = load_file_part(argumen[i], buf, done, sizeof(buf), &size);
            }
            if (len) end_of_line();
        }
    }
    if (len) end_of_line();
    return found ? 0 : 1;
}
