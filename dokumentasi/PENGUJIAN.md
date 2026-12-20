# Pengujian mesin virtual

Jalankan perintah dari direktori utama proyek di Linux atau WSL 2. Gunakan satu proses `uji.sh` per direktori kerja agar berkas hasilnya tidak saling menimpa. Skrip memakai BIOS, VGA standar, 512 MiB RAM dan dua CPU. QEMU mencoba KVM lalu beralih ke emulasi perangkat lunak bila diperlukan.

## Memeriksa hasil kompilasi

```bash
bash bangun.sh
sha256sum -c VIBRION-OS-i686.iso.sha256
bash uji.sh --tcc
python3 uji_smp.py --putaran 3
bash x86_64/bangun.sh
```

Proses pembuatan ISO memeriksa tanda Multiboot dan konsistensi ext2 sebelum dan sesudah berkas pemasang ditambahkan. Skrip membandingkan kernel, desktop, kompilator, skrip pustaka, logo, latar bawaan serta isi setiap manual dengan berkas yang dimasukkan ke citra.

## Membaca hasil

Skrip membaca pesan kesiapan desktop dari porta serial. Jika aplikasi berhenti akibat galat memori, skrip mengembalikan kode gagal. Uji berulang memeriksa bahwa kedua CPU aktif dan empat tangkapan layar berbeda. Perubahan gambar bisa terjadi karena jam atau kursor. Periksa isi layar untuk memastikan respons aplikasi.

| Berkas dalam `lokal/` | Hasil yang diharapkan |
| --- | --- |
| `desktop.ppm` | Latar Carina, bilah atas dan dok terlihat |
| `menu.ppm` | Ctrl+Spasi membuka tab Aplikasi |
| `terminal.ppm` | Terminal terbuka dan `uname` menampilkan versi i686 |
| `manual.ppm` | Halaman `man desktop` berbahasa Indonesia |
| `tcc.ppm` | Program C dikompilasi, dijalankan dan menghasilkan status sukses |
| `berkas.ppm` | Penyalinan ke jalur identik ditolak, berkas salinan berisi program asli, pesan berkas hilang terbaca |
| `kalkulator.ppm` | Penjumlahan 6 dan 7 menghasilkan 13 |
| `pengaturan.ppm` | Panel perangkat dan sistem terbuka |
| `arsitektur.ppm` | ISO diagnostik melaporkan mode panjang aktif |

## Masalah yang ditangani

- Pada awalnya pembaca manual mencari judul bagian dalam bahasa Inggris. Kedua pembaca kini memakai `NAMA`.
- Skrip pembuatan diska sebelumnya dapat melewatkan skrip kompilasi pustaka. Pemeriksaan berkas dan pembandingan isi ditambahkan.
- Beberapa perintah menuliskan panjang pesan secara manual. Panjang string galat kini dihitung saat kompilasi.
- Perintah `cp`, `mv` dan `ln` memeriksa panjang gabungan nama serta direktori tujuan. Perintah `cp` juga memeriksa hasil penulisan.
- Saat dua CPU aktif, desktop pernah berhenti saat membaca ukuran jendela. Penangan galat halaman kini mencoba mengaitkan kembali pemetaan permukaan yang sudah dimiliki proses saat entri belum hadir. Permintaan tanpa pemetaan sah tetap ditolak. Uji berulang diperlukan karena masalah ini tidak selalu muncul.

## Catatan pengujian 0.2-alfa

ISO i686 dengan SHA-256 `916e619c293c7d79a58c3fcaede58057d3a8cb58a5984289c4c93896a7777851` melewati dua putaran singkat dan satu putaran lanjutan di QEMU tanpa galat aplikasi yang tercatat. Galat memori sebelumnya tidak muncul lagi dalam tiga sesi ini. Pembuatan ulang ISO dapat menghasilkan sidik berbeda karena waktu pembuatan dan metadata sistem berkas.

Penyalinan ke nama yang sama ditolak. Penyalinan ke nama berbeda menghasilkan isi yang sama dengan sumber. Permintaan membaca berkas yang tidak ada menghasilkan pesan galat.

![Hasil uji salin dan baca berkas](berkas.png)

Kalkulator menampilkan 13 untuk 6 + 7. Pengaturan menampilkan lima pilihan. Judul jendela kedua aplikasi masih berbahasa Inggris.

![Kalkulator setelah penjumlahan](kalkulator.png)

![Panel utama Pengaturan](pengaturan.png)

## Pengujian yang masih diperlukan

Uji pemasangan dan mulai ulang dari diska virtual kosong, pemulihan saat kehabisan ruang, alias jalur berkas, aplikasi grafis lain, perubahan resolusi berulang, layanan Ollama, jaringan dan keluaran suara. Uji pada perangkat fisik belum dilakukan.
