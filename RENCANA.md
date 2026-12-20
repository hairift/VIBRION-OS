# Rencana VIBRION OS

- [x] Periksa lisensi GPL v2, ABI i686, desktop dan repositori tujuan.
- [x] Pisahkan salinan kerja dari sumber asli. Bangun kernel, pengandar, aplikasi, TCC dan ISO di Linux.
- [x] Perbarui logo, latar, panel, dok dan menu. Tambahkan Ctrl+Spasi dan Tab.
- [x] Terapkan identitas Sayap, ikon baru, latar Kabut dan tipografi dengan penghalusan tepi.
- [x] Tambahkan ringkasan sistem `fastfetch` beserta manual.
- [x] Sediakan 46 manual berbahasa Indonesia dan perbarui pembaca indeks.
- [x] Perbarui nama variabel, komentar dan keluaran perintah di direktori `commands`, termasuk statistik memori, diska dan proses.
- [ ] Lokalkan sisa dialog, komentar, dokumentasi pengembang dan variabel. Pertahankan nama API, ABI dan pemberitahuan lisensi.
- [x] Uji ext2, GRUB, boot QEMU, pencarian, terminal, manual dan TCC. Simpan tangkapan layar asli.
- [x] Uji pemasangan otomatis ke diska virtual Q35 kosong, mulai ulang tanpa ISO, baca ulang berkas dan periksa ext2.
- [x] Cegah penyalinan ke inode yang sama dan uji jalur identik, tautan keras serta tautan simbolis.
- [x] Uji pengandar RTL8139 melalui ARP dan ping ke gerbang virtual.
- [x] Rekam 14 jendela aplikasi serta cocokkan keluaran AC97 dengan seluruh sampel nada bawaan.
- [ ] Uji seluruh alur aplikasi, jaringan eksternal, perangkat audio fisik, penyimpanan jangka panjang dan pemulihan.
- [x] Tulis panduan bahasa Indonesia beserta batasan dan hasil pengujian.
- [x] Jalankan diagnostik mode panjang dan kode C 64-bit dari GRUB.
- [x] Bangun konsol x86-64 dengan tabel halaman, interupsi PIT dan PS/2 serta pembaca ext2.
- [x] Jalankan program EDXI i686 bawaan melalui segmen kompatibilitas dan gerbang layanan kernel 64-bit. Uji uname, echo, cat, grep dan man.
- [x] Pulihkan konsol x86-64 sesudah dua jenis pengecualian CPU dari aplikasi pengguna.
- [x] Tampilkan konsol x86-64 pada layar grafis 1024 × 768 dengan latar Kabut dan kursor.
- [x] Tambahkan dok, tetikus PS/2, jendela yang bisa digeser, penjelajah ext2, pratinjau teks dan draf Catatan di RAM pada x86-64.
- [x] Uji pembacaan blok tak langsung ganda pada berkas WAV berukuran 384.044 bita.
- [x] Evaluasi PE32+ dan jalankan contoh konsol yang memakai tiga fungsi KERNEL32 di Windows dan VIBRION.
- [ ] Lengkapi SMP, penjadwalan, pengandar, grafis, seluruh layanan EDXI, pustaka dan TCC di x86-64. Uji kesetaraan aplikasi.
- [ ] Lengkapi dukungan aplikasi dan pemasang Windows. Uji pemakaian harian serta pemulihan data.
- [x] Siapkan deskripsi GitHub dan pemeriksa lokal untuk citra, tautan dokumentasi, repositori serta pekerjaan terbuka.
- [x] Siapkan prarilis 0.3-alfa untuk pengujian publik beserta kedua ISO dan checksum.
- [ ] Terbitkan versi stabil setelah penyelesaian dan pengujian target di atas.

## Aplikasi tambahan

- [ ] Sediakan layanan pemuatan ELF, antarmuka sistem dan pustaka yang diperlukan program Linux.
- [ ] Uji Xorg, Mesa, Thunar, MPV, NetSurf, HexChat dengan TLS serta permainan yang diminta. Versi saat ini belum menjalankan paket tersebut.
