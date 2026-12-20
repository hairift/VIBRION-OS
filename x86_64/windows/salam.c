// Contoh konsol Windows 64-bit tanpa pustaka waktu jalan C.
#include <windows.h>

void mulai(void) {
    static const char pesan[] = "Salam dari aplikasi Windows 64-bit!\r\n";
    DWORD jumlah = 0;
    HANDLE keluaran = GetStdHandle(STD_OUTPUT_HANDLE);
    BOOL sukses = WriteFile(keluaran, pesan, sizeof pesan-1, &jumlah, NULL);
    ExitProcess(sukses && jumlah == sizeof pesan-1 ? 0 : 1);
}
