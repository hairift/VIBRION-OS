# Arsitektur VIBRION OS

## Dari BIOS ke desktop

1. BIOS memulai GRUB dari CD virtual. Menu di `iso.sh` memuat kernel Multiboot dan mengirimkan `disk.img` sebagai modul.
2. `boot.S` menyiapkan tumpukan awal. `linker.ld` menempatkan kernel mulai alamat 1 MiB. `kernel_main` di `kernel.c` menerima informasi memori, modul, dan layar dari GRUB.
3. Kernel mengatur halaman memori serta interupsi. `acpi.c`, `smp.c` dan `smp_tramp.S` menangani perangkat keras dan prosesor tambahan. `ext2.c` membaca sistem berkas.
4. Terminal konsol menjalankan shell masuk. Perintah `desktop` di `/system/profile` membuka `/system/de.edxi`. Ctrl+F12 menutup sesi grafis beserta aplikasi di dalamnya.
5. Desktop memadukan permukaan jendela. `gfx.c` menyediakan fungsi gambar, `antem_libc` menyediakan antarmuka aplikasi dan `de.c` menangani peristiwa papan ketik, tetikus, serta daftar aplikasi.

## Menambah aplikasi

Gunakan `hello.c` sebagai contoh awal. Aplikasi bawaan dikompilasi dengan `build_apps.sh`. Penaut memakai `app_linker.ld`, kemudian skrip menambahkan `header_gui.bin` atau `header.bin`. Daftarkan aplikasi di `install_apps.sh` dan letakkan ikon di `icons/apps/NAMA/default.svg`. Pastikan nama berkas sama persis, termasuk kapitalisasinya. Uji peluncuran dari menu dan penutupan jendela.

Untuk perintah terminal, buat berkas C di `commands` dan manual di `man` dengan nama dasar yang sama. Baris pertama manual adalah `NAMA`. Baris berikutnya berisi nama perintah, spasi, tanda hubung, spasi, lalu ringkasan. Perintah `man -k` dan `help` memakai format ini.

## Batas portabilitas

Prosesor virtual x86-64 dapat menjalankan sistem i686 ini. Kernel dan program tetap memakai penunjuk 32-bit. Peralihan ke 64-bit memerlukan tabel halaman baru, GDT dan TSS, penangan interupsi, pergantian konteks, titik masuk prosesor tambahan, serta kesepakatan pemanggilan antara aplikasi dan kernel. Pemuat EDXI dan Tiny C Compiler perlu jalur kompatibilitas agar aplikasi lama tetap berjalan.

Menjalankan program Windows juga memerlukan pemuat PE, pustaka impor dan implementasi API yang digunakan program. Versi ini belum menyediakan lapisan tersebut. Jangan mengganti ekstensi berkas EXE menjadi EDXI.

## Batas uji

Uji otomatis memakai CD virtual tanpa diska tujuan. Pengandar audio dapat terdeteksi meskipun keluaran suara mesin uji dinonaktifkan. Deteksi kartu jaringan tidak membuktikan konektivitas. Pemeriksaan ext2 hanya menilai konsistensi citra saat dibuat. Pemasangan ke diska, ketahanan terhadap pemutusan daya, isolasi proses dan kesetaraan seluruh aplikasi masih memerlukan uji tersendiri.
