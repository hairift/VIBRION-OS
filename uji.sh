#!/usr/bin/env bash
# Uji lewat CD virtual tanpa menyambungkan diska pengguna.
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p lokal
patokan=$(mktemp)
citra=$(mktemp)
trap 'rm -f "$citra" "$patokan"' EXIT
cp VIBRION-OS-i686.iso "$citra"
: > lokal/serial.log
ketik() {
    local tombol
    for tombol in "$@"; do
        echo "sendkey $tombol 45"
        sleep 0.24
    done
    echo "sendkey ret"
    sleep 2
}
{
    for ((i=0;i<180;i++)); do grep -q "desktop siap" lokal/serial.log && break; sleep 1; done
    if ! grep -q "desktop siap" lokal/serial.log; then echo quit; exit 1; fi
    sleep 2
    echo 'mouse_move 100 0'
    echo 'mouse_move 100 0'
    echo 'mouse_move 100 0'
    sleep 1
    echo 'screendump lokal/desktop.ppm'
    echo 'sendkey ctrl-spc'
    sleep 2
    echo 'screendump lokal/menu.ppm'
    for tombol in tab t e r m ret; do echo "sendkey $tombol"; sleep 0.3; done
    sleep 3
    for tombol in u n a m e ret; do echo "sendkey $tombol"; sleep 0.3; done
    sleep 2
    echo 'screendump lokal/terminal.ppm'
    ketik f a s t f e t c h
    echo 'screendump lokal/fastfetch.ppm'
    for tombol in m a n spc d e s k t o p ret; do echo "sendkey $tombol"; sleep 0.2; done
    sleep 2
    echo 'screendump lokal/manual.ppm'
    if [[ ${1:-} == --tcc ]]; then
        ketik c l e a r
        # echo "int main(){return 0;}" > uji.c
        ketik e c h o spc shift-apostrophe i n t spc m a i n shift-9 shift-0 shift-bracket_left r e t u r n spc 0 semicolon shift-bracket_right shift-apostrophe spc shift-dot spc u j i dot c
        ketik c a t spc u j i dot c
        ketik t c c spc u j i dot c
        sleep 3
        ketik dot slash u j i dot e d x i spc shift-7 shift-7 spc e c h o spc l u l u s
        sleep 2
        echo 'screendump lokal/tcc.ppm'
        ketik c p spc u j i dot c spc u j i dot c
        ketik l n spc u j i dot c spc k
        ketik c p spc u j i dot c spc k
        ketik l n spc minus s spc u j i dot c spc s
        ketik c p spc u j i dot c spc s
        ketik c p spc u j i dot c spc b dot c
        ketik c a t spc b dot c
        ketik c a t spc h i l a n g
        sleep 2
        echo 'screendump lokal/berkas.ppm'
        ketik c l e a r
        ketik m e m i n f o
        ketik f s i n f o
        ketik t i m e
        ketik l s spc slash
        echo 'screendump lokal/statistik.ppm'
        ketik t o p spc minus n spc 1
        sleep 2
        echo 'screendump lokal/proses.ppm'
        echo 'sendkey ctrl-spc'
        sleep 1
        ketik k a l k
        sleep 2
        ketik 6 shift-equal 7
        sleep 1
        echo 'screendump lokal/kalkulator.ppm'
        echo 'sendkey ctrl-spc'
        sleep 1
        ketik tab p e n g
        sleep 2
        echo 'screendump lokal/pengaturan.ppm'
        # Dari posisi penunjuk sesudah boot ke ikon Tentang.
        echo 'mouse_move -70 30'
        echo 'mouse_move -65 34'
        sleep 1
        echo 'mouse_button 1'
        sleep 0.25
        echo 'mouse_button 0'
        sleep 1
        echo 'mouse_move 96 0'
        echo 'mouse_move 96 0'
        sleep 1
        echo 'screendump lokal/tentang.ppm'
    fi
    echo quit
} | qemu-system-i386 -machine accel=kvm:tcg -m 512 -smp 2 -boot d -cdrom "$citra" \
    -vga std -audio none -device AC97 -nic user,model=rtl8139,restrict=on -display none \
    -serial file:lokal/serial.log -monitor stdio >/dev/null
if grep -E 'APP ERROR|KERNEL PANIC|OOM ERROR' lokal/serial.log; then exit 1; fi
for nama in desktop menu terminal manual fastfetch; do
    test -s "lokal/$nama.ppm" && test "lokal/$nama.ppm" -nt "$patokan" || exit 1
done
if [[ ${1:-} == --tcc ]]; then
    for nama in tcc berkas statistik proses kalkulator pengaturan tentang; do
        test -s "lokal/$nama.ppm" && test "lokal/$nama.ppm" -nt "$patokan" || exit 1
    done
    python3 uji_teks.py
fi
