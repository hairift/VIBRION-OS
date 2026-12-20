#ifndef VIBRION_PERANGKAT_H
#define VIBRION_PERANGKAT_H
#include <stdint.h>
#include <stddef.h>

static inline void keluar(uint16_t porta, uint8_t data) {
    __asm__ volatile("outb %0, %1" :: "a"(data), "Nd"(porta));
}

static inline uint8_t masuk(uint16_t porta) {
    uint8_t data;
    __asm__ volatile("inb %1, %0" : "=a"(data) : "Nd"(porta));
    return data;
}

void mulai_interupsi(void);
int mulai_grafis(const uint32_t *info);
void konsol(uint32_t memori, int grafis);
void segarkan(const volatile uint16_t *teks, unsigned posisi);
char baca_tombol(void);
void arahkan(int x, int y, int tekan);
int tombol_meja(char tombol);
uint64_t detik_aktif(void);
void cetak(const char *teks);
void karakter(char huruf);
void angka(uint64_t nilai);
int sama(const char *a, const char *b);
int kaitkan(uintptr_t awal, uintptr_t akhir);
void daftar(const char *jalur);
typedef struct { char nama[256]; int folder; } entri_t;
int isi_folder(const char *jalur, unsigned awal, entri_t *daftar, unsigned kapasitas);
void baca_teks(const char *jalur);
void periksa_berkas(const char *jalur);
size_t muat(const char *jalur, uint8_t *tujuan, size_t kapasitas);
int baca_bagian(const char *jalur, uint8_t *tujuan, uint32_t posisi,
                uint32_t kapasitas, uint32_t *ukuran);
void mulai_kompatibilitas(void);
void jalankan(const char *perintah);
void gerbang_pengguna(void (*fungsi)(void));
#endif
