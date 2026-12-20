// Daftar resolusi yang benar-benar dilaporkan pengandar.
#include "stdio.h"

int main(void) {
    video_modes_t daftar = {0};
    video_modes(&daftar);
    if (daftar.count <= 0) {
        print("Tidak ada mode layar yang dilaporkan.");
        return 1;
    }
    printf("Pengandar  %s\n", daftar.name);
    for (int i = 0; i < daftar.count && i < 16; ++i)
        printf("%s %d x %d\n", i == daftar.current ? "*" : " ", daftar.w[i], daftar.h[i]);
    print("* Resolusi aktif. Buka Pengaturan untuk mengubahnya.");
    return 0;
}
