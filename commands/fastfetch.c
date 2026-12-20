// Ringkasan sistem VIBRION. Implementasi mandiri untuk ABI i686.
#include "../identitas.h"
#include "stdio.h"
#include "unistd.h"
#include "stdlib.h"
#include "string.h"

static const char *sayap[] = {
    "                     .:##",
    "                 .:#####/",
    "\\::..           /#####/  ",
    " \\::::::..    /#####/    ",
    "  \\:::::::\\  /####/      ",
    "    \\::::::\\/###/        ",
    "      \\::::###/          ",
    "       \\:###/            ",
    "        \\##/             ",
    "         \\/              "
};

static void label(int i, const char *judul) {
    if (isatty(1)) printf("\033[96m%s\033[0m   \033[92m%s\033[0m",sayap[i],judul);
    else printf("%s   %s",sayap[i],judul);
}

int main(void) {
    sys_info_t sistem;
    sys_info(&sistem);
    video_modes_t layar = {0};
    video_modes(&layar);
    proc_info_t *proses = NULL;
    int jumlah = proc_list_all(&proses);
    unsigned detik = sistem.uptime_ticks / 100;
    char tema[128] = {0};
    theme_get(tema);
    char *nama = strrchr(tema, '/');
    label(0,"VIBRION OS"); printf("   Sayap " VERSI_VIBRION "\n");
    label(1,"Kernel    "); printf("i686 / 32 bit\n");
    label(2,"Aktif     "); printf("%d jam %d menit %d detik\n",detik/3600,detik/60%60,detik%60);
    label(3,"CPU       "); printf("%d aktif dari %d terdeteksi\n",sistem.cpus_online,sistem.cpus_found);
    label(4,"RAM       "); printf("%d / %d MiB (aplikasi)\n",sistem.frames_used/256,(sistem.frames_used+sistem.frames_free)/256);
    label(5,"Diska     "); printf("%d / %d MiB (ext2)\n",(sistem.fs_blocks-sistem.fs_free_blocks)*sistem.fs_block_size/1048576,sistem.fs_blocks*sistem.fs_block_size/1048576);
    label(6,"Layar     ");
    if (layar.current >= 0 && layar.current < layar.count && layar.current < 16)
        printf("%d x %d\n",layar.w[layar.current],layar.h[layar.current]);
    else printf("tidak terdeteksi\n");
    label(7,"Sesi      "); printf("%s\n",desktop_pid()>0 ? "Desktop Sayap" : "Konsol");
    label(8,"Tema      "); printf("%s\n",nama ? nama+1 : tema);
    label(9,"Proses    "); printf("%d\n",jumlah);
    if (proses) free(proses);
    return 0;
}
