// VIBRION OS - man - baca manual sistem
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"
#include "string.h"
#include "fcntl.h"

#define MAN_DIR  "/system/man/"
#define PAGE_MAX 16384
#define NAMES    128
#define NAME_LEN 32

static char page[PAGE_MAX + 1];
static char names[NAMES][NAME_LEN];

static void say(int fd, const char* s) { write(fd, s, strlen(s)); }

// Reads the page name into page[]: its length, -1 if there is none
static int load(const char* name) {
    char path[96];
    if (strlen(name) > 40 || strchr(name, '/')) return -1;
    strcpy(path, MAN_DIR);
    strcat(path, name);
    int fd = open(path, O_RDONLY);
    if (fd < 0) return -1;
    int n = 0, r;
    while (n < PAGE_MAX && (r = read(fd, page + n, PAGE_MAX - n)) > 0) n += r;
    close(fd);
    page[n] = '\0';
    return n;
}

// The summary of the page in page[]: what follows " - " on the line after
// "NAME". Copied into out (empty if the page has none).
static void summary(char* out, int max) {
    out[0] = '\0';
    char* p = strstr(page, "NAMA\n");
    if (!p) return;
    p += 5;
    char* end = strchr(p, '\n');
    char* dash = strstr(p, " - ");
    if (!dash || (end && dash > end)) return;
    dash += 3;
    int k = 0;
    while (dash[k] && dash[k] != '\n' && k < max - 1) { out[k] = dash[k]; k++; }
    out[k] = '\0';
}

static char lower(char c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }

static int contains(const char* s, const char* w) {
    for (; *s; s++) {
        int k = 0;
        while (w[k] && s[k] && lower(s[k]) == lower(w[k])) k++;
        if (!w[k]) return 1;
    }
    return 0;
}

// Every page (or those matching word), one line each
static int list(const char* word) {
    int n = list_dir(MAN_DIR, &names[0][0], NAME_LEN, NAMES);
    if (n <= 0) { say(2, "man: tidak ada manual di " MAN_DIR "\n"); return 1; }
    for (int i = 1; i < n; i++) {                 // alphabetical order
        char t[NAME_LEN];
        strcpy(t, names[i]);
        int j = i - 1;
        while (j >= 0 && strcmp(names[j], t) > 0) { strcpy(names[j + 1], names[j]); j--; }
        strcpy(names[j + 1], t);
    }
    int found = 0;
    for (int i = 0; i < n; i++) {
        char sum[80];
        if (load(names[i]) < 0) continue;
        summary(sum, sizeof(sum));
        if (word && !contains(names[i], word) && !contains(sum, word)) continue;
        say(1, "  ");
        say(1, names[i]);
        for (int k = strlen(names[i]); k < 11; k++) say(1, " ");
        say(1, sum);
        say(1, "\n");
        found++;
    }
    if (word && !found) { say(2, "man: tidak ditemukan "); say(2, word); say(2, "\n"); return 1; }
    if (!word) say(1, "Ketik man NAMA untuk membuka halaman.\n");
    return 0;
}

// The page in page[], section titles highlighted on a terminal
static void show(void) {
    int tty = isatty(1);
    char* p = page;
    while (*p) {
        char* end = strchr(p, '\n');
        int len = end ? (int)(end - p) : (int)strlen(p);
        int title = tty && len > 0 && p[0] != ' ';
        if (title) say(1, "\033[97m");
        write(1, p, len);
        if (title) say(1, "\033[0m");
        say(1, "\n");
        if (!end) break;
        p = end + 1;
    }
}

int main(int jumlah_argumen, char** argumen) {
    if (jumlah_argumen < 2) return list(0);
    if (strcmp(argumen[1], "-k") == 0) {
        if (jumlah_argumen < 3) { say(2, "cara pakai: man -k KATA\n"); return 2; }
        return list(argumen[2]);
    }
    int status = 0;
    for (int i = 1; i < jumlah_argumen; i++) {
        if (load(argumen[i]) < 0) {
            say(2, "man: tidak ada halaman untuk "); say(2, argumen[i]); say(2, " (ketik man untuk daftar)\n");
            status = 1;
            continue;
        }
        if (i > 1) say(1, "\n");
        show();
    }
    return status;
}
