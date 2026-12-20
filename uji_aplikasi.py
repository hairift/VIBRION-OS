"""Rekam jendela dan keluaran jaringan lokal pada CD tanpa diska fisik."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import time
import wave

akar = Path(__file__).resolve().parent
hasil = akar / "lokal" / "aplikasi"


def kirim(vm, perintah, jeda=0.18):
    print(perintah, file=vm.stdin, flush=True)
    time.sleep(jeda)


def ketik(vm, kata):
    for huruf in kata:
        tombol = {" ": "spc", "/": "slash", ".": "dot"}.get(huruf, huruf)
        kirim(vm, "sendkey " + tombol + " 60")
    kirim(vm, "sendkey ret", 1.8)


def rekam(vm, nama, ruang):
    kirim(vm, f"screendump {nama}.ppm", 0.6)
    foto = ruang / (nama + ".ppm")
    if not foto.is_file():
        raise RuntimeError("Tidak ada gambar untuk " + nama)
    shutil.copyfile(foto, hasil / foto.name)
    log = (ruang / "serial.log").read_text(errors="replace")
    if any(t in log for t in ("APP ERROR", "KERNEL PANIC", "OOM ERROR")):
        raise RuntimeError("Galat saat menguji " + nama)
    print("Tangkapan", nama, flush=True)


def periksa_suara(jalur):
    with wave.open(str(akar / "media" / "startup.wav"), "rb") as sumber:
        acuan = sumber.readframes(sumber.getnframes())
    with wave.open(str(jalur), "rb") as rekaman:
        if rekaman.getparams()[:3] != (2, 2, 48000):
            raise RuntimeError("Format audio AC97 berubah")
        data = rekaman.readframes(rekaman.getnframes())
    if not any(acuan) or acuan not in data:
        raise RuntimeError("Rekaman AC97 tidak memuat nada lengkap")
    print("Seluruh sampel nada cocok dengan rekaman AC97.")


def uji(ruang):
    hasil.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(akar / "VIBRION-OS-i686.iso", ruang / "sistem.iso")
    opsi = ["qemu-system-i386", "-machine", "accel=kvm:tcg", "-m", "512",
            "-smp", "2", "-cdrom", "sistem.iso", "-boot", "d", "-vga", "std",
            "-audiodev", "none,id=rekam,out.frequency=48000",
            "-device", "AC97,audiodev=rekam", "-nic", "user,model=rtl8139,restrict=on",
            "-serial", "file:serial.log", "-display", "none", "-monitor", "stdio"]
    log = ruang / "serial.log"
    with subprocess.Popen(opsi, cwd=ruang, stdin=subprocess.PIPE,
                          stdout=subprocess.DEVNULL, text=True) as vm:
        try:
            for _ in range(180):
                if log.exists() and "desktop siap" in log.read_text(errors="replace"):
                    break
                time.sleep(1)
            else:
                raise RuntimeError("Desktop belum siap")
            for nama in ["terminal", "berkas", "catatan", "gambar", "pemutar",
                         "halo", "kendali", "progres", "robot", "id3", "tolok",
                         "tanks", "tanksrt", "meadow"]:
                kirim(vm, "sendkey ctrl-spc", 1)
                if nama in ("terminal", "berkas"):
                    kirim(vm, "sendkey tab", 0.5)
                ketik(vm, nama)
                if nama == "terminal":
                    for perintah in ("net", "arping", "ping"):
                        ketik(vm, perintah)
                    time.sleep(2)
                if nama == "pemutar":
                    kirim(vm, "wavcapture suara.wav rekam 48000 16 2")
                    # Dari pusat layar 1024 x 768 ke tombol Putar.
                    for gerak in ("-70 15", "-70 15", "-49 12"):
                        kirim(vm, "mouse_move " + gerak)
                    kirim(vm, "mouse_button 1")
                    kirim(vm, "mouse_button 0", 3)
                    kirim(vm, "stopcapture 0")
                    shutil.copyfile(ruang / "suara.wav", hasil / "suara.wav")
                rekam(vm, nama, ruang)
                if nama == "terminal":
                    ketik(vm, "clear")
                    ketik(vm, "layar")
                    rekam(vm, "layar", ruang)
                    ketik(vm, "buka /system/wallpapers/kabut.jpg")
                    time.sleep(2)
                    rekam(vm, "foto", ruang)
        finally:
            if log.exists():
                shutil.copyfile(log, hasil / "serial.log")
            if vm.poll() is None:
                kirim(vm, "quit")
                try:
                    vm.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    vm.kill()
    periksa_suara(ruang / "suara.wav")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as sementara:
        uji(Path(sementara))
