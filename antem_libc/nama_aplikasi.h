#ifndef VIBRION_NAMA_APLIKASI_H
#define VIBRION_NAMA_APLIKASI_H
#include "string.h"

// Label bersama menjaga nama berkas EDXI dan jalur program tetap utuh.
static inline const char* nama_lokal(const char* nama) {
    static const struct { const char *berkas, *label; } daftar[] = {
        {"note","Catatan"}, {"files","Berkas"}, {"settings","Pengaturan"},
        {"player","Pemutar"}, {"images","Gambar"}, {"calculator","Kalkulator"},
        {"controls","Kendali"}, {"bench","Tolok ukur"}, {"Hello","Halo"},
        {"progress","Progres"}, {"screen_test","Uji layar"}, {"window_test","Uji jendela"},
        {"install","Pasang"}, {"app","Contoh"}
    };
    for (unsigned i = 0; i < sizeof daftar / sizeof daftar[0]; ++i)
        if (!strcmp(nama, daftar[i].berkas)) return daftar[i].label;
    return nama;
}

#endif
