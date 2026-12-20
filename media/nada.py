"""Buat ulang bunyi pendek VIBRION dengan PCM stereo 48 kHz."""
from math import exp, pi, sin
from pathlib import Path
import struct
import wave

laju = 48000
isi = bytearray()
for i in range(2 * laju):
    waktu = i / laju
    kiri = kanan = 0
    for mulai, nada, arah in [(0, 293.665, -0.2), (0.18, 440, 0.25), (0.41, 659.255, 0.1)]:
        t = waktu - mulai
        if t < 0:
            continue
        fase = 2 * pi * nada * t
        amplitudo = min(1, t / 0.015, (2 - waktu) / 0.1) * exp(-3.5 * t)
        bunyi = amplitudo * (sin(fase) + 0.2 * sin(2 * fase) + 0.07 * sin(3 * fase))
        kiri += bunyi * (1 - arah)
        kanan += bunyi * (1 + arah)
    isi.extend(struct.pack("<hh", round(kiri * 6500), round(kanan * 6500)))

with wave.open(str(Path(__file__).with_name("startup.wav")), "wb") as berkas:
    berkas.setparams((2, 2, laju, 0, "NONE", "PCM"))
    berkas.writeframes(isi)
