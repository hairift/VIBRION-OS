# Identitas visual Sayap

Logo [Sayap](../icons/vibrion.svg) memakai dua bidang terlipat yang membentuk huruf V. Sayap kiri yang lebih pendek dan sayap kanan yang terangkat memberi arah pada siluet, bahkan ketika tampil kecil di dok. Warna hijau laut tua membedakan tepi luar dari bidang mint.

## Latar Kabut

Foto hutan berkabut di Oregon karya [Cristofer Maximilian](https://unsplash.com/photos/foggy-icy-green-pine-trees-scenery-BO14MMJLMIk) digunakan berdasarkan [Lisensi Unsplash](https://unsplash.com/license). Berkas JPEG disimpan dalam format berurutan agar dapat dibaca pengurai gambar sistem. Ruang terang di atas pepohonan menjaga kontras bilah menu.

## Tipografi

Antarmuka memakai [Lato](../huruf/LISENSI-lato.txt) dan terminal memakai [Liberation Mono](../huruf/LISENSI-liberation.txt). Tabel piksel dalam `aksara.h` dihasilkan dari font di Debian. Kompilasi biasa memakai tabel yang sudah tersedia. Untuk membuatnya kembali, pasang `fonts-lato`, `fonts-liberation` dan `python3-pil` kemudian jalankan `python3 huruf/buat.py`. Periksa kembali lebar teks setelah mengganti font.

## Penyesuaian

Pada i686, masukkan berkas JPEG RGB nonprogresif yang boleh dibagikan ke direktori `wallpapers`. Gunakan nama pendek tanpa spasi dan ekstensi `.jpg`. Setelah membangun ISO, buka Pengaturan dan pilih Latar. Versi 64-bit menyertakan Kabut saat kompilasi.
