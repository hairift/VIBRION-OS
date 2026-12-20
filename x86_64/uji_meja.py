"""Uji interaksi PS/2 pada desktop 64-bit di mesin tanpa diska."""
from pathlib import Path
from PIL import Image
import subprocess
import sys
import tempfile
import time

akar = Path(__file__).resolve().parents[1]
iso = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else akar / "VIBRION-konsol-x86_64.iso"
hasil = akar / "lokal" / "meja64"
hasil.mkdir(parents=True, exist_ok=True)


def kirim(perintah, jeda=0.25):
    print(perintah, file=vm.stdin, flush=True)
    time.sleep(jeda)


def tombol(*daftar):
    for nama in daftar:
        kirim("sendkey " + nama + " 50")


def foto(nama):
    lokasi = ruang / (nama + ".ppm")
    time.sleep(0.6)
    kirim("screendump " + lokasi.name, 0.6)
    gambar = Image.open(lokasi)
    gambar.save(hasil / (nama + ".png"))
    print("Terekam", nama, flush=True)
    return gambar


def periksa(gambar, titik, warna):
    if gambar.getpixel(titik) != warna:
        raise RuntimeError(f"Piksel {titik} berbeda dari {warna}")


def uji():
    for _ in range(100):
        if log.exists() and "vibrion>" in log.read_text(errors="replace"):
            break
        time.sleep(1)
    else:
        raise RuntimeError("Terminal gagal dimulai")
    time.sleep(1)
    # Sinkronkan penunjuk sebelum mengukur perpindahan relatif.
    kirim("mouse_move 1 0", 0.8)
    for x, y in [(-70, 80), (0, 80), (0, 80), (0, 100)]:
        kirim(f"mouse_move {x} {y}")
    kirim("mouse_button 1", 0.5)
    kirim("mouse_button 0")
    akar_fs = foto("akar")
    periksa(akar_fs, (115, 198), (216, 234, 250))
    tombol("down", "down", "ret")
    sistem = foto("sistem")
    periksa(sistem, (115, 198), (216, 234, 250))
    if sistem.tobytes() == akar_fs.tobytes():
        raise RuntimeError("Folder tidak berubah")
    tombol(*(["down"]*6), "ret", "ret")
    manual = foto("manual")
    periksa(manual, (115, 198), (246, 249, 252))
    warna = manual.crop((110, 196, 900, 430)).getcolors()
    if not warna or sum(n for n, rgb in warna if rgb == (20, 37, 58)) < 300:
        raise RuntimeError("Pratinjau manual tidak memuat cukup teks")
    tombol("f3", "shift-v", "i", "b", "r", "i", "o", "n", "ret", "6", "4")
    draf = foto("catatan")
    periksa(draf, (132, 218), (22, 114, 202))
    tombol("f4")
    foto("desktop")
    tombol("f3")
    if foto("kembali").tobytes() != draf.tobytes():
        raise RuntimeError("Catatan berubah saat berganti tampilan")
    for _ in range(6):
        kirim("mouse_move 0 -100")
    kirim("mouse_button 1")
    kirim("mouse_move 50 -40", 0.8)
    kirim("mouse_button 0")
    geser = foto("geser")
    periksa(geser, (182, 178), (22, 114, 202))
    tombol("f1", "v", "e", "r", "s", "i", "ret")
    foto("terminal")
    pesan = log.read_text(errors="replace")
    if "kernel eksperimental" not in pesan or "GALAT INTI" in pesan:
        raise RuntimeError("Terminal tidak kembali")
    print("Lulus navigasi, pratinjau, catatan, seret dan terminal.")


with tempfile.TemporaryDirectory() as direktori:
    ruang = Path(direktori)
    log = ruang / "catatan"
    opsi = ["qemu-system-x86_64", "-machine", "accel=kvm:tcg", "-m", "256",
            "-cdrom", str(iso), "-vga", "std", "-display", "none", "-monitor",
            "stdio", "-debugcon", "file:catatan", "-nic", "none", "-no-reboot"]
    with subprocess.Popen(opsi, cwd=ruang, stdin=subprocess.PIPE,
                          stdout=subprocess.DEVNULL, text=True) as vm:
        try:
            uji()
        finally:
            if vm.poll() is None:
                kirim("quit")
                try:
                    vm.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    vm.kill()
