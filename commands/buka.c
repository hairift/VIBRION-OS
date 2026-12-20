// Pembuka gambar dan teks dari shell. Berkas tidak pernah dijalankan.
#include "stdio.h"
#include "unistd.h"
#include "string.h"

int main(int jumlah, char **argumen) {
    if (jumlah != 2 || !argumen[1][0] || strchr(argumen[1], '"')) {
        print("cara pakai: buka BERKAS");
        return 2;
    }
    char jalur[128] = {0}, perintah[144];
    if (argumen[1][0] != '/') {
        if (!getcwd(jalur, sizeof jalur) || strlen(jalur) >= sizeof jalur - 1) return 1;
        if (strcmp(jalur,"/")) strcat(jalur,"/");
    }
    if (strlen(jalur) + strlen(argumen[1]) >= sizeof jalur) {
        print("Jalur terlalu panjang.");
        return 1;
    }
    strcat(jalur, argumen[1]);
    int jenis;
    if (file_stat(jalur, &jenis, 0) || jenis != 0) {
        print("Berkas biasa tidak ditemukan.");
        return 1;
    }
    const char *akhiran = strrchr(jalur,'.');
    int gambar = akhiran && (!strcmp(akhiran,".jpg") || !strcmp(akhiran,".jpeg") ||
                             !strcmp(akhiran,".bmp") || !strcmp(akhiran,".svg"));
    if (!gambar && (!akhiran || (strcmp(akhiran,".txt") && strcmp(akhiran,".c") &&
        strcmp(akhiran,".h") && strcmp(akhiran,".md") && strcmp(akhiran,".conf")))) {
        print("Jenis berkas belum didukung.");
        return 1;
    }
    if (desktop_pid() <= 0) { print("Buka desktop terlebih dahulu."); return 1; }
    strcpy(perintah, gambar ? "images \"" : "note \"");
    strcat(perintah, jalur);
    strcat(perintah, "\"");
    return launch_app_args(gambar ? "/apps/images.edxi" : "/apps/note.edxi", perintah) < 0;
}
