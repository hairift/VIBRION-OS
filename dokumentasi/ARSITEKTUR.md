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

## Konsol grafis 64-bit

GRUB menyiapkan layar RGB 1024 × 768. Modul `grafis.c` memetakan memori video mulai dari alamat virtual 2 GiB dengan akses khusus kernel. Setiap baris mengikuti jarak antarbaris yang diberikan GRUB. Konsol menyimpan 80 kolom dan 25 baris di RAM. Saat menunggu masukan, konsol menggambar ulang sel yang berubah dan posisi kursor lama serta baru.

Skrip kompilasi mengambil tabel huruf dari `aksara.h` dan mengemas piksel latar Kabut dalam berkas kernel. Pustaka Pillow digunakan untuk membangun dan menguji citra. Pengandar PS/2 menerima gerakan serta tombol kiri melalui IRQ 12. Dok memilih satu tampilan aktif. Terminal, Berkas dan Catatan berjalan di dalam kernel. Aplikasi grafis EDXI masih membutuhkan layanan jendela tersendiri.

## Batas portabilitas

Target desktop memakai penunjuk 32-bit. Pada target konsol, `x86_64/awal.S` menerima kendali dari GRUB dalam mode terlindung lalu mengaktifkan PAE, tabel halaman empat tingkat dan mode panjang. Pemetaan identitas 1 GiB pertama menampung kernel dan modul diska. `interupsi.c` mengatur IDT, PIC, pengatur waktu PIT serta antrean tombol PS/2.

`volume.c` membaca citra ext2 1 KiB bawaan melalui modul Multiboot. Pembaca mendukung 12 blok langsung dan dua tingkat blok tak langsung, dengan kapasitas hingga 65.804 blok per berkas. Tautan simbolis dan berkas renggang belum didukung. Ketik `periksa /system/media/startup.wav` untuk membaca berkas hingga akhir.

`edxi.c` memuat satu program i686 dari daftar bawaan ke ruang pengguna 8 MiB pada alamat virtual `0x40000000`. Program dimulai setelah kepala EDXI 16 bita. `masuk.S` masuk ke segmen kompatibilitas pada tingkat hak pengguna. Gerbang `int 0x80` memakai tumpukan TSS untuk kembali ke kernel 64-bit. Layanan yang tersedia meliputi peta memori, penulisan terminal, pembacaan sebagian berkas, satu deskriptor baca dan penghentian proses.

`jalankan ujipulih` menguji instruksi tidak sah dan instruksi istimewa dari tingkat pengguna. Penangan memeriksa segmen kode tersimpan lalu mengembalikan kendali ke konsol. Pengecualian di kernel tetap menghentikan mesin.

Pengembangan berikutnya mencakup pergantian konteks, hak akses per halaman, prosesor tambahan, penulisan ext2, layanan grafis dan Tiny C Compiler. Jalankan hanya citra bawaan dalam VM. Program yang berulang tanpa akhir masih bisa memblokir konsol.

## Percobaan aplikasi Windows x64

MinGW-w64 mengompilasi `windows/salam.c` menjadi program konsol PE32+ dengan alamat dasar tetap. Alat `windows/kemas.py` memakai pefile untuk memetakan bagian program ketika membangun ISO. Alat ini menolak impor dari pustaka lain dan menyusun daftar alamat fungsi untuk contoh tersebut. Salinan EXE untuk uji pembanding berada di `lokal/salam.exe`.

Perintah `jalankan salam.exe` menyalin citra dan fungsi pendamping ke ruang pengguna. Proses memakai segmen 64-bit dengan tingkat hak pengguna. `windows/layanan.S` menyediakan bagian dari `GetStdHandle`, `WriteFile` dan `ExitProcess` untuk keluaran standar sinkron. Panggilan terakhir mengembalikan kendali ke terminal. Dukungan ini terbatas pada contoh bawaan. Pemuatan DLL umum, relokasi dinamis, program grafis Windows dan pemasang belum tersedia.

## Batas uji

Uji desktop memakai CD virtual. Uji pemasangan memakai diska Q35 sementara. Pengandar audio dapat terdeteksi meskipun keluaran suara mesin uji dinonaktifkan. Pemeriksaan ext2 menilai konsistensi citra setelah pemasangan dan mulai ulang. Ketahanan terhadap pemutusan daya, isolasi proses dan kesetaraan seluruh aplikasi masih memerlukan uji tersendiri.
