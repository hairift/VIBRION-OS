// VIBRION OS - top - pantau pemakaian prosesor
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"
#include "string.h"

static proc_info_t *lama, *baru;       // Daftar proses sebelum dan sesudah pengukuran.

static void tulis(const char* s) { write(1, s, strlen(s)); }

// Tulis angka rata kanan sesuai lebar kolom.
static void angka(int v, int w) {
    char t[12], o[16];
    int k = 0, n = 0;
    do { t[k++] = (char)('0' + v % 10); v /= 10; } while (v && k < 11);
    while (n + k < w) o[n++] = ' ';
    while (k) o[n++] = t[--k];
    o[n] = '\0';
    tulis(o);
}

// Persentase dengan satu angka di belakang koma.
static void persen(uint32_t bagian, uint32_t total) {
    if (!total) total = 1;
    uint32_t persepuluhan = (bagian * 1000 + total / 2) / total;
    angka((int)(persepuluhan / 10), 4);
    char d[3] = { '.', (char)('0' + persepuluhan % 10), 0 };
    tulis(d);
    tulis("%");
}

int main(int jumlah_argumen, char** argumen) {
    int jumlah = -1;
    if (jumlah_argumen > 2 && strcmp(argumen[1], "-n") == 0) jumlah = atoi(argumen[2]);
    int terminal = isatty(1);
    sys_info_t awal, akhir;
    sys_info(&awal);
    int jumlah_lama = proc_list_all(&lama);
    while (jumlah != 0) {
        sleep_ticks(100);                            // Satu detik.
        sys_info(&akhir);
        int jumlah_baru = proc_list_all(&baru);
        uint32_t total = akhir.uptime_ticks - awal.uptime_ticks;
        uint32_t kernel = akhir.kernel_ticks - awal.kernel_ticks;
        uint32_t menganggur = akhir.idle_ticks - awal.idle_ticks;
        // Gabungkan waktu menganggur semua prosesor.

        // Frekuensi pengatur waktu tiap prosesor bisa sedikit berbeda.

        uint32_t prosesor = akhir.cpus_online ? akhir.cpus_online : 1;
        uint32_t semua = total + (akhir.cpus_ticks - awal.cpus_ticks);
        uint32_t total_menganggur = menganggur + (akhir.cpus_idle_ticks - awal.cpus_idle_ticks);
        if (total_menganggur > semua) total_menganggur = semua;
        if (terminal) tulis("\033[2J");
        // Lebar terminal 74 kolom.
        if (prosesor > 1) { angka((int)prosesor, 1); tulis(" prosesor, detik terakhir: "); }
        else tulis("CPU pada detik terakhir: ");
        persen(semua - total_menganggur, semua);
        tulis(" sibuk, ");
        persen(total_menganggur, semua);
        tulis(" menganggur\n");
        // Hitung waktu tunggu kunci kernel.
        // Perkecil kedua nilai agar hasil muat dalam 32 bit.

        if (prosesor > 1 && akhir.tsc_kc_tick) {
            uint32_t menunggu = akhir.lock_wait_kc - awal.lock_wait_kc;
            uint32_t rentang = semua * akhir.tsc_kc_tick;
            tulis("Kunci kernel: ");
            persen(menunggu >> 8, (rentang >> 8) ? rentang >> 8 : 1);
            tulis(" waktu untuk menunggu\n");
        }
        tulis("\n");
        tulis("  PID  CPU     WAKTU NAMA\n");
        tulis("    0");
        persen(kernel >= menganggur ? kernel - menganggur : 0, total);
        tulis("      -  perulangan utama kernel\n");
        for (int i = 0; i < jumlah_baru; i++) {
            if (baru[i].state == 2) continue;           // Proses sudah berakhir.
            uint32_t sebelum = 0;
            for (int j = 0; j < jumlah_lama; j++) if (lama[j].pid == baru[i].pid && strcmp(lama[j].name, baru[i].name) == 0) sebelum = lama[j].cpu_ticks;
            angka(baru[i].pid, 5);
            // Satu proses hanya berjalan pada satu prosesor dalam satu waktu.
            // Batasi hasil pada 100 persen untuk mengatasi selisih pengatur waktu.

            uint32_t terpakai = baru[i].cpu_ticks - sebelum;
            persen(terpakai > total ? total : terpakai, total);
            angka((int)(baru[i].cpu_ticks / 100), 7);
            tulis("s  ");
            tulis(baru[i].name);
            tulis("\n");
        }
        if (!terminal || jumlah > 0) tulis("\n");
        awal = akhir;
        if (lama) free(lama);
        lama = baru;
        baru = NULL;
        jumlah_lama = jumlah_baru;
        if (jumlah > 0) jumlah--;
    }
    if (lama) free(lama);
    return 0;
}
