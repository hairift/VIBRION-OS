// Keluaran konsol pada penyangga bingkai RGB Multiboot.
#include "perangkat.h"

typedef struct { uint8_t lebar, baris[16]; } prop_char_t;
#include "huruf.h"
extern const uint32_t latar[];
extern uint64_t tabel_pdpt[];
static uint64_t halaman[512] __attribute__((aligned(4096)));
static volatile uint32_t *piksel;
static unsigned langkah;
static uint16_t sebelumnya[2000];
static unsigned lama = 2000;

static void sel(unsigned i, uint16_t nilai, int kursor) {
    unsigned x = 112 + i % 80 * 10;
    unsigned y = i < 80 ? 114 : 142 + (i / 80 - 1) * 21;
    const prop_char_t *huruf = &font_prop[nilai & 255];
    uint32_t tinta = (nilai >> 8) == 11 ? 0x67e9ff : 0xeff6ff;
    for (int b = 0; b < 21; b++) {
        for (int a = 0; a < 10; a++) {
            int kolom = a - (10 - huruf->lebar) / 2;
            int isi = b >= 2 && b < 18 && kolom >= 0 && kolom < 8 &&
                      (huruf->baris[b-2] & (128 >> kolom));
            uint32_t dasar = i < 80 ? 0x1e3048 : 0x0b1525;
            piksel[(y+b)*langkah+x+a] = kursor && b >= 18 ? 0x54dfff : isi ? tinta : dasar;
        }
    }
}

void segarkan(const volatile uint16_t *teks, unsigned posisi) {
    if (!piksel) return;
    for (unsigned i = 0; i < 2000; ++i) {
        if (sebelumnya[i] == teks[i] && i != lama && i != posisi) continue;
        sebelumnya[i] = teks[i];
        sel(i, teks[i], i == posisi);
    }
    lama = posisi;
}

int mulai_grafis(const uint32_t *info) {
    if (!(info[0] & (1u << 12))) return 0;
    const uint8_t *format = (const uint8_t *)info + 108;
    if (info[24] < 4096 || info[24] > 16384 || info[24] % 4 ||
        info[25] != 1024 || info[26] != 768 || format[0] != 32 || format[1] != 1)
        return 0;
    uint64_t alamat = info[22] | ((uint64_t)info[23] << 32);
    if (alamat < (1ull << 30) || alamat >= (1ull << 36) || alamat % 4) return 0;
    langkah = info[24] / 4;
    uint64_t sisa = alamat % (2u << 20);
    for (unsigned i = 0; (i << 21) < sisa + info[24] * 768; i++)
        halaman[i] = (alamat - sisa + (i << 21)) | 0x9b;
    tabel_pdpt[2] = (uintptr_t)halaman | 3;
    __asm__ volatile ("mov %%cr3, %%rax; mov %%rax, %%cr3" ::: "rax", "memory");
    piksel = (volatile uint32_t *)(0x80000000ull + sisa);
    for (int y = 0; y < 768; y++) {
        for (int x = 0; x < 1024; x++) {
            uint32_t warna = latar[y*1024+x];
            int dx = __builtin_abs(x-512) - 422;
            int dy = __builtin_abs(y-384) - 271;
            if (dx < 0) dx = 0;
            if (dy < 0) dy = 0;
            int jarak = dx*dx + dy*dy;
            if (jarak <= 196) warna = 0x879bb5;
            if (jarak <= 169) warna = y < 142 ? 0x1e3048 : 0x0b1525;
            int v = __builtin_abs(x-94);
            if (y >= 117 && y < 131 && v * 2 <= 134-y && v * 2 >= 125-y)
                warna = 0x6decff;
            piksel[y*langkah+x] = warna;
        }
    }
    return 1;
}
