# Penerbitan VIBRION OS

Repositori tujuan adalah [hairift/VIBRION-OS](https://github.com/hairift/VIBRION-OS). [Prarilis 0.3-alfa](https://github.com/hairift/VIBRION-OS/releases/tag/v0.3-alfa) ditujukan untuk pengujian di mesin virtual. Pekerjaan terbuka untuk rilis stabil tercatat dalam [rencana](../RENCANA.md).

## Deskripsi repositori

> Sistem operasi eksperimental berbasis C dan Assembly untuk PC x86, dengan desktop i686, pengembangan x86-64, kompilator C bawaan di i686 dan dokumentasi bahasa Indonesia.

Topik yang sesuai antara lain `operating-system`, `kernel`, `c`, `assembly`, `i686`, `x86-64`, `ext2`, `qemu` dan `bahasa-indonesia`.

## Pemeriksaan lokal

Bangun citra dari sumber yang akan ditandai untuk rilis. Jalankan [uji mesin virtual](PENGUJIAN.md), lalu catat identitas commit, versi, arsitektur, hasil uji dan batasan. Periksa bahwa semua bahan yang akan disertakan boleh didistribusikan. Pertahankan pemberitahuan penulis dan ketentuan lisensi di dalam salinan sumber.

Jalankan dari akar proyek dengan Python 3.9 atau lebih baru dan Git.

```bash
python3 periksa_rilis.py
python3 periksa_rilis.py --alfa
```

Pemeriksa membandingkan SHA-256 kedua ISO, memeriksa tautan berkas lokal dalam Markdown, tujuan pengiriman Git, perubahan di luar commit serta daftar pekerjaan terbuka. Kode keluar 1 berarti masih ada hal yang perlu ditinjau. Pemeriksa berjalan tanpa menghubungi GitHub. Nilai SHA-256 hanya membuktikan kecocokan dengan catatan yang ada. Catatan pengujian tetap perlu dicocokkan dengan sumber dan citra yang akan dipublikasikan.

Opsi `--alfa` tetap menampilkan pekerjaan terbuka sebagai informasi. Kesalahan checksum, tautan, tujuan Git atau perubahan di luar commit tetap menghasilkan kode gagal pada kedua mode.

## Berkas untuk halaman rilis

| Berkas | Isi |
| --- | --- |
| `VIBRION-OS-i686.iso` | Desktop, pemasang dan Tiny C Compiler |
| `VIBRION-OS-i686.iso.sha256` | Sidik ISO i686 |
| `VIBRION-konsol-x86_64.iso` | Versi pengembangan 64-bit |
| `VIBRION-konsol-x86_64.iso.sha256` | Sidik ISO x86-64 |

Setelah target selesai, dorong cabang `main`, isi deskripsi repositori dan buat tag untuk commit yang diuji. Unggah keempat berkas sebagai lampiran rilis yang sesuai. Verifikasi ulang sidik lampiran setelah diunduh. Sertakan tautan ke sumber pada tag, panduan mesin virtual, daftar perubahan, batasan yang diketahui serta cara melaporkan masalah. Jangan sertakan diska uji dan berkas pribadi dalam lampiran.
