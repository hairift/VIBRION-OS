<p align="center">
  <img src="icons/vibrion.svg" width="126" alt="Lambang Sayap VIBRION">
</p>
<h1 align="center">VIBRION OS</h1>
<p align="center">
  <img alt="Versi 0.4.1 alfa" src="https://img.shields.io/badge/versi-0.4.1%20alfa-08746B">
  <img alt="Arsitektur i686" src="https://img.shields.io/badge/arsitektur-i686-163932">
  <img alt="Lisensi GPL versi 2" src="https://img.shields.io/badge/lisensi-GPL%20v2-18715d">
</p>

**Sayap** adalah prarilis VIBRION OS untuk PC x86 dengan BIOS. Versi i686 menyediakan desktop, pengelola berkas, penyunting teks, aplikasi multimedia, pemasang dan kompilator C.

Desktop ini memakai Cantarell, ikon Papirus, bilah atas gelap dan dok berisi enam aplikasi favorit. [Panduan GNOME](https://developer.gnome.org/hig/) menjadi acuan untuk judul jendela dan tipografi.

VIBRION OS dikembangkan oleh **Muhammad Arif Triyana**.

Lambang V terdiri dari dua sayap terlipat. Siluetnya juga muncul di terminal saat Anda mengetik **`fastfetch`**.

![Desktop Sayap dengan latar hutan berkabut](dokumentasi/desktop.png)

> **Gunakan mesin virtual untuk mencoba versi alfa.** Sesi dari ISO berjalan di RAM. Perubahan hilang saat sistem dimatikan. Jangan sambungkan diska berisi data penting ke pemasang.

## Unduhan prarilis 0.4.1-alfa

| Citra | Kegunaan | Verifikasi |
| --- | --- | --- |
| [Desktop i686](https://github.com/hairift/VIBRION-OS/releases/download/v0.4.1-alfa/VIBRION-OS-i686.iso) | Versi dengan aplikasi desktop, pemasang dan TCC | [SHA-256 i686](https://github.com/hairift/VIBRION-OS/releases/download/v0.4.1-alfa/VIBRION-OS-i686.iso.sha256) |

Unduh ISO beserta berkas SHA-256 ke folder yang sama. Di PowerShell, jalankan `Get-FileHash .\VIBRION-OS-i686.iso` lalu bandingkan hasilnya dengan isi berkas SHA-256.

## Menjalankan sistem

Siapkan mesin virtual dengan BIOS lama, VGA standar, dua prosesor virtual dan RAM 512 MiB. Pasang ISO sebagai CD pertama lalu pilih VIBRION OS. Jika tampilan bermasalah, coba entri resolusi BIOS.

```bash
sha256sum -c VIBRION-OS-i686.iso.sha256
qemu-system-i386 -m 512 -smp 2 -vga std -boot d \
  -cdrom VIBRION-OS-i686.iso -device AC97 -nic user,model=rtl8139,restrict=on
```

## Menjelajahi desktop

| Tindakan | Cara |
| --- | --- |
| Membuka menu | Klik lambang V atau tekan Ctrl+Spasi |
| Beralih antara Aplikasi dan Sistem | Tekan Tab saat menu terbuka |
| Menjalankan terminal | Buka menu, tekan Tab, ketik `term` dan tekan Enter |
| Menemukan bantuan | Ketik `help`, `man desktop` atau `man -k berkas` |
| Mengganti latar | Pilih Pengaturan di tab Sistem, lalu Tampilan |
| Kembali ke konsol | Simpan pekerjaan sebelum menekan Ctrl+F12 |

![Menu aplikasi dengan ikon dan pencarian](dokumentasi/menu.png)

Untuk melihat nama pengembang dan versi sistem, buka **Pengaturan > Tentang** atau ketik `uname` di Terminal.

![Informasi VIBRION OS di Pengaturan](dokumentasi/tentang.png)

## Membangun dari kode sumber

Jalankan dari akar proyek pada Linux atau WSL 2. Skrip memakai direktori sementara dan menghasilkan ISO baru beserta sidik SHA-256 di akar proyek. Salin hasil lama ke lokasi lain jika ingin mempertahankannya.

```bash
sudo apt-get install build-essential gcc-multilib binutils grub-common grub-pc-bin \
  xorriso e2tools e2fsprogs mtools qemu-system-x86 python3 python3-pil
bash bangun.sh
bash uji.sh
```

Skrip uji menunggu pemberitahuan desktop dari porta serial lalu mengirim masukan papan ketik. Periksa berkas PPM di `lokal/` untuk memastikan jendela dan teks yang diharapkan muncul. Log kernel tersimpan di `lokal/serial.log`.

## Hasil uji dan batasan

Jalankan `fastfetch` untuk melihat waktu aktif, CPU, memori, kapasitas ext2, resolusi dan sesi saat ini pada i686. Implementasi ini ditulis khusus untuk VIBRION.

![Ringkasan sistem di Terminal](dokumentasi/fastfetch.png)

| Perintah i686 | Kegunaan |
| --- | --- |
| `layar` | Menampilkan pengandar video serta resolusi tersedia |
| `buka /system/wallpapers/kabut.jpg` | Membuka latar di penampil Gambar |
| `buka /system/config/system.conf` | Membuka konfigurasi di Catatan |
| `man fastfetch` | Membaca penjelasan ringkasan sistem |

![Manual perintah desktop](dokumentasi/manual.png)

Uji lanjutan dengan `bash uji.sh --tcc` membuat berkas C di diska RAM, mengompilasinya dan menjalankan program. Shell mencetak `lulus` bila kode keluar program adalah nol.

![Kompilasi dan eksekusi program C dalam mesin virtual](dokumentasi/tcc.png)

### Pemasangan di diska virtual

Gunakan mesin Q35 dengan satu diska virtual kosong yang boleh dihapus dan pengendali SATA AHCI. Boot dari ISO i686. Buka menu Sistem, pilih Pasang, lalu periksa model dan kapasitas diska. Beri tanda persetujuan hanya jika diskanya benar. Pilih Pasang untuk melihat pertanyaan terakhir. Enter dan Esc membatalkan. Klik **Hapus (H)** atau tekan H untuk menghapus seluruh isi diska dan memasang sistem. Setelah selesai, lepaskan ISO sebelum memulai ulang.

Pemasang mengatur partisi dan sistem berkas ext2 secara otomatis. Belum tersedia pengaturan ukuran partisi, pemasangan berdampingan dengan sistem lain atau pemasangan UEFI.

![Persiapan pemasangan](dokumentasi/awal.png)

![Pemilihan diska pada pemasang](dokumentasi/pilih.png)

![Konfirmasi target pemasangan](dokumentasi/konfirmasi.png)

Jalankan `python3 uji_pasang.py` untuk mencoba pemasang pada diska sementara berkapasitas 256 MiB. Pengujian melepas ISO, membuka terminal dari sistem terpasang, menulis satu berkas lalu menyalakan mesin kembali. Skrip memeriksa isi berkas serta konsistensi ext2 sebelum menghapus diska sementara.

![Pemasangan ke diska virtual selesai](dokumentasi/selesai.png)

### Batasan versi alfa

Lokalisasi menyeluruh dan pengujian penggunaan harian masih terbuka. Penaut juga melaporkan segmen pengandar yang dapat dibaca, ditulis dan dieksekusi sekaligus. Belum ada jaminan keamanan atau keandalan untuk data penting.

- [Panduan aplikasi dan latihan terminal](dokumentasi/APLIKASI.md)
- [Prosedur uji dan cara membaca hasilnya](dokumentasi/PENGUJIAN.md)
- [Arsitektur dan panduan pengembangan](dokumentasi/ARSITEKTUR.md)
- [Identitas visual dan lisensi aset](dokumentasi/LATAR.md)
- [Rencana serta status pekerjaan](RENCANA.md)
- [Pemeriksaan dan penerbitan](dokumentasi/PENERBITAN.md)

## Lisensi dan aset

Kode sistem mempertahankan [GNU GPL versi 2](LICENSE.TXT). Tiny C Compiler karya Fabrice Bellard memiliki [ketentuan tersendiri](am-tcc/COPYING). Teks lisensi asli dan pemberitahuan hak cipta dipertahankan. Foto hutan berkabut karya Cristofer Maximilian. [Kredit aset dan tipografi](dokumentasi/LATAR.md).
