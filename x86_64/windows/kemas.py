"""Siapkan program konsol PE32+ bawaan dan periksa daftar impor saat kompilasi."""
from pathlib import Path
import sys
import pefile

direktori = Path(sys.argv[1])
dasar = 0x40000000
dikenal = {"GetStdHandle": "keluaran", "WriteFile": "tulis", "ExitProcess": "selesai"}
with pefile.PE(str(direktori / "salam.exe")) as program:
    opsi = program.OPTIONAL_HEADER
    if (program.FILE_HEADER.Machine != 0x8664 or opsi.Magic != 0x20b or
            opsi.ImageBase != dasar or opsi.Subsystem != 3 or
            not 0 < opsi.AddressOfEntryPoint < opsi.SizeOfImage <= 0x600000):
        raise ValueError("Format program tidak cocok dengan ruang pengguna")
    if any(opsi.DATA_DIRECTORY[i].Size for i in (9, 13, 14)):
        raise ValueError("TLS, impor tertunda dan .NET belum tersedia")
    sambungan = []
    for pustaka in program.DIRECTORY_ENTRY_IMPORT:
        if pustaka.dll.lower() != b"kernel32.dll":
            raise ValueError("Pustaka belum tersedia")
        for fungsi in pustaka.imports:
            nama = fungsi.name.decode("ascii") if fungsi.name else ""
            posisi = fungsi.address - dasar
            if nama not in dikenal or not 0 <= posisi <= opsi.SizeOfImage - 8:
                raise ValueError("Impor tidak didukung " + nama)
            sambungan.append(f"    pasang_impor({posisi}, {dikenal[nama]});")
    (direktori / "salam.bin").write_bytes(program.get_memory_mapped_image())
    (direktori / "salam.h").write_text(
        f"#define TITIK_MASUK {opsi.AddressOfEntryPoint}\n" +
        "static void hubungkan(void) {\n" + "\n".join(sambungan) + "\n}\n")
