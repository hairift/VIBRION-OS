// Konsol VGA teks. Baris atas tetap terlihat ketika riwayat digulir.
#include "perangkat.h"

static uint16_t salinan[2000];
static volatile uint16_t *layar = (volatile uint16_t *)0xb8000;
static unsigned posisi;
static uint16_t warna = 0x0700;

static void bersihkan(void) {
    for (unsigned i = 0; i < 2000; ++i) layar[i] = i < 80 ? 0x1f20 : 0x0720;
    posisi = 2;
    warna = 0x1f00;
    cetak("Terminal    /    Sayap x86-64");
    posisi = 160;
    warna = 0x0700;
}

static void kursor(void) {
    if (layar == salinan) {
        segarkan(layar, posisi);
        return;
    }
    keluar(0x3d4, 14); keluar(0x3d5, posisi >> 8);
    keluar(0x3d4, 15); keluar(0x3d5, posisi & 255);
}

void karakter(char huruf) {
    keluar(0xe9, huruf);
    if (huruf == '\n') posisi += 80 - posisi % 80;
    else if (huruf == '\b' && posisi > 80) layar[--posisi] = 0x0720;
    else if (huruf == '\t') posisi += 4 - posisi % 4;
    else if (huruf >= 32) layar[posisi++] = warna | (uint8_t)huruf;
    if (posisi >= 2000) {
        for (unsigned i = 80; i < 1920; i++) layar[i] = layar[i+80];
        for (unsigned i = 1920; i < 2000; i++) layar[i] = 0x0720;
        posisi -= 80;
    }
}

void cetak(const char *teks) { while (*teks) karakter(*teks++); }

void angka(uint64_t nilai) {
    if (nilai >= 10) angka(nilai / 10);
    karakter('0' + nilai % 10);
}

int sama(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

static void perintah(char *baris, uint32_t memori) {
    char *argumen = baris;
    while (*argumen && *argumen != ' ') argumen++;
    if (*argumen) *argumen++ = 0;
    while (*argumen == ' ') ++argumen;
    if (sama(baris, "bantuan"))
        cetak("fastfetch  versi  memori  waktu  ls [jalur]  cat jalur  bersih  mulaiulang\n"
              "Program i686: jalankan uname, echo, cat, grep atau man NAMA\n"
              "periksa jalur    Contoh Windows x64: jalankan salam.exe\n");
    else if (sama(baris, "fastfetch")) {
        static const char *sayap[] = {
    "                     .:##",
    "                 .:#####/",
    "\\::..           /#####/  ",
    " \\::::::..    /#####/    ",
    "  \\:::::::\\  /####/      ",
    "    \\::::::\\/###/        ",
    "      \\::::###/          ",
    "       \\:###/            ",
    "        \\##/             ",
    "         \\/              "
        };
        static const char *isi[] = {
            "VIBRION OS    Sayap 0.3-alfa", "Kernel      x86-64",
            "Waktu aktif ", "RAM atas    ", "Volume      ext2 baca saja",
            "Sesi        ", "CPU aktif   1", "Masukan     PS/2",
            "Program     EDXI i686 dan contoh PE32+", "Tema        Pesisir"
        };
        for (unsigned i = 0; i < 10; ++i) {
            warna = 0x0b00;
            cetak(sayap[i]);
            warna = 0x0700;
            cetak("   "); cetak(isi[i]);
            if (i == 2) { angka(detik_aktif()); cetak(" detik"); }
            if (i == 3) { angka(memori); cetak(" KiB"); }
            if (i == 5) cetak(layar == salinan ? "Sayap 1024 x 768" : "VGA teks");
            karakter('\n');
        }
    }
    else if (sama(baris, "jalankan")) jalankan(argumen);
    else if (sama(baris, "versi")) cetak("VIBRION OS x86-64 / kernel eksperimental\n");
    else if (sama(baris, "memori")) {
        cetak("Memori atas menurut GRUB: "); angka(memori); cetak(" KiB\n");
    } else if (sama(baris, "waktu")) {
        cetak("Waktu aktif: "); angka(detik_aktif()); cetak(" detik\n");
    } else if (sama(baris, "ls")) daftar(argumen);
    else if (sama(baris, "cat")) baca_teks(argumen);
    else if (sama(baris, "periksa")) periksa_berkas(argumen);
    else if (sama(baris, "bersih")) bersihkan();
    else if (sama(baris, "mulaiulang")) keluar(0x64, 0xfe);
    else if (*baris) cetak("Perintah tidak dikenal. Ketik bantuan.\n");
}

void konsol(uint32_t memori, int grafis) {
    if (grafis) layar = salinan;
    bersihkan();
    if (grafis) cetak("Grafis 1024 x 768 aktif.\n");
    mulai_interupsi();
    mulai_kompatibilitas();
    cetak("Volume ext2 terpasang dalam mode baca saja.\n");
    cetak("Ketik bantuan untuk melihat daftar perintah.\n\n");
    for (;;) {
        char baris[128];
        unsigned n = 0;
        warna = 0x0b00;
        cetak("vibrion> ");
        warna = 0x0f00;
        for (;;) {
            kursor();
            char c = baca_tombol();
            if (!c || (grafis && tombol_meja(c))) continue;
            if (c == '\n') break;
            if (c == '\b') {
                if (n) { --n; karakter(c); }
            } else if (c >= 32 && n < sizeof baris - 1) {
                baris[n++] = c;
                karakter(c);
            }
        }
        karakter('\n');
        baris[n] = 0;
        warna = 0x0700;
        perintah(baris, memori);
    }
}
