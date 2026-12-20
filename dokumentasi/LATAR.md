# Identitas visual Sayap

Logo [Sayap](../icons/vibrion.svg) memakai dua bidang terlipat yang membentuk huruf V. Sayap kiri yang lebih pendek dan sayap kanan yang terangkat memberi arah pada siluet, bahkan ketika tampil kecil di dok. Warna hijau laut tua membedakan tepi luar dari bidang mint.

## Latar Kabut

Foto hutan berkabut di Oregon karya [Cristofer Maximilian](https://unsplash.com/photos/foggy-icy-green-pine-trees-scenery-BO14MMJLMIk) digunakan berdasarkan [Lisensi Unsplash](https://unsplash.com/license). Berkas JPEG disimpan dalam format berurutan agar dapat dibaca pengurai gambar sistem. Ruang terang di atas pepohonan menjaga kontras bilah menu.

## Tipografi

Antarmuka menggunakan [Cantarell](../huruf/LISENSI-cantarell.txt) ukuran 15 piksel. Huruf biasa dan tebal mempunyai tabel lebar terpisah. Terminal memakai [DejaVu Sans Mono](../huruf/LISENSI-dejavu-core.txt) ukuran 13 piksel pada sel 8 kali 14 piksel. Kompilasi biasa menggunakan tabel di `aksara.h`. Untuk membuat ulang tabel di Debian, pasang `fonts-cantarell`, `fonts-dejavu-core` dan `python3-pil`, lalu jalankan `python3 huruf/buat.py`.

## Desktop dan ikon

Susunan judul jendela dan hierarki teks mengacu pada [panduan GNOME](https://developer.gnome.org/hig/). Desktop tetap digambar oleh VIBRION menggunakan perender sendiri. Bilah gelap menjaga kontras dengan langit. Dok menampilkan aplikasi favorit dan jendela aktif.

Ikon yang tercantum di [daftar sumber](../icons/SUMBER.txt) berasal dari [Papirus](https://github.com/PapirusDevelopmentTeam/papirus-icon-theme) edisi 20260801-1. Berkas SVG disertakan bersama [atribusi](../icons/PAPIRUS.txt) dan [lisensi GPL versi 3](../icons/GPL-3.txt).

## Penyesuaian

Pada i686, masukkan berkas JPEG RGB nonprogresif yang boleh dibagikan ke direktori `wallpapers`. Gunakan nama pendek tanpa spasi dan ekstensi `.jpg`. Setelah membangun ISO, buka Pengaturan dan pilih Latar.
