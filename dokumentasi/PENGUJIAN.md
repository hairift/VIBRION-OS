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
| `desktop.ppm` | Latar Kabut, bilah atas dan dok terlihat |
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

## Pengujian Sayap 0.3-alfa

### Desktop i686

Skrip `uji_teks.py` mengenali bentuk karakter dari tabel Liberation Mono yang digunakan oleh terminal. Pemeriksa membaca sel 8 kali 14 piksel pada posisi jendela bawaan. Ia mencari nama rilis dan informasi memori di `fastfetch`, pesan sukses TCC, hasil salinan dan keluaran perintah statistik. Sebagian huruf berwarna dapat luput dari pembaca. Hasil Kalkulator dan ikon Pengaturan dibandingkan dengan bagian gambar acuan.

![Perlindungan salinan ke nama sama, tautan keras dan tautan simbolis](berkas.png)

![Penggunaan RAM dan ext2](statistik.png)

![Pemakaian prosesor](proses.png)

![Hasil penjumlahan 6 dan 7](kalkulator.png)

![Lima pilihan Pengaturan](pengaturan.png)

### Pemasang

Uji menggunakan mesin virtual Q35 dengan dua prosesor, RAM 512 MiB, VGA standar dan diska kosong 256 MiB. Pada konfirmasi pertama, skrip menekan Enter lalu memastikan akses tulis masih terkunci dan sektor MBR masih kosong. Pada konfirmasi kedua, skrip menekan H. Pemasang menulis tabel partisi, volume ext2 serta pemuat awal. Setelah verifikasi, skrip menyalakan mesin tanpa ISO, menulis berkas, lalu memulai ulang untuk membaca berkas tersebut. Pemeriksaan terpisah dilakukan melalui `debugfs` dan `e2fsck -fn`.

![Tinjau target sebelum menghapus isi diska](konfirmasi.png)

![Berkas bukti setelah boot tanpa CD](baca.png)

### Perangkat virtual

Skrip `uji_aplikasi.py` mengirim ARP dan ping ke gerbang virtual 10.0.2.2. Akses jaringan luar dibatasi. Pengujian audio merekam AC97 melalui perintah monitor QEMU `wavcapture` dan `stopcapture`. Seluruh 384.000 bita sampel PCM dari `startup.wav` harus muncul secara berurutan dalam rekaman. Tangkapan jendela lain membantu meninjau peluncuran aplikasi. Setiap alur penyuntingan, pemutaran dan penyimpanan masih perlu diuji tersendiri.

![Uji jaringan lokal](app-terminal.png)

### Kernel 64-bit

Skrip pembangunan memeriksa mode panjang prosesor, tampilan grafis, jam, volume ext2 dan pembacaan 384.044 bita berkas WAV hingga blok tak langsung ganda. Pengujian mencakup lima program EDXI i686, contoh konsol Windows x64 dan pemulihan dua pengecualian CPU. Pesan `uname` berasal dari aplikasi i686. Gunakan `versi` untuk melihat arsitektur kernel.

![Terminal 64-bit dan program contoh](arsitektur.png)

Skrip `x86_64/uji_meja.py` mengirim gerakan tetikus dan klik dok, lalu membuka manual di Berkas. Skrip memeriksa isi draf sesudah berganti jendela, perpindahan kursor saat jendela diseret, dan respons terminal setelah F1.

## Hasil prarilis Sayap 0.3-alfa

Ketujuh pemeriksaan tampilan i686 lulus. Pada diska virtual kosong, Enter membatalkan konfirmasi pertama. Setelah konfirmasi dengan H, sistem berhasil dipasang dan dijalankan tanpa CD. Berkas uji masih terbaca setelah mulai ulang dan pemeriksaan ext2 dengan `e2fsck` lulus.

Di x86-64, uji navigasi, pratinjau, draf, seret jendela dan terminal lulus. Program contoh `salam.exe` mencetak pesan yang sama dan keluar dengan kode 0 di Windows dan VIBRION OS. Hasil ini hanya berlaku untuk program contoh tersebut.

Sidik SHA-256 berikut berlaku untuk ISO yang diunggah ke prarilis ini. Hasil kompilasi ulang dapat berbeda.

```text
7cd6152e969e01833342e4bc3ed42aa53e519b68e876a1895d529371d0e053be  VIBRION-konsol-x86_64.iso
f8ba1c68102fa12a111dab82fb4aedb0becce8671d5141a9941c5baad8171449  VIBRION-OS-i686.iso
```

## Batas pengujian

Pengujian dilakukan pada QEMU. Perangkat fisik, pemulihan setelah listrik terputus, perubahan tautan selama penyalinan, akses internet, Ollama dan pemakaian harian belum diverifikasi. Penaut masih melaporkan segmen pengandar yang memiliki izin baca, tulis dan eksekusi sekaligus.
