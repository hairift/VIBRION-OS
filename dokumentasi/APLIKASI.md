# Panduan aplikasi VIBRION OS

Klik lambang V di ujung kiri dok atau tekan Ctrl+Spasi. Menu memisahkan aplikasi pengguna dari alat sistem. Gunakan Tab untuk berpindah kelompok tanpa kehilangan kata pencarian. Enter membuka hasil pertama dan Esc menutup menu. Nama asli berkas juga bisa dipakai untuk mencari program.

## Pekerjaan sehari-hari di mesin virtual

| Aplikasi | Nama program | Kegunaan |
| --- | --- | --- |
| Berkas | `files` | Menjelajah direktori, memilih beberapa berkas, menyalin, memindahkan dan mengganti nama |
| Catatan | `note` | Menyunting berkas teks UTF-8 |
| Gambar | `images` | Membaca gambar JPEG, SVG dan BMP |
| Pemutar | `player` | Memutar suara WAV melalui perangkat audio yang didukung |
| Kalkulator | `calculator` | Menghitung dengan tombol layar atau papan ketik |
| Pengaturan | `settings` | Memilih resolusi, tata letak papan ketik, tema, latar dan ukuran ikon dok |
| Terminal | `terminal` | Menjalankan perintah dan skrip |
| ID3 | `ID3` | Menyunting, mengompilasi dan menjalankan program C |

Daftar ini menjelaskan fungsi yang diwarisi dari proyek asal. Uji tiap program dengan data sementara. Dalam sesi ISO, berkas yang Anda buat berada di RAM dan hilang saat mesin dimatikan.

## Latihan terminal

Buka terminal baru di sesi ISO. Gunakan nama berkas yang belum ada.

```sh
pwd
mkdir latihan
cd latihan
echo selamat pagi > pesan.txt
cp pesan.txt salinan.txt
cat salinan.txt
ls
man cp
```

Perintah `cp` dapat menimpa berkas tujuan. Kernel memeriksa apakah kedua jalur mengarah ke inode yang sama sebelum penyalinan. Jangan mengganti tautan atau mengubah berkas selama penyalinan berlangsung.

Untuk meninjau mesin, jalankan `ps`, `meminfo`, `fsinfo`, `disks`, `pci` dan `dmesg`. Perintah `top -n 3` membatasi pemantauan pada tiga pembaruan. Baca `man shell` untuk mempelajari penyaluran keluaran dan pengendalian pekerjaan.

## Program C pertama

Masukkan baris berikut di terminal. Tanda kutip ganda menjaga tanda titik koma di dalam kode C agar tidak diproses sebagai pemisah perintah.

```sh
echo "int main(){return 0;}" > uji.c
cat uji.c
tcc uji.c
./uji.edxi && echo lulus
```

Jika muncul `lulus`, program telah mengembalikan kode nol. Untuk membuat aplikasi grafis, pelajari `hello.c` dan `man tcc`.

## Robot dan simulasi

Aplikasi Robot menggunakan layanan model bahasa lokal melalui jaringan. Dalam rancangan proyek asal, pengguna menyeret robot dari dok ke tempat yang disediakan aplikasi untuk memberikan akses. Mengambil kembali robot mencabut izin. Konfigurasi QEMU dalam panduan utama membatasi koneksi jaringan. Sesi uji tersebut belum memverifikasi komunikasi dengan Ollama.

Simulasi Tanks melatih dua tank dari generasi ke generasi. TanksRT memperbarui dua tim saat simulasi berjalan. Meadow memodelkan tumbuhan, pemakan rumput dan pemangsa. Ketiganya memakai pustaka jaringan saraf lokal. Baca `man ai` untuk pengantar pemrogramannya.

## Galeri mesin virtual

Di Berkas, pilih direktori sistem untuk meninjau isi volume. Di ID3, mulailah dengan program C sederhana dari menu Contoh.

![Pengelola berkas pada direktori akar](app-berkas.png)

![Penyunting ID3](app-id3.png)

Pemutar menyediakan nada VIBRION selama dua detik. Gunakan perangkat AC97 lalu klik Putar pada jalur bawaan `/system/media/startup.wav`. Untuk membuat ulang berkas stereo PCM 16 bit pada 48 kHz, jalankan `python3 media/nada.py` di komputer pengembang sebelum membangun ISO.

![Pemutar dengan nada bawaan](app-pemutar.png)

Panel kanan kedua simulasi memperlihatkan masukan dan keputusan jaringan saraf.

![Dua tim dalam TanksRT](app-tanksrt.png)

![Simulasi ekosistem Meadow](app-meadow.png)

## Memeriksa layar dan membuka berkas

Ketik `fastfetch` di Terminal untuk melihat logo Sayap dan ringkasan sistem. Di desktop i686, jalankan `layar` untuk memeriksa pengandar dan resolusi. Tanda bintang menunjukkan resolusi aktif.

![Resolusi aktif dan pilihan pengandar VGA](app-layar.png)

Untuk membuka latar bawaan di Gambar, ketik `buka /system/wallpapers/kabut.jpg`. Perintah yang sama dapat membuka teks di Catatan, misalnya `buka catatan.txt` jika berkas itu ada di direktori aktif.

![Latar Kabut dibuka dari Terminal](app-foto.png)

## Pemasang

Program Pasang menulis tabel partisi dan sistem berkas. Untuk menguji, jalankan `python3 uji_pasang.py` dari akar proyek. Skrip menyiapkan satu diska virtual kosong dan menghapus citra sementara setelah uji. Jangan gunakan diska fisik atau citra yang menyimpan data penting.
