"""Uji pemasangan hanya pada citra kosong sementara milik proses ini."""
import shutil
import subprocess
import tempfile
import time
from contextlib import contextmanager
from pathlib import Path

akar = Path(__file__).resolve().parent
hasil = akar / "lokal" / "pemasangan"


def kirim(vm, perintah, jeda=0.25):
    print(perintah, file=vm.stdin, flush=True)
    time.sleep(jeda)


def ketik(vm, teks):
    for tombol in teks.split():
        kirim(vm, "sendkey " + tombol, 0.22)
    time.sleep(1)


def foto(vm, nama):
    kirim(vm, f"screendump {nama}.ppm", 1)
    shutil.copyfile(ruang / (nama + ".ppm"), hasil / (nama + ".ppm"))


def gerak(vm, x, y):
    global posisi
    dx, dy = x - posisi[0], y - posisi[1]
    while dx or dy:
        a, b = max(-80, min(dx, 80)), max(-80, min(dy, 80))
        kirim(vm, f"mouse_move {a} {b}", 0.14)
        dx -= a
        dy -= b
    posisi = x, y


def klik(vm, x, y):
    gerak(vm, x, y)
    kirim(vm, "mouse_button 1")
    kirim(vm, "mouse_button 0", 1)


@contextmanager
def mesin(nama, cd=False):
    global posisi
    posisi = 512, 384
    log = ruang / (nama + ".log")
    opsi = ["qemu-system-i386", "-machine", "q35,accel=kvm:tcg", "-m", "512",
            "-smp", "2", "-vga", "std", "-display", "none", "-monitor", "stdio",
            "-serial", "file:" + str(log), "-nic", "none", "-no-reboot",
            "-drive", "file=kosong.img,format=raw,if=ide,index=0"]
    if cd:
        opsi.extend(["-boot", "d", "-cdrom", "sistem.iso"])
    with subprocess.Popen(opsi, cwd=ruang, stdin=subprocess.PIPE,
                          stdout=subprocess.DEVNULL, text=True) as vm:
        try:
            for _ in range(180):
                if vm.poll() is not None:
                    raise RuntimeError("Mesin berhenti saat boot")
                if log.exists() and "desktop siap" in log.read_text(errors="replace"):
                    break
                time.sleep(1)
            else:
                foto(vm, nama + "-gagal")
                raise RuntimeError("Desktop belum siap")
            print(nama, "desktop siap", flush=True)
            time.sleep(2)
            yield vm
            if any(t in log.read_text(errors="replace") for t in ("APP ERROR", "KERNEL PANIC", "OOM ERROR")):
                raise RuntimeError("Galat aplikasi")
        finally:
            if log.exists():
                shutil.copyfile(log, hasil / log.name)
            if vm.poll() is None:
                kirim(vm, "quit")
                try:
                    vm.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    vm.kill()


def terminal(vm):
    ketik(vm, "ctrl-spc tab t e r m ret")
    time.sleep(2)


def uji():
    hasil.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(akar / "VIBRION-OS-i686.iso", ruang / "sistem.iso")
    diska = ruang / "kosong.img"
    with diska.open("xb") as baru:
        baru.truncate(256 * 1024 * 1024)
    with mesin("pasang", True) as vm:
        ketik(vm, "ctrl-spc tab i n s t ret")
        time.sleep(2)
        gerak(vm, 862, 566)
        foto(vm, "awal")
        klik(vm, 718, 528)
        foto(vm, "pilih")
        klik(vm, 257, 469)
        klik(vm, 718, 528)
        foto(vm, "konfirmasi")
        ketik(vm, "ret")
        if "unlocked as an installation target" in (ruang / "pasang.log").read_text(errors="replace"):
            raise RuntimeError("Enter seharusnya membatalkan penghapusan")
        with diska.open("rb") as sumber:
            berubah = any(sumber.read(512))
        if berubah:
            raise RuntimeError("MBR berubah meskipun pemasangan dibatalkan")
        klik(vm, 718, 528)
        ketik(vm, "h")
        for _ in range(15):
            time.sleep(1)
            if "unlocked as an installation target" in (ruang / "pasang.log").read_text(errors="replace"):
                break
        else:
            raise RuntimeError("Pemasang belum membuka akses tulis")
        for _ in range(600):
            catatan = (ruang / "pasang.log").read_text(errors="replace")
            if "Pemasangan terverifikasi" in catatan:
                break
            if "Pemasangan gagal" in catatan or "APP ERROR" in catatan:
                foto(vm, "galat")
                raise RuntimeError(catatan[-350:])
            time.sleep(1)
        else:
            foto(vm, "batas")
            raise RuntimeError("Belum ada konfirmasi dari pemasang")
        time.sleep(2)
        gerak(vm, 862, 566)
        foto(vm, "selesai")
    with diska.open("rb") as data:
        data.seek(510)
        if data.read(2) != b"\x55\xaa":
            raise RuntimeError("MBR belum tertulis")
    with mesin("jalankan") as vm:
        terminal(vm)
        ketik(vm, "e c h o spc v i b r i o n spc shift-dot spc b u k t i ret")
        foto(vm, "tulis")
    with mesin("ulang") as vm:
        terminal(vm)
        ketik(vm, "c a t spc b u k t i ret")
        foto(vm, "baca")
    with diska.open("rb") as data:
        data.seek(2048 * 512)
        with (ruang / "partisi.img").open("wb") as tujuan:
            shutil.copyfileobj(data, tujuan)
    isi = subprocess.check_output(["debugfs", "-R", "cat /bukti", "partisi.img"], cwd=ruang)
    if isi.strip() != b"vibrion":
        raise RuntimeError("Isi berkas tidak sesuai setelah boot ulang")
    subprocess.run(["e2fsck", "-fn", "partisi.img"], cwd=ruang, check=True)
    print("Lulus uji pemasangan dan penyimpanan permanen.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as sementara:
        ruang = Path(sementara)
        uji()
