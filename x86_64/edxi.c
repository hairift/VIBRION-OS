// Satu proses i686 pada satu waktu. Hanya program terminal bawaan yang diuji.
#include "perangkat.h"

#define DASAR 0x40000000u
#define UKURAN (8u << 20)
#define BATAS (DASAR + UKURAN)
#define ARGUMEN (BATAS - (1u << 20))

extern uint64_t gdt[], tabel_pdpt[];
extern void masuk_edxi(void), layanan_edxi(void);

static uint8_t ruang[UKURAN] __attribute__((aligned(2097152)));
static uint64_t direktori[512] __attribute__((aligned(4096)));
static uint8_t tumpukan[32768] __attribute__((aligned(16)));
static struct __attribute__((packed)) {
    uint32_t kosong;
    uint64_t rsp[3], cadangan, ist[7], akhir;
    uint16_t nol, peta_io;
} tugas;
_Static_assert(sizeof tugas == 104, "Ukuran TSS tidak cocok");

void mulai_kompatibilitas(void) {
    tugas.rsp[0] = (uintptr_t)tumpukan + sizeof tumpukan;
    tugas.peta_io = sizeof tugas;
    uint64_t alamat = (uintptr_t)&tugas;
    gdt[5] = (sizeof tugas - 1) | ((alamat & 0xffffff) << 16)
             | (0x89ull << 40) | ((alamat & 0xff000000) << 32);
    gdt[6] = alamat >> 32;
    __asm__ volatile ("ltr %w0" :: "r"((uint16_t)40) : "memory");
    for (unsigned i = 0; i < UKURAN >> 21; ++i)
        direktori[i] = (uintptr_t)&ruang[i << 21] | 0x87;
    tabel_pdpt[1] = (uintptr_t)direktori | 7;
    __asm__ volatile ("mov %%cr3, %%rax; mov %%rax, %%cr3" ::: "rax", "memory");
    gerbang_pengguna(layanan_edxi);
}

static int rentang_pengguna(uint32_t alamat, uint32_t ukuran) {
    return alamat >= DASAR && alamat < BATAS && ukuran <= BATAS - alamat;
}

static char berkas[256];
static uint32_t posisi;

static int salin_jalur(char *tujuan, uint32_t alamat) {
    if (!rentang_pengguna(alamat, 1)) return 0;
    const char *sumber = (const char *)(uintptr_t)alamat;
    for (unsigned i = 0; i < 256 && i < BATAS - alamat; ++i) {
        tujuan[i] = sumber[i];
        if (!tujuan[i]) return i > 0;
    }
    return 0;
}

// Nilai 0 melanjutkan aplikasi. Nilai 1 mengembalikan kendali ke konsol.
int tangani_layanan(uint32_t nomor, uint32_t alamat, uint32_t mode, uint32_t keluaran) {
    if (nomor == 13) {
        cetak("Kode keluar: "); angka(alamat); karakter('\n');
        return 1;
    }
    if (nomor == 52 || nomor == 48 || nomor == 76) {
        if ((keluaran & 3) || !rentang_pengguna(keluaran, 4)) return 1;
        int *hasil = (int *)(uintptr_t)keluaran;
        *hasil = -1;
        if (nomor == 76) *hasil = 0;
        else if (nomor == 48 && alamat == 3 && berkas[0]) {
            berkas[0] = 0;
            *hasil = 0;
        } else if (nomor == 52 && mode == 0 && !berkas[0]) {
            uint32_t panjang;
            if (salin_jalur(berkas, alamat) && !baca_bagian(berkas, NULL, 0, 0, &panjang)) {
                posisi = 0;
                *hasil = 3;
            } else berkas[0] = 0;
        }
        return 0;
    }
    if ((alamat & 3) || !rentang_pengguna(alamat, nomor == 27 ? 28 : 16)) return 1;
    uint32_t *isi = (uint32_t *)(uintptr_t)alamat;
    if (nomor == 27 || nomor == 46) {
        uint32_t tujuan = isi[1], batas = isi[nomor == 27 ? 3 : 2];
        if (!rentang_pengguna(tujuan, batas)) return 1;
        uint8_t *penyangga = (uint8_t *)(uintptr_t)tujuan;
        uint32_t panjang = 0;
        if (nomor == 27) {
            char jalur[256];
            if (!salin_jalur(jalur, isi[0])) return 1;
            int n = baca_bagian(jalur, penyangga, isi[2], batas, &panjang);
            isi[4] = n < 0 ? 0 : (uint32_t)n;
            isi[5] = panjang;
            isi[6] = n >= 0;
        } else {
            int n = isi[0] == 3 && berkas[0]
                ? baca_bagian(berkas, penyangga, posisi, batas, &panjang) : -1;
            if (n > 0) posisi += n;
            isi[3] = n;
        }
        return 0;
    }
    if (nomor == 84) {
        isi[0] = ARGUMEN;
        isi[1] = ARGUMEN;
        isi[2] = BATAS;
        isi[3] = BATAS;
        return 0;
    }
    if (nomor == 47) {
        uint32_t fd = isi[0], sumber = isi[1], panjang = isi[2];
        isi[3] = UINT32_MAX;
        if ((fd != 1 && fd != 2) || !rentang_pengguna(sumber, panjang)) return 0;
        const char *teks = (const char *)(uintptr_t)sumber;
        for (uint32_t i = 0; i < panjang; i++) karakter(teks[i]);
        isi[3] = panjang;
        return 0;
    }
    cetak("Layanan belum tersedia.\n");
    return 1;
}

// Pengemasan PE dilakukan oleh alat pembangunan untuk contoh bawaan.
extern const uint8_t salam_awal[], salam_akhir[], layanan_awal[], layanan_akhir[];
extern const uint8_t keluaran[], tulis[], selesai[];
extern void masuk_salam(uintptr_t alamat);

static void pasang_impor(unsigned posisi_impor, const uint8_t *fungsi) {
    uint64_t alamat = DASAR + 0x600000 + ((uintptr_t)fungsi - (uintptr_t)layanan_awal);
    for (int i = 0; i < 8; ++i) ruang[posisi_impor+i] = alamat >> (8*i);
}
#include "salam.h"

static void contoh_windows(void) {
    size_t citra = (uintptr_t)salam_akhir - (uintptr_t)salam_awal;
    size_t layanan = (uintptr_t)layanan_akhir - (uintptr_t)layanan_awal;
    if (citra > 0x600000 || layanan > 0x100000 || TITIK_MASUK >= citra) return;
    for (size_t i = 0; i < UKURAN; ++i) ruang[i] = 0;
    for (size_t i = 0; i < citra; ++i) ruang[i] = salam_awal[i];
    for (size_t i = 0; i < layanan; ++i) ruang[0x600000+i] = layanan_awal[i];
    berkas[0] = 0;
    hubungkan();
    masuk_salam(DASAR + TITIK_MASUK);
}

void jalankan(const char *perintah) {
    if (sama(perintah, "salam.exe")) { contoh_windows(); return; }
    if (sama(perintah, "ujipulih")) {
        // UD2 lalu HLT di tingkat pengguna menguji dua bentuk bingkai CPU.
        ruang[16] = 0x0f;
        ruang[17] = 0x0b;
        masuk_edxi();
        ruang[16] = 0xf4;
        masuk_edxi();
        return;
    }
    const char *jalur;
    char nama[16];
    size_t n = 0;
    while (perintah[n] && perintah[n] != ' ' && n + 1 < sizeof nama) {
        nama[n] = perintah[n];
        ++n;
    }
    nama[n] = 0;
    if (sama(nama, "uname")) jalur = "/system/sys_apps/commands/uname.edxi";
    else if (sama(nama, "echo")) jalur = "/system/sys_apps/commands/echo.edxi";
    else if (sama(nama, "cat")) jalur = "/system/sys_apps/commands/cat.edxi";
    else if (sama(nama, "grep")) jalur = "/system/sys_apps/commands/grep.edxi";
    else if (sama(nama, "man") && perintah[n] == ' ' && perintah[n+1] != '-')
        jalur = "/system/sys_apps/commands/man.edxi";
    else { cetak("Gunakan uname, echo, cat, grep atau man NAMA.\n"); return; }

    for (size_t i = 0; i < UKURAN; ++i) ruang[i] = 0;
    if (muat(jalur, ruang, ARGUMEN - DASAR) <= 16 ||
        ruang[0] != 'E' || ruang[1] != 'D' || ruang[2] != 'X' ||
        ruang[3] != 'I' || ruang[4] || ruang[5] != 1) {
        cetak("Program EDXI tidak valid.\n");
        return;
    }
    for (size_t i = 0; perintah[i] && i < 1023; ++i)
        ruang[ARGUMEN - DASAR + i] = perintah[i];
    berkas[0] = 0;
    masuk_edxi();
}
