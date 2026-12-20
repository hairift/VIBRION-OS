#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
uji=$(mktemp -d)
trap 'rm -rf "$uji"' EXIT
mkdir -p "$uji/cd/boot/grub"
gcc -m64 -c awal.S -o "$uji/awal.o"
gcc -m64 -c masuk.S -o "$uji/masuk.o"
gcc -m64 -c windows/layanan.S -o "$uji/layanan.o"
x86_64-w64-mingw32-gcc -Os -nostdlib -ffreestanding -Wl,--image-base,0x40000000,--disable-dynamicbase,--entry,mulai -o "$uji/salam.exe" windows/salam.c -lkernel32
python3 windows/kemas.py "$uji"
sed -n '/^prop_char_t font_prop\[/,/^};/p' ../gfx.c > "$uji/huruf.h"
python3 - "$uji/latar.bin" <<'PY'
from PIL import Image, ImageOps
import sys
with Image.open("../wallpapers/carina.jpg") as gambar, open(sys.argv[1], "wb") as hasil:
    hasil.write(ImageOps.fit(gambar, (1024, 768)).tobytes("raw", "BGRX"))
PY
gcc -m64 -c -x assembler -o "$uji/latar.o" - <<AKHIR
.section .rodata
.balign 4
.global latar
latar: .incbin "$uji/latar.bin"
.global salam_awal, salam_akhir
salam_awal: .incbin "$uji/salam.bin"
salam_akhir:
.section .note.GNU-stack,"",@progbits
AKHIR
for nama in inti interupsi konsol volume edxi grafis; do
    gcc -I"$uji" -m64 -ffreestanding -fno-pie -mno-red-zone -mgeneral-regs-only -fno-stack-protector \
        -O2 -Wall -Wextra -Werror -c "$nama.c" -o "$uji/$nama.o"
done
ld -m elf_x86_64 -T taut.ld "$uji"/*.o -o "$uji/inti.elf"
# GRUB masuk dalam mode 32-bit. Kode yang sudah ditautkan tetap memuat inti 64-bit.
objcopy -O elf32-i386 "$uji/inti.elf" "$uji/cd/boot/awal"
grub-file --is-x86-multiboot "$uji/cd/boot/awal"
cat > "$uji/cd/boot/grub/grub.cfg" <<'AKHIR'
set timeout=0
terminal_output console
set gfxpayload=1024x768x32
menuentry "VIBRION OS - konsol x86-64" {
    multiboot /boot/awal
    module /boot/disk.img disk.img
    boot
}
AKHIR
xorriso -osirrox on -indev ../VIBRION-OS-i686.iso -extract /boot/disk.img "$uji/cd/boot/disk.img"
grub-mkrescue -o "$uji/uji.iso" "$uji/cd"
{
    for ((i=0;i<60;i++)); do
        if grep -q 'vibrion>' "$uji/catatan" 2>/dev/null; then break; fi
        sleep 1
    done
    for tombol in v e r s i ret l s spc slash ret w a k t u ret c a t spc slash s y s t e m slash m a n slash u n a m e ret \
        j a l a n k a n spc c a t spc slash s y s t e m slash p r o f i l e ret \
        j a l a n k a n spc g r e p spc d e s k t o p spc slash s y s t e m slash p r o f i l e ret \
        j a l a n k a n spc m a n spc h e l p ret \
        p e r i k s a spc slash s y s t e m slash m e d i a slash s t a r t u p dot w a v ret \
        j a l a n k a n spc u j i p u l i h ret \
        b e r s i h ret v e r s i ret j a l a n k a n spc u n a m e ret \
        j a l a n k a n spc s a l a m dot e x e ret \
        j a l a n k a n spc e c h o spc h a l o ret w a k t u ret; do
        echo "sendkey $tombol 50"
        sleep 0.16
    done
    sleep 1
    echo "screendump $uji/layar.ppm"
    echo quit
} | qemu-system-x86_64 -machine accel=kvm:tcg -m 256 -cdrom "$uji/uji.iso" \
    -display none -debugcon "file:$uji/catatan" -monitor stdio -nic none -no-reboot > "$uji/monitor"
cat "$uji/catatan"
grep -q 'LULUS:' "$uji/catatan"
grep -q 'Grafis 1024 x 768 aktif' "$uji/catatan"
grep -q 'kernel eksperimental' "$uji/catatan"
grep -q 'apps' "$uji/catatan"
grep -Eq 'Waktu aktif: [1-9][0-9]* detik' "$uji/catatan"
grep -q 'uname - lihat versi sistem' "$uji/catatan"
grep -q '^halo$' "$uji/catatan"
grep -q '^Bita terbaca: 384044$' "$uji/catatan"
grep -q 'VIBRION OS 0.2-alfa i686' "$uji/catatan"
grep -q '^Salam dari aplikasi Windows 64-bit!' "$uji/catatan"
test "$(grep -c '^Kode keluar: 0' "$uji/catatan")" -eq 6
test "$(grep -c '^Aplikasi dihentikan akibat pengecualian CPU' "$uji/catatan")" -eq 2
grep -q 'help - ringkasan perintah' "$uji/catatan"
if grep -q 'GALAT INTI' "$uji/catatan"; then exit 1; fi
python3 periksa_layar.py "$uji/layar.ppm"
mkdir -p ../lokal
cp "$uji/layar.ppm" ../lokal/arsitektur.ppm
cp "$uji/salam.exe" ../lokal/salam.exe
cp "$uji/uji.iso" ../VIBRION-konsol-x86_64.iso
cd ..
sha256sum VIBRION-konsol-x86_64.iso > VIBRION-konsol-x86_64.iso.sha256
