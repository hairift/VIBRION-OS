// Pembaca khusus citra ext2 bawaan 1 KiB. Seluruh akses bersifat baca saja.
#include "perangkat.h"

static const uint8_t *data;
static size_t ukuran;
static uint32_t per_grup, ukuran_inode;

static uint16_t baca16(const uint8_t *p) {
    return p[0] | ((uint16_t)p[1] << 8);
}
static uint32_t baca32(const uint8_t *p) {
    return baca16(p) | ((uint32_t)baca16(p + 2) << 16);
}

static const uint8_t *rentang(uint64_t posisi, size_t panjang) {
    if (posisi > ukuran || panjang > ukuran - posisi) return NULL;
    return data + posisi;
}

static const uint8_t *inode(uint32_t nomor) {
    if (!nomor || !per_grup || nomor > baca32(data + 1024)) return NULL;
    uint64_t grup = (nomor - 1) / per_grup;
    const uint8_t *deskriptor = rentang(2048 + 32 * grup, 32);
    if (!deskriptor) return NULL;
    uint64_t tabel = baca32(deskriptor + 8);
    uint64_t indeks = (nomor - 1) % per_grup;
    return rentang(tabel * 1024 + indeks * ukuran_inode, ukuran_inode);
}

int kaitkan(uintptr_t awal, uintptr_t akhir) {
    if (akhir <= awal || akhir > (1ul << 30) || akhir - awal < 3072) return 0;
    data = (const uint8_t *)awal;
    ukuran = akhir - awal;
    const uint8_t *super = data + 1024;
    if (baca16(super + 56) != 0xef53 || baca32(super + 24) != 0) return 0;
    ukuran_inode = baca16(super + 88);
    if (ukuran_inode != 128 && ukuran_inode != 256) return 0;
    per_grup = baca32(super + 40);
    return inode(2) != NULL;
}

// Dua belas blok langsung dan satu tingkat blok tak langsung.
static const uint8_t *blok(const uint8_t *simpul, unsigned indeks) {
    if (indeks >= 268) return NULL;
    const uint8_t *entri = simpul + 40;
    if (indeks >= 12) {
        uint64_t alamat = baca32(entri + 48);
        if (!alamat) return NULL;
        entri = rentang(alamat * 1024, 1024);
        if (!entri) return NULL;
        indeks -= 12;
    }
    uint64_t alamat = baca32(entri + indeks * 4);
    return alamat ? rentang(alamat * 1024, 1024) : NULL;
}

static uint32_t telusuri(const uint8_t *direktori, const char *nama, size_t panjang) {
    if (!direktori || (baca16(direktori) & 0xf000) != 0x4000) return 0;
    uint32_t sisa = baca32(direktori + 4);
    for (unsigned i = 0; sisa; ++i) {
        const uint8_t *isi = blok(direktori, i);
        if (!isi) return 0;
        unsigned batas = sisa > 1024 ? 1024 : sisa;
        for (unsigned j = 0; j + 8 <= batas;) {
            const uint8_t *baris = isi + j;
            unsigned langkah = baca16(baris + 4), n = baris[6];
            if (langkah < n + 8 || langkah > batas - j || langkah % 4) return 0;
            j += langkah;
            uint32_t nomor = baca32(baris);
            if (!nomor) continue;
            if (!nama) {
                for (unsigned k = 0; k < n; ++k) karakter(baris[8+k]);
                cetak("  ");
            } else if (panjang == n) {
                unsigned k = 0;
                while (k < n && baris[8+k] == (uint8_t)nama[k]) k++;
                if (k == n) return nomor;
            }
        }
        sisa -= batas;
    }
    return 0;
}

static const uint8_t *cari(const char *jalur) {
    const uint8_t *simpul = inode(2);
    while (simpul && *jalur) {
        if (*jalur == '/') { ++jalur; continue; }
        const char *nama = jalur;
        while (*jalur && *jalur != '/') ++jalur;
        simpul = inode(telusuri(simpul, nama, jalur - nama));
    }
    return simpul;
}

void daftar(const char *jalur) {
    const uint8_t *simpul = cari(jalur);
    if (!simpul || (baca16(simpul) & 0xf000) != 0x4000) {
        cetak("Direktori tidak ditemukan.\n");
        return;
    }
    telusuri(simpul, NULL, 0);
    karakter('\n');
}

int baca_bagian(const char *jalur, uint8_t *tujuan, uint32_t posisi,
                uint32_t kapasitas, uint32_t *panjang) {
    const uint8_t *simpul = cari(jalur);
    if (!simpul || (baca16(simpul) & 0xf000) != 0x8000) return -1;
    *panjang = baca32(simpul + 4);
    if (*panjang > 268 * 1024) return -1;
    if (posisi >= *panjang) return 0;
    uint32_t sisa = *panjang - posisi;
    if (kapasitas < sisa) sisa = kapasitas;
    uint32_t hasil = 0;
    while (sisa) {
        const uint8_t *isi = blok(simpul, posisi / 1024);
        if (!isi) return -1;
        uint32_t indeks = posisi % 1024;
        uint32_t n = 1024 - indeks;
        if (n > sisa) n = sisa;
        for (uint32_t j = 0; j < n; ++j) tujuan[hasil+j] = isi[indeks+j];
        hasil += n;
        posisi += n;
        sisa -= n;
    }
    return (int)hasil;
}

size_t muat(const char *jalur, uint8_t *tujuan, size_t kapasitas) {
    uint32_t panjang;
    int n = baca_bagian(jalur, tujuan, 0, kapasitas, &panjang);
    return n > 0 && (uint32_t)n == panjang ? panjang : 0;
}

void baca_teks(const char *jalur) {
    const uint8_t *simpul = cari(jalur);
    if (!simpul || (baca16(simpul) & 0xf000) != 0x8000) {
        cetak("Berkas biasa tidak ditemukan.\n");
        return;
    }
    uint32_t sisa = baca32(simpul + 4);
    if (sisa > 268 * 1024) { cetak("Berkas melebihi 268 KiB.\n"); return; }
    for (unsigned i = 0; sisa; ++i) {
        const uint8_t *isi = blok(simpul, i);
        if (!isi) { cetak("Blok tidak dapat dibaca.\n"); return; }
        unsigned n = sisa > 1024 ? 1024 : sisa;
        for (unsigned j = 0; j < n; j++) {
            if (isi[j] == 0) { cetak("\nBerkas biner.\n"); return; }
            karakter(isi[j]);
        }
        sisa -= n;
    }
    karakter('\n');
}
