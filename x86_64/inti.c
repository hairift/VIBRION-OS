// VIBRION OS - pemeriksaan awal CPU dan memori dalam mode panjang.
#include <stdint.h>

_Static_assert(sizeof(void *) == 8, "Penunjuk harus 64-bit");

static void tulis(unsigned baris, const char *pesan, uint8_t warna) {
    volatile uint16_t *layar = (volatile uint16_t *)0xb8000;
    for (unsigned i = 0; pesan[i] && i < 76; ++i) {
        layar[baris * 80 + 2 + i] = (warna << 8) | (uint8_t)pesan[i];
        __asm__ volatile ("outb %0, $0xe9" : : "a"(pesan[i]));
    }
    __asm__ volatile ("outb %0, $0xe9" : : "a"((uint8_t)'\n'));
}

void inti64(uintptr_t alamat_info) {
    volatile uint16_t *layar = (volatile uint16_t *)0xb8000;
    for (unsigned i = 0; i < 80 * 25; ++i) layar[i] = 0x1720;
    tulis(2, "VIBRION OS  /  Uji arsitektur x86-64", 0x1f);
    uint32_t efer, tinggi;
    __asm__ volatile ("rdmsr" : "=a"(efer), "=d"(tinggi) : "c"(0xc0000080u));
    if (!(efer & (1u << 10)) || !alamat_info || alamat_info > (1u << 30) - 12) {
        tulis(5, "Mode panjang atau alamat Multiboot tidak valid.", 0x1c);
        return;
    }
    const uint32_t *info = (const uint32_t *)alamat_info;
    if (!(info[0] & 1) || !info[2]) {
        tulis(5, "Informasi memori tidak tersedia.", 0x1c);
        return;
    }
    tulis(5, "LULUS: mode panjang aktif, kernel C 64-bit, informasi memori terbaca.", 0x1b);
    tulis(7, "Target diagnostik selesai. Desktop masih memakai ISO i686.", 0x17);
}
