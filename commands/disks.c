// VIBRION OS - disks - daftar diska dan partisi
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"
#include "string.h"

// Jenis partisi MBR yang umum.
static const char* nama_jenis(int t) {
    switch (t) {
        case 0x01: return "FAT12";
        case 0x04: case 0x06: case 0x0E: return "FAT16";
        case 0x05: case 0x0F: case 0x85: return "diperluas";
        case 0x07: return "NTFS/exFAT";
        case 0x0B: case 0x0C: return "FAT32";
        case 0x11: case 0x14: case 0x16: case 0x1B: case 0x1C: case 0x1E: return "FAT tersembunyi";
        case 0x17: return "NTFS tersembunyi";
        case 0x27: return "Pemulihan Windows";
        case 0x82: return "Ruang tukar Linux";
        case 0x83: return "Linux / ext2";
        case 0x8E: return "Linux LVM";
        case 0xA5: case 0xA6: case 0xA9: return "BSD";
        case 0xAF: return "macOS HFS+";
        case 0xEE: return "GPT (belum terbaca)";
        case 0xEF: return "EFI";
    }
    return "lainnya";
}

// Ubah jumlah sektor menjadi MiB atau GiB.
static void teks_ukuran(unsigned int sektor, char* keluaran) {
    unsigned int mb = sektor / 2048;
    if (mb < 10240) { itoa((int)mb, keluaran, 10); strcat(keluaran, " MiB"); return; }
    unsigned int persepuluhan = sektor / 209715;           // Satuan sepersepuluh GiB.
    char n[12];
    itoa((int)(persepuluhan / 10), keluaran, 10);
    strcat(keluaran, ".");
    itoa((int)(persepuluhan % 10), n, 10);
    strcat(keluaran, n);
    strcat(keluaran, " GiB");
}

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    static disks_info_t info;
    disks_info(&info);
    if (info.disk_count == 0) { print("Tidak ada diska."); return 1; }
    static const char* posisi[4] = { "primer utama", "primer kedua", "sekunder utama", "sekunder kedua" };
    for (int i = 0; i < info.disk_count; i++) {
        disk_info_t* diska = &info.d[i];
        char baris[160], n[24];
        baris[0] = '\0';
        strcat(baris, "diska ");
        itoa(i, n, 10); strcat(baris, n);
        strcat(baris, ": ");
        strcat(baris, diska->model);
        strcat(baris, ", ");
        n[0] = '\0'; teks_ukuran(diska->sectors, n); strcat(baris, n);
        if (diska->type == 2 && diska->position >= 0 && diska->position < 4) { strcat(baris, ", "); strcat(baris, posisi[diska->position]); }
        if (diska->type == 3) { strcat(baris, ", porta AHCI "); itoa(diska->position - 10, n, 10); strcat(baris, n); }
        strcat(baris, diska->writable ? ", dapat ditulis" : ", hanya baca");
        if (diska->root) strcat(baris, ", sistem");
        print(baris);
        int ada = 0;
        for (int q = 0; q < info.part_count; q++) {
            part_info_t* partisi = &info.p[q];
            if (partisi->disk != i) continue;
            ada = 1;
            baris[0] = '\0';
            strcat(baris, "  ");
            itoa(i, n, 10); strcat(baris, n);
            strcat(baris, ".");
            itoa(partisi->number, n, 10); strcat(baris, n);
            strcat(baris, "  ");
            strcat(baris, nama_jenis(partisi->type));
            strcat(baris, " (0x");
            itoa(partisi->type, n, 16); strcat(baris, n);
            strcat(baris, "), ");
            n[0] = '\0'; teks_ukuran(partisi->sectors, n); strcat(baris, n);
            strcat(baris, ", mulai sektor ");
            itoa((int)partisi->start, n, 10); strcat(baris, n);
            if (partisi->bootable) strcat(baris, ", dapat dimulai");
            if (partisi->root) strcat(baris, ", sistem");
            print(baris);
        }
        if (!ada) print("  (tanpa tabel partisi)");
    }
    return 0;
}
