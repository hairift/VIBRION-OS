# Pengujian mesin virtual

Jalankan perintah dari direktori utama proyek di Linux atau WSL 2. Gunakan satu proses `uji.sh` per direktori kerja agar berkas hasilnya tidak saling menimpa. Skrip memakai BIOS, VGA standar, 512 MiB RAM dan dua CPU. QEMU mencoba KVM lalu beralih ke emulasi perangkat lunak bila diperlukan.

## Memeriksa hasil kompilasi

```bash
bash bangun.sh
sha256sum -c VIBRION-OS-i686.iso.sha256
bash uji.sh --tcc
python3 uji_smp.py --putaran 3
python3 uji_pasang.py
python3 uji_aplikasi.py
bash x86_64/bangun.sh
python3 x86_64/uji_meja.py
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
| `arsitektur.ppm` | Konsol x86-64 menjalankan program i686 dan kembali ke baris perintah |
| `pemasangan/selesai.ppm` | Pemasang mengonfirmasi penulisan dan pembacaan ulang diska |
| `pemasangan/baca.ppm` | Perintah `cat bukti` menghasilkan `vibrion` setelah mulai ulang |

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

Pada pembuatan berikutnya, ISO i686 dengan SHA-256 `cf614bbcf49976be86031f67d8e0986cfc8fb044cddab29b67fbcf2b63b0ab42` lulus uji terminal dan program C. Kalkulator menampilkan 13 untuk 6 + 7. Pengaturan menampilkan lima pilihan. Judul jendela kedua aplikasi mengikuti nama di menu.

![Kalkulator setelah penjumlahan](kalkulator.png)

![Panel utama Pengaturan](pengaturan.png)

## Uji aplikasi dan suara

ISO i686 dengan SHA-256 `1a0233dfaa181cad06408d0440f52f34fe380554e4c7eed56cd03973a65d59f3` lulus pengujian ulang terminal, kompilasi C, kalkulator dan pemasangan. Skrip `uji_aplikasi.py` juga merekam 14 jendela. Tangkapan layar memastikan jendela terbuka. Setiap fungsi di dalamnya masih perlu diuji tersendiri.

Pada jaringan virtual terbatas, RTL8139 mendapat jawaban ARP dan balasan ping dari gerbang 10.0.2.2. Uji ini tidak membutuhkan akses internet.

![Hasil ARP dan ping di Terminal](app-terminal.png)

Pemutar membuka `/system/media/startup.wav`. QEMU merekam keluaran AC97 ke `lokal/aplikasi/suara.wav`. Seluruh 384.000 bita sampel PCM berurutan cocok dengan sumber. Skrip menggunakan perintah monitor `wavcapture` dan `stopcapture`. Versi QEMU yang dipakai menandai kedua perintah sebagai usang.

## Pemasangan dan mulai ulang

Mesin Q35 menggunakan RAM 512 MiB, dua CPU, VGA standar dan diska virtual kosong 256 MiB. Pemasang meminta persetujuan sebelum menulis. Setelah penyalinan dan pemeriksaan tabel partisi, mesin dinyalakan tanpa CD. Perintah `echo vibrion > bukti` dijalankan dari terminal pada diska. Setelah mesin dinyalakan lagi, `cat bukti` menghasilkan `vibrion`. Pemeriksaan terpisah dengan `debugfs` mengonfirmasi isi berkas dan `e2fsck -fn` lulus kelima tahap.

![Persetujuan penghapusan diska virtual](konfirmasi.png)

![Berkas setelah mulai ulang dari diska](baca.png)

## Konsol x86-64

ISO dengan SHA-256 `05c86bcc84edc113ad025a45b1d84642a08938b99837c0c1015d5e00e7424b3a` berhasil membaca direktori akar dan manual dari ext2. Lima program EDXI i686 menghasilkan kode keluar nol. Pengujian mencakup `cat` untuk profil, `grep` untuk kata desktop dan `man help`. Setelah `jalankan ujipulih` menghasilkan dua pengecualian CPU, konsol masih berhasil menjalankan `uname` dan `echo halo`. Jam tetap berjalan.

Pengujian yang sama lulus pada ISO grafis dengan SHA-256 `c50b00ee030edd1a85cc95def1bdaf08e2037b32d6edc1444168a4955f0fadb7`. Tangkapan layar QEMU berukuran 1024 × 768 memperlihatkan perintah, keluaran dan kursor sesudah pemulihan.

![Konsol grafis x86-64 setelah uji pemulihan](arsitektur.png)

## Pengujian desktop 64-bit

ISO dengan SHA-256 `4e99b066d59b050a52806f3c65546cbee7b9d079ba57c9574d8d101c1befc6f1` membaca 384.044 bita dari `/system/media/startup.wav` hingga blok tak langsung ganda. Program `salam.exe` menghasilkan pesan yang sama dan kode keluar nol di Windows dan VIBRION. Uji berikutnya menjalankan kembali program i686 `echo` lalu membaca jam kernel.

Skrip `uji_meja.py` mengirim gerakan tetikus dan klik dok, lalu menelusuri direktori hingga `/system/man/ai`. Pemeriksa membedakan warna huruf manual dari pesan galat berkas biner. Skrip juga mengetik draf dua baris, menyembunyikan jendela, membandingkan layar setelah draf dibuka kembali, menyeret jendela dan memeriksa posisi baru kursor teks. Terakhir, F1 membuka terminal untuk menjalankan `versi`. Hasil tangkapan tersimpan di `lokal/meja64`.

## Perlindungan salinan pada i686

Pada ISO `fd64415890ca342825159b4e3cd2d21986c225ba086e3074953923d0860839ea`, TCC berhasil mengompilasi dan menjalankan program C. Perintah `cp` menolak tujuan yang sama dengan sumber dalam tiga percobaan. Percobaan pertama menggunakan nama identik, kedua melalui tautan keras dan ketiga melalui tautan simbolis. Salinan ke `b.c` masih memuat kode C semula. Uji pemasangan pada diska virtual kosong juga lulus, termasuk pembacaan berkas setelah mulai ulang dan lima tahap pemeriksaan ext2.

## Pengujian setelah pelokalan perintah

Versi i686 `54cae95918092e455272b229a3c89109f2c626f0aac20d95c5467477ab547a66` menjalankan uji terminal, TCC dan perlindungan salinan. Skrip `uji_teks.py` mencocokkan pola huruf dari `gfx.c` dengan piksel hijau di jendela terminal bawaan pada layar 1024 × 768. Pemeriksa mengenali pesan sukses program C, tiga penolakan penyalinan, isi kode yang disalin, statistik memori dan ringkasan proses. Warna teks lain serta bentuk huruf yang sama persis membutuhkan pemeriksaan visual.

![Memori, sistem berkas dan waktu aktif](statistik.png)

![Pemakaian dua prosesor virtual](proses.png)

Versi x86-64 `0c3e0ed2990847d4b1b70f342d764e7d10c13679cfe22f84d2b5027126542b7b` lulus pengujian ulang lima program i686, contoh Windows, pemulihan pengecualian, pembacaan WAV dan interaksi desktop.

Pengujian ulang ISO i686 `54cae95918092e455272b229a3c89109f2c626f0aac20d95c5467477ab547a66` mencakup pemasangan, dua kali boot dari diska virtual, pembacaan berkas, lima tahap pemeriksaan ext2, 14 jendela serta kecocokan sampel audio AC97. Tangkapan Pengaturan yang sebelumnya menduplikasi gambar Kalkulator sudah diganti. Pemeriksa membandingkan area hasil Kalkulator dan ikon perangkat di Pengaturan dengan gambar acuan pada tema dan resolusi bawaan.

## Pengujian yang masih diperlukan

Uji pemulihan saat kehabisan ruang, perubahan tautan selama penyalinan, perubahan resolusi berulang, layanan Ollama dan koneksi jaringan eksternal. Uji pada perangkat fisik belum dilakukan.
