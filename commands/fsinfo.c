// VIBRION OS - fsinfo - periksa ruang sistem berkas
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    sys_info_t sistem;
    sys_info(&sistem);
    if (!sistem.fs_blocks || !sistem.fs_block_size || sistem.fs_block_size > 1024*1024) {
        print("Sistem berkas tidak dikenal atau diska tidak terbaca.");
        return 1;
    }
    print("Sistem berkas ext2");
    printf("  jumlah inode   %d\n", sistem.fs_inodes);
    printf("  inode bebas    %d\n", sistem.fs_free_inodes);
    int per_mib = 1024 * 1024 / sistem.fs_block_size;
    printf("  jumlah blok    %d x %d bita (%d MiB)\n", sistem.fs_blocks, sistem.fs_block_size, sistem.fs_blocks / per_mib);
    printf("  blok bebas     %d (%d MiB)\n", sistem.fs_free_blocks, sistem.fs_free_blocks / per_mib);
    return 0;
}
