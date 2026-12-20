#!/usr/bin/env bash
# Kompilasi di direktori sementara agar sumber dan citra pengguna tetap utuh.
set -euo pipefail
cd "$(dirname "$0")"
asal=$PWD
ruang=$(mktemp -d)
trap 'rm -rf "$ruang"' EXIT
cp -r *.c *.h *.S *.ld *.sh makefile header*.bin sea.json profile \
    am-tcc antem_libc commands config src_system drivers icons man media huruf wallpapers "$ruang/"
cd "$ruang"
chmod +x *.sh
mkdir alat
export PATH="$ruang/alat:/usr/sbin:$PATH"
if ! command -v i686-elf-gcc >/dev/null; then
    for alat in 'gcc -m32 -march=i686 -fno-pie -no-pie -fno-stack-protector -Wl,--build-id=none' 'ld -m elf_i386' 'as --32' nm objcopy ar; do
        printf '#!/bin/sh\nexec %s "$@"\n' "$alat" > "alat/i686-elf-${alat%% *}"
    done
    chmod +x alat/*
fi
make -j4
grub-file --is-x86-multiboot myos.bin
./build_drivers.sh
./build_apps.sh
./build_tcc.sh
./make_disk.sh
./iso.sh
e2fsck -fn iso_dir/boot/disk.img
# e2cp kadang hanya mencetak peringatan. Bandingkan muatan penting dengan sumber.
periksa_isi() {
    e2cp "iso_dir/boot/disk.img:$1" "$ruang/salinan"
    cmp "$ruang/salinan" "$2"
    rm "$ruang/salinan"
}
periksa_isi /system/src/libc/build.sh src_system/libc_build.sh
periksa_isi /system/de.edxi de.edxi
periksa_isi /system/sys_apps/commands/tcc.edxi tcc_out/tcc.edxi
periksa_isi /boot/myos.bin myos.bin
periksa_isi /system/icons/vibrion.svg icons/vibrion.svg
for berkas in icons/*.txt; do
    periksa_isi "/system/$berkas" "$berkas"
done
for berkas in huruf/LISENSI-*.txt; do
    periksa_isi "/system/media/${berkas##*/}" "$berkas"
done
periksa_isi /system/wallpapers/kabut.jpg wallpapers/kabut.jpg
periksa_isi /system/media/startup.wav media/startup.wav
for halaman in man/*; do
    grep -qx NAMA "$halaman"
    periksa_isi "/system/$halaman" "$halaman"
done
cp os.iso "$asal/VIBRION-OS-i686.iso"
cd "$asal"
sha256sum VIBRION-OS-i686.iso > VIBRION-OS-i686.iso.sha256
