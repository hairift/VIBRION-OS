// VIBRION OS - fsinfo - periksa ruang sistem berkas
// Copyright (C) 2026  Alberto Sanfelice
// Lisensi GPL v2 (lihat LICENSE.TXT)
// Perintah mandiri di /system/sys_apps/commands. Kode keluar 0 berarti berhasil.

#include "stdio.h"
#include "unistd.h"

int main(int jumlah_argumen, char** argumen) {
    (void)jumlah_argumen; (void)argumen;
    sys_info_t s;
    sys_info(&s);
    if (!s.fs_blocks) { print("Unknown file system or unreadable disk."); return 1; }
    print("File system ext2");
    printf("  total inodes   %d\n", s.fs_inodes);
    printf("  free inodes    %d\n", s.fs_free_inodes);
    int per_mb = 1024 * 1024 / s.fs_block_size;
    printf("  total blocks   %d of %d bytes (%d MB)\n", s.fs_blocks, s.fs_block_size, s.fs_blocks / per_mb);
    printf("  free blocks    %d (%d MB)\n", s.fs_free_blocks, s.fs_free_blocks / per_mb);
    return 0;
}
