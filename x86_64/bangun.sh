#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
uji=$(mktemp -d)
trap 'rm -rf "$uji"' EXIT
mkdir -p "$uji/cd/boot/grub"
gcc -m64 -c awal.S -o "$uji/awal.o"
gcc -m64 -ffreestanding -fno-pie -mno-red-zone -mgeneral-regs-only -fno-stack-protector \
    -O2 -Wall -Wextra -Werror -c inti.c -o "$uji/inti.o"
ld -m elf_x86_64 -T taut.ld "$uji/awal.o" "$uji/inti.o" -o "$uji/inti.elf"
# GRUB masuk dalam mode 32-bit. Kode yang sudah ditautkan tetap memuat inti 64-bit.
objcopy -O elf32-i386 "$uji/inti.elf" "$uji/cd/boot/awal"
grub-file --is-x86-multiboot "$uji/cd/boot/awal"
cat > "$uji/cd/boot/grub/grub.cfg" <<'AKHIR'
set timeout=0
terminal_output console
menuentry "VIBRION OS - diagnostik x86-64" {
    multiboot /boot/awal
    boot
}
AKHIR
grub-mkrescue -o "$uji/uji.iso" "$uji/cd"
{
    for ((i=0;i<60;i++)); do
        if grep -q 'LULUS:' "$uji/catatan" 2>/dev/null; then break; fi
        sleep 1
    done
    echo "screendump $uji/layar.ppm"
    echo quit
} | qemu-system-x86_64 -machine accel=kvm:tcg -m 256 -cdrom "$uji/uji.iso" \
    -display none -debugcon "file:$uji/catatan" -monitor stdio -nic none -no-reboot > "$uji/monitor"
cat "$uji/catatan"
grep -q 'LULUS:' "$uji/catatan"
mkdir -p ../lokal
cp "$uji/layar.ppm" ../lokal/arsitektur.ppm
cp "$uji/uji.iso" ../VIBRION-diagnostik-x86_64.iso
