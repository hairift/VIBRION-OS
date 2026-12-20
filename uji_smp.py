"""Uji peluncuran terminal berulang dengan direktori terpisah untuk tiap VM."""
import argparse
import hashlib
from pathlib import Path
import shutil
import subprocess
import tempfile


def ringkasan(berkas):
    return hashlib.sha256(berkas.read_bytes()).hexdigest()


def jalankan(citra, ruang, nomor):
    tujuan = ruang / f"putaran-{nomor}"
    tujuan.mkdir()
    shutil.copyfile("uji.sh", tujuan / "uji.sh")
    (tujuan / citra.name).symlink_to(citra)
    subprocess.run(["bash", "uji.sh"], cwd=tujuan, check=True, timeout=240)
    hasil = tujuan / "lokal"
    catatan = (hasil / "serial.log").read_text(errors="replace")
    if "2 processors running" not in catatan:
        raise RuntimeError("Prosesor kedua belum aktif")
    layar = [hasil / f"{nama}.ppm" for nama in ("desktop", "menu", "terminal", "manual")]
    if len(set(map(ringkasan, layar))) != len(layar):
        raise RuntimeError("Ada dua tangkapan identik. Periksa perpindahan jendela.")
    tujuan_log = Path("lokal") / f"smp-{nomor}.log"
    tujuan_log.parent.mkdir(exist_ok=True)
    shutil.copyfile(hasil / "serial.log", tujuan_log)
    print(f"Putaran {nomor} selesai tanpa galat aplikasi pada log.", flush=True)


def utama():
    argumen = argparse.ArgumentParser(description=__doc__)
    argumen.add_argument("--putaran", type=int, default=3)
    opsi = argumen.parse_args()
    if opsi.putaran < 1:
        argumen.error("Jumlah putaran minimal satu")
    sumber = Path("VIBRION-OS-i686.iso")
    with tempfile.TemporaryDirectory() as sementara:
        ruang = Path(sementara)
        citra = ruang / sumber.name
        shutil.copyfile(sumber, citra)
        print("SHA-256", ringkasan(citra), flush=True)
        for nomor in range(1, opsi.putaran + 1):
            jalankan(citra, ruang, nomor)


if __name__ == "__main__":
    utama()
