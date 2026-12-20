// Keluaran konsol pada penyangga bingkai RGB Multiboot.
#include "perangkat.h"

#include "../aksara.h"

static uint32_t campur(uint32_t dasar, uint32_t tinta, unsigned tingkat) {
    if (!tingkat) return dasar;
    if (tingkat > 224) return tinta;
    uint32_t warna = 0;
    for (int i = 0; i < 24; i += 8) {
        unsigned a = (dasar >> i) & 255, b = (tinta >> i) & 255;
        warna |= ((a*(255-tingkat)+b*tingkat)/255) << i;
    }
    return warna;
}

extern const uint32_t latar[];
extern uint64_t tabel_pdpt[];
static uint64_t halaman[512] __attribute__((aligned(4096)));
static volatile uint32_t *video;
static uint32_t piksel[1024*768];
static unsigned langkah;
static int kiri = 76, atas = 99;
static int penunjuk_x = 512, penunjuk_y = 384, ditekan, seret, jarak_x, jarak_y;
static int aktif, gambar_ulang = 1;
static unsigned posisi_lama = 2000;
static uint16_t sebelumnya[2000];

static void sel(unsigned i, uint16_t nilai, int kursor) {
    unsigned x = kiri + 36 + i % 80 * 10;
    unsigned y = atas + (i < 80 ? 15 : 43 + (i / 80 - 1) * 21);
    const unsigned char *huruf = tetap[nilai & 255];
    uint32_t tinta = (nilai >> 8) == 11 ? 0x62dfb7 : 0xeff6ff;
    for (int b = 0; b < 21; b++) {
        for (int a = 0; a < 10; a++) {
            int isi = b >= 3 && b < 17 && a >= 1 && a < 9 ? huruf[(b-3)*8+a-1] : 0;
            uint32_t dasar = i < 80 ? 0x22413f : 0x102325;
            piksel[(y+b)*1024+x+a] = kursor && b >= 18 ? 0x62dfb7 : campur(dasar,tinta,isi);
        }
    }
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
    video = (volatile uint32_t *)(0x80000000ull + sisa);
    return 1;
}

enum { TERMINAL, BERKAS, CATATAN, MEJA };
static const char *judul[] = {"Terminal", "Berkas", "Catatan", "Desktop"};
static const char *dok[] = {"F1   Terminal", "F2   Berkas", "F3   Catatan", "F4   Desktop"};
static entri_t isi[14];
static int jumlah, pilihan, mulai, pratinjau, gulir;
static char jalur[512] = "/", cuplikan[8193], catatan[1601];
static int panjang = 1, akhir;

static void kotak(int x, int y, int w, int h, int r, uint32_t warna) {
    for (int b = 0; b < h; b++) {
        int dy = b < r ? r-b : b >= h-r ? b-h+r+1 : 0;
        int tepi = 0;
        while (tepi < r && (r-tepi)*(r-tepi) + dy*dy > r*r) tepi++;
        for (int a = tepi; a < w-tepi; a++) piksel[(y+b)*1024+x+a] = warna;
    }
}

static void tulisan(int x, int y, const char *teks, uint32_t warna, int batas) {
    while (*teks && x+8 < batas) {
        uint8_t kode = *teks++;
        for (int b = 0; b < 16; ++b)
            for (int a = 0; a < 8; ++a) {
                uint32_t *titik = piksel+(y+b)*1024+x+a;
                *titik = campur(*titik,warna,aksara[kode][8*b+a]);
            }
        x += lebar_aksara[kode]+1;
    }
}

static void baca_folder(void) {
    jumlah = isi_folder(jalur, mulai, isi, 14);
    pilihan = 0;
    pratinjau = gulir = 0;
}

static void kembali(void) {
    if (pratinjau) { pratinjau = gulir = 0; return; }
    while (panjang > 1 && jalur[panjang-1] != '/') --panjang;
    if (panjang > 1) --panjang;
    jalur[panjang] = 0;
    mulai = 0;
    baca_folder();
}

static void buka(void) {
    if (!jumlah || pratinjau) return;
    entri_t *item = &isi[pilihan];
    int n = panjang;
    if (n > 1) jalur[n++] = '/';
    for (int i = 0; item->nama[i]; i++) {
        if (n >= 511) { jalur[panjang] = 0; return; }
        jalur[n++] = item->nama[i];
    }
    jalur[n] = 0;
    if (item->folder) {
        panjang = n;
        mulai = 0;
        baca_folder();
    } else {
        uint32_t ukuran;
        int hasil = baca_bagian(jalur, (uint8_t *)cuplikan, 0, sizeof cuplikan-1, &ukuran);
        jalur[panjang] = 0;
        pratinjau = hasil < 0 ? 2 : 1;
        if (hasil >= 0) cuplikan[hasil] = 0;
        for (int i = 0; i < hasil; i++)
            if (!cuplikan[i]) pratinjau = 2;
    }
}

static int baris_akhir;
static void paragraf(const char *s, int sunting) {
    int baris = 0, kolom = 0;
    for (;;) {
        int y = atas+98+(baris-gulir)*20;
        if (baris >= gulir && baris < gulir+20) {
            int x = kiri+36+kolom*10;
            if (!*s && sunting) kotak(x, y, 2, 16, 0, 0x08746b);
            if (*s >= 32) {
                char huruf[] = {*s, 0};
                tulisan(x, y, huruf, 0x14253a, x+10);
            }
        }
        if (!*s) break;
        if (*s == '\n' || ++kolom == 80) { kolom = 0; baris++; }
        ++s;
    }
    baris_akhir = baris;
}

static void panel(void) {
    if (aktif == CATATAN) {
        tulisan(kiri+36,atas+58,"Draf sementara    /    Disimpan di RAM hingga mesin dimatikan",0x536680,kiri+838);
        paragraf(catatan,1);
        return;
    }
    tulisan(kiri+36,atas+57,"<  Kembali",0x08746b,kiri+135);
    tulisan(kiri+155,atas+57,pratinjau ? isi[pilihan].nama : jalur,0x163460,kiri+830);
    if (pratinjau == 2)
        tulisan(kiri+36,atas+108,"Berkas biner atau ukuran belum didukung.",0x334765,kiri+830);
    else if (pratinjau) paragraf(cuplikan,0);
    else for (int i = 0; i < jumlah && i < 13; i++) {
        int y = atas+92+i*32;
        if (i == pilihan) kotak(kiri+24,y,824,31,7,0xd2ede4);
        if (isi[i].folder) {
            kotak(kiri+40,y+7,10,6,2,0x075b59);
            kotak(kiri+40,y+10,22,14,3,0x319e91);
        } else kotak(kiri+43,y+6,15,19,2,0x8da2ba);
        tulisan(kiri+80,y+7,isi[i].nama,0x132b42,kiri+810);
    }
    tulisan(kiri+36,atas+533,pratinjau ? "Pratinjau hingga 8 KiB    /    Panah untuk menggulir" :
            "Enter untuk membuka    /    Backspace untuk kembali",0x546882,kiri+590);
    if (mulai && !pratinjau) tulisan(kiri+603,atas+533,"Sebelumnya",0x08746b,kiri+711);
    if (jumlah > 13 && !pratinjau) tulisan(kiri+735,atas+533,"Berikutnya",0x08746b,kiri+848);
}

static void gambar(void) {
    for (int i = 0; i < 1024*768; i++) piksel[i] = latar[i];
    kotak(0,0,1024,32,0,0xf4faf7);
    tulisan(24,8,"VIBRION OS",0x075b59,163);
    tulisan(166,8,judul[aktif],0x193b36,340);
    tulisan(824,8,"x86-64     /     0.3 alfa",0x315854,1010);
    kotak(232,695,560,59,20,0xf4faf7);
    for (int i = 0; i < 4; i++) {
        int x = 241+i*136;
        if (i == aktif) kotak(x,703,134,43,13,0x075b59);
        tulisan(x+16,716,dok[i],i == aktif ? 0xffffff : 0x173c37,x+133);
    }
    if (aktif == MEJA) return;
    kotak(kiri,atas,872,570,14,0x98aabe);
    kotak(kiri+1,atas+1,870,568,13,aktif == TERMINAL ? 0x102325 : 0xf6f9fc);
    kotak(kiri+1,atas+1,870,42,13,0x22413f);
    kotak(kiri+1,atas+22,870,21,0,0x22413f);
    kotak(kiri+18,atas+16,13,13,6,0xffbf57);
    if (aktif != TERMINAL) {
        tulisan(kiri+48,atas+14,judul[aktif],0xffffff,kiri+800);
        panel();
    }
}

static void salin(int x, int y, int lebar, int tinggi) {
    for (int b = y; b < y+tinggi && b < 768; b++)
        for (int a = x; a < x+lebar && a < 1024; a++)
            video[b*langkah+a] = piksel[b*1024+a];
}

void segarkan(const volatile uint16_t *teks, unsigned posisi) {
    if (!video) return;
    if (gambar_ulang) gambar();
    if (aktif == TERMINAL) {
        for (unsigned i = 0; i < 2000; ++i) {
            if (!gambar_ulang && sebelumnya[i] == teks[i] && i != posisi_lama && i != posisi) continue;
            sebelumnya[i] = teks[i];
            sel(i,teks[i],i == posisi);
            if (!gambar_ulang)
                salin(kiri+36+i%80*10,atas+(i < 80 ? 15 : 43+(i/80-1)*21),10,21);
        }
        posisi_lama = posisi;
    }
    if (gambar_ulang) salin(0,0,1024,768);
    gambar_ulang = 0;
    for (int b = 0; b < 18 && penunjuk_y+b < 768; b++)
        for (int a = 0; a <= b*2/3 && a+penunjuk_x < 1024; a++)
            if (b < 13 || a < 5)
                video[(penunjuk_y+b)*langkah+penunjuk_x+a] =
                    a == 0 || a == b*2/3 || b == 17 ? 0x091122 : 0xffffff;
}

static void pilih(int nomor) {
    aktif = nomor;
    gambar_ulang = 1;
    gulir = 0;
    if (aktif == BERKAS && !jumlah) baca_folder();
    if (aktif == CATATAN) {
        paragraf(catatan,1);
        if (baris_akhir > 19) gulir = baris_akhir-19;
    }
}

int tombol_meja(char c) {
    if (c >= 1 && c <= 4) { pilih(c-1); return 1; }
    if (c == 27) { pilih(aktif == TERMINAL ? MEJA : TERMINAL); return 1; }
    if (aktif == TERMINAL) return 0;
    if (aktif == MEJA) return 1;
    gambar_ulang = 1;
    if (aktif == CATATAN) {
        if (c == 5 || c == 6) {
            if (c == 5 && gulir) gulir--;
            if (c == 6 && gulir+19 < baris_akhir) gulir++;
            return 1;
        }
        if (c == '\b' && akhir) akhir--;
        if ((c >= 32 || c == '\n') && akhir < 1600) catatan[akhir++] = c;
        catatan[akhir] = 0;
        paragraf(catatan,1);
        gulir = baris_akhir > 19 ? baris_akhir-19 : 0;
    } else if (c == '\b') kembali();
    else if (pratinjau) {
        if (c == 5 && gulir) gulir--;
        if (c == 6 && gulir+19 < baris_akhir) gulir++;
    } else if (c == '\n') buka();
    else if (c == 5) {
        if (pilihan) pilihan--;
        else if (mulai) { mulai -= 13; baca_folder(); pilihan = 12; }
    } else if (c == 6 && pilihan+1 < jumlah) {
        if (++pilihan == 13) { mulai += 13; baca_folder(); }
    }
    return 1;
}

void arahkan(int x, int y, int tekan) {
    if (!video) return;
    salin(penunjuk_x,penunjuk_y,14,19);
    penunjuk_x = x;
    penunjuk_y = y;
    int a = x-kiri, b = y-atas;
    if (!tekan) seret = 0;
    if (tekan && !ditekan) {
        if (y >= 700 && y < 750 && x >= 241 && x < 785) pilih((x-241)/136);
        else if (aktif != MEJA && a >= 0 && a < 872 && b >= 0 && b < 570) {
            if (b < 43 && a < 36) pilih(MEJA);
            else if (b < 43) { seret = 1; jarak_x = a; jarak_y = b; }
            else if (aktif == BERKAS) {
                if (b < 86 && a < 144) kembali();
                else if (!pratinjau && b >= 92 && b < 508 && (b-92)/32 < jumlah) {
                    pilihan = (b-92)/32;
                    buka();
                } else if (!pratinjau && b >= 520 && a >= 600) {
                    if (a < 715 && mulai) mulai -= 13;
                    if (a >= 715 && jumlah > 13) mulai += 13;
                    baca_folder();
                }
                gambar_ulang = 1;
            }
        }
    }
    if (seret) {
        kiri = x-jarak_x;
        atas = y-jarak_y;
        kiri = kiri < 0 ? 0 : kiri > 152 ? 152 : kiri;
        atas = atas < 34 ? 34 : atas > 120 ? 120 : atas;
        gambar_ulang = 1;
    }
    ditekan = tekan;
}
