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
static const char peta[128] = {
    [2]='1','2','3','4','5','6','7','8','9','0','-','=',
    '\b','\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    [30]='a','s','d','f','g','h','j','k','l',';',39,96,
    [44]='z','x','c','v','b','n','m',',','.','/', [57]=' '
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
    if (kode < sizeof peta && peta[kode] && berikut != awal) {
        antrean[akhir] = peta[kode];
        akhir = berikut;
    }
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
    keluar(0x21, 0xfc); keluar(0xa1, 0xff);
    const uint16_t pembagi = 11932;
    keluar(0x43, 0x36);
    keluar(0x40, pembagi & 255);
    keluar(0x40, pembagi >> 8);
    __asm__ volatile("sti" ::: "memory");
}

uint64_t detik_aktif(void) { return detak / 100; }

char baca_tombol(void) {
    __asm__ volatile("cli" ::: "memory");
    while (awal == akhir) __asm__ volatile("sti; hlt; cli" ::: "memory");
    char hasil = antrean[awal];
    awal = (awal + 1) % sizeof antrean;
    __asm__ volatile("sti" ::: "memory");
    return hasil;
}
