// VIBRION OS - antem_fcntl
// Copyright (C) 2026  Alberto Sanfelice

// This program is free software; you can redistribute it and/or
// modify it under the terms of the GNU General Public License
// as published by the Free Software Foundation; version 2
// of the License.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program; if not, see
// <https://www.gnu.org/licenses/>.


// Konstanta POSIX untuk akses berkas

#ifndef _ANTEM_FCNTL_H
#define _ANTEM_FCNTL_H

// --- Mode akses dasar ---
#define O_RDONLY    0x0000  // Hanya baca
#define O_WRONLY    0x0001  // Hanya tulis
#define O_RDWR      0x0002  // Baca dan tulis

// --- Opsi pembuatan dan penulisan ---
#define O_CREAT     0x0040  // Buat berkas jika belum ada
#define O_EXCL      0x0080  // Gagal jika berkas sudah ada
#define O_TRUNC     0x0200  // Kosongkan berkas sebelum menulis
#define O_APPEND    0x0400  // Selalu tulis di akhir berkas

// Penanda kompatibilitas Windows dan DOS untuk TCC
#define O_BINARY    0x0000  // Berkas selalu diproses sebagai data biner

#endif
