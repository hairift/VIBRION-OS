// Penangan IRQ untuk pengatur waktu PIT dan papan ketik PS/2 pada PC BIOS.
#include "perangkat.h"

typedef struct __attribute__((packed)) {
    uint16_t rendah, segmen;
    uint8_t tumpukan, atribut;
    uint16_t tengah;
    uint32_t tinggi, cadangan;
} gerbang_t;

static gerbang_t tabel[256] __attribute__((aligned(16)));
static volatile uint64_t detak;
static volatile uint8_t awal, akhir;
static volatile char antrean[128];
static volatile int tetikus_x = 512, tetikus_y = 384, kiri;
static volatile int berubah;
static int geser;
static const char peta[128] = {
    [1]=27,'1','2','3','4','5','6','7','8','9','0','-','=',
    '\b','\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    [30]='a','s','d','f','g','h','j','k','l',';',39,96,
    [44]='z','x','c','v','b','n','m',',','.','/', [57]=' ',
    [59]=1,2,3,4, [72]=5,[80]=6
};

struct bingkai { uint64_t alamat, segmen, status, puncak, data; };

__attribute__((interrupt))
static void waktu(struct bingkai *keadaan) {
    (void)keadaan;
    ++detak;
    keluar(0x20, 0x20);
}

__attribute__((interrupt))
static void tombol(struct bingkai *keadaan) {
    (void)keadaan;
    uint8_t kode = masuk(0x60);
    uint8_t berikut = (akhir + 1) % sizeof antrean;
    if (kode == 42 || kode == 54) geser = 1;
    if (kode == 170 || kode == 182) geser = 0;
    if (kode < sizeof peta && peta[kode] && berikut != awal) {
        char huruf = peta[kode];
        if (geser && huruf >= 'a' && huruf <= 'z') huruf -= 32;
        else if (geser && kode >= 2 && kode <= 13) huruf = "!@#$%^&*()_+"[kode-2];
        antrean[akhir] = huruf;
        akhir = berikut;
    }
    keluar(0x20, 0x20);
}

static int siap(uint8_t bit, int nilai) {
    for (unsigned i = 0; i < 100000; ++i)
        if ((masuk(0x64) & bit) == nilai) return 1;
    return 0;
}

static int kirim(uint16_t porta, uint8_t nilai) {
    if (!siap(2, 0)) return 0;
    keluar(porta, nilai);
    return 1;
}

static int mulai_tetikus(void) {
    if (!kirim(0x64, 0xa8) || !kirim(0x64, 0x20) || !siap(1, 1)) return 0;
    uint8_t konfigurasi = (masuk(0x60) | 3) & ~0x20;
    return kirim(0x64, 0x60) && kirim(0x60, konfigurasi) &&
           kirim(0x64, 0xd4) && kirim(0x60, 0xf4) && siap(1, 1) && masuk(0x60) == 0xfa;
}

__attribute__((interrupt))
static void tetikus(struct bingkai *keadaan) {
    (void)keadaan;
    static uint8_t paket[3], n;
    uint8_t data = masuk(0x60);
    if (n || (data & 8)) paket[n++] = data;
    if (n == 3) {
        n = 0;
        if (!(paket[0] & 0xc0)) {
            int x = tetikus_x + paket[1] - ((paket[0] & 16) ? 256 : 0);
            int y = tetikus_y - paket[2] + ((paket[0] & 32) ? 256 : 0);
            tetikus_x = x < 0 ? 0 : x > 1023 ? 1023 : x;
            tetikus_y = y < 0 ? 0 : y > 767 ? 767 : y;
            kiri = paket[0] & 1;
            berubah = 1;
        }
    }
    keluar(0xa0, 0x20);
    keluar(0x20, 0x20);
}

// Tidak kembali ke instruksi penyebab pengecualian yang belum didukung.
__attribute__((noreturn))
void berhenti(void) {
    const char *pesan = "GALAT INTI 64\n";
    while (*pesan) keluar(0xe9, *pesan++);
    for (;;) __asm__ volatile("cli; hlt");
}

static void pasang(unsigned nomor, uintptr_t alamat) {
    tabel[nomor] = (gerbang_t){
        .rendah = alamat, .segmen = 8, .atribut = 0x8e,
        .tengah = alamat >> 16, .tinggi = alamat >> 32
    };
}

void gerbang_pengguna(void (*fungsi)(void)) {
    pasang(128, (uintptr_t)fungsi);
    tabel[128].atribut = 0xee;
}

void mulai_interupsi(void) {
    for (unsigned i = 0; i < 256; i++) pasang(i, (uintptr_t)berhenti);
    extern void galat_tanpa_kode(void), galat_dengan_kode(void);
    const uint8_t biasa[] = {0, 1, 3, 4, 5, 6, 7, 16, 19};
    const uint8_t berkode[] = {10, 11, 12, 13, 14, 17};
    for (unsigned i = 0; i < sizeof biasa; ++i)
        pasang(biasa[i], (uintptr_t)galat_tanpa_kode);
    for (unsigned i = 0; i < sizeof berkode; ++i)
        pasang(berkode[i], (uintptr_t)galat_dengan_kode);
    pasang(32, (uintptr_t)waktu);
    pasang(33, (uintptr_t)tombol);
    const struct __attribute__((packed)) {
        uint16_t batas;
        uintptr_t alamat;
    } penunjuk = {sizeof tabel - 1, (uintptr_t)tabel};
    __asm__ volatile("lidt %0" :: "m"(penunjuk) : "memory");

    // Geser nomor IRQ keluar dari rentang pengecualian prosesor.
    keluar(0x20, 0x11); keluar(0xa0, 0x11);
    keluar(0x21, 32);   keluar(0xa1, 40);
    keluar(0x21, 4);    keluar(0xa1, 2);
    keluar(0x21, 1);    keluar(0xa1, 1);
    pasang(44, (uintptr_t)tetikus);
    int tersedia = mulai_tetikus();
    keluar(0x21, tersedia ? 0xf8 : 0xfc);
    keluar(0xa1, tersedia ? 0xef : 0xff);
    const uint16_t pembagi = 11932;
    keluar(0x43, 0x36);
    keluar(0x40, pembagi & 255);
    keluar(0x40, pembagi >> 8);
    __asm__ volatile("sti" ::: "memory");
}

uint64_t detik_aktif(void) { return detak / 100; }

char baca_tombol(void) {
    __asm__ volatile("cli" ::: "memory");
    while (awal == akhir && !berubah) __asm__ volatile("sti; hlt; cli" ::: "memory");
    if (berubah) {
        int x = tetikus_x, y = tetikus_y, tekan = kiri;
        berubah = 0;
        __asm__ volatile("sti" ::: "memory");
        arahkan(x, y, tekan);
        return 0;
    }
    char hasil = antrean[awal];
    awal = (awal + 1) % sizeof antrean;
    __asm__ volatile("sti" ::: "memory");
    return hasil;
}
