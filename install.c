// VIBRION OS - Installer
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

// Built by build_apps.sh (header_gui.bin), installed as
// /system/sys_apps/install.edxi: the Install item of the Main menu opens it.
//
// Installs the running system on a hard disk, which gets completely
// erased. What it writes:
//   sector 0         a new MBR: GRUB's boot code (/system/install/boot.img,
//                    440 bytes), a disk signature, one Linux partition
//                    (0x83) from sector 2048 to the end of the disk
//   sectors 1...     GRUB's core (/system/install/core.img), which finds the
//                    partition with /boot/myos.bin and reads its grub.cfg
//   sector 2048...   a new ext2 as large as the partition (the kernel
//                    formats it a group at a time: target_format_*), then
//                    every directory and file of the running system copied
//                    into it (target_mkdir, target_write)
// At the next start the kernel finds the 0x83 partition with ext2 and runs
// from it, and changes are kept. The kernel lets this app write a disk only
// after disk_unlock, which refuses the system's disk and the one in memory.

#include "antem_libc/stdio.h"
#include "antem_libc/stdlib.h"
#include "antem_libc/string.h"
#include "antem_libc/unistd.h"
#include "antem_libc/fcntl.h"

int main_win = 0;

typedef unsigned char uint8_t;       // the library has uint32_t, not uint8_t

#define PART_START 2048              // the partition starts at 1 MB, as everyone does
#define CHUNK 128                    // sectors per raw transfer (64 KB)

enum { PAGE_WELCOME, PAGE_DISK, PAGE_WORK, PAGE_DONE, PAGE_ERROR };
static int page = PAGE_WELCOME;

static disks_info_t di;
static int cand[5], cand_count = 0;  // the disks one may install on
static char cand_label[5][80];
static const char* cand_items[5];
static int chosen = 0;
static int agree = 0;

static char error_text[160] = "";

// The work, a little at every frame so the window stays alive
enum { STEP_PREPARE, STEP_MBR, STEP_CORE, STEP_FORMAT, STEP_SCAN, STEP_COPY, STEP_CLOSE, STEP_CHECK, STEP_END };
static int step = STEP_PREPARE;
static int target = -1;              // the disk being installed
static uint32_t part_sectors = 0;    // the new partition
static uint32_t groups = 0, groups_done = 0;
static char status[96] = "";

// Everything to copy, found by walking the system's directories breadth
// first (so every directory comes before what it holds)
#define ENTRY_MAX 4096
#define PATH_LEN 160
static char entry_path[ENTRY_MAX][PATH_LEN];
static uint8_t entry_dir[ENTRY_MAX];
static uint32_t entry_size[ENTRY_MAX];
static int entry_count = 0, scanned = 0, copied_entries = 0;
static uint32_t total_kb = 0, copied_kb = 0;
static char names[512][128];
static uint8_t* file_buf = 0;
static uint32_t file_cap = 0;

static uint8_t buf[CHUNK * 512];
static uint8_t boot_code[440];
static uint8_t core[512 * 1024];
static int core_sectors = 0;

static void size_text(uint32_t sectors, char* out) {
    uint32_t mb = sectors / 2048;
    out[0] = '\0';
    if (mb < 10240) { itoa((int)mb, out, 10); strcat(out, " MB"); return; }
    uint32_t tenths = sectors / 209715;
    char n[12];
    itoa((int)(tenths / 10), out, 10);
    strcat(out, ".");
    itoa((int)(tenths % 10), n, 10);
    strcat(out, n);
    strcat(out, " GB");
}

static const char* type_name(int t) {
    switch (t) {
        case 0x07: return "NTFS/exFAT";
        case 0x0B: case 0x0C: return "FAT32";
        case 0x04: case 0x06: case 0x0E: return "FAT16";
        case 0x05: case 0x0F: case 0x85: return "tambahan";
        case 0x82: return "Linux swap";
        case 0x83: return "Linux";
        case 0x8E: return "Linux LVM";
        case 0x27: return "pemulihan Windows";
        case 0x17: case 0x1C: case 0x1B: return "tersembunyi";
        case 0xEE: return "GPT";
    }
    return "lainnya";
}

// The hard disks: every ATA or AHCI disk that is not the system's
static void find_disks(void) {
    disks_info(&di);
    cand_count = 0;
    for (int i = 0; i < di.disk_count && cand_count < 5; i++) {
        if (di.d[i].type != 2 && di.d[i].type != 3) continue;
        int has_root = di.d[i].root;
        for (int q = 0; q < di.part_count; q++)
            if (di.p[q].disk == i && di.p[q].root) has_root = 1;
        if (has_root) continue;
        char sz[24];
        size_text(di.d[i].sectors, sz);
        strcpy(cand_label[cand_count], di.d[i].model);
        strcat(cand_label[cand_count], "  (");
        strcat(cand_label[cand_count], sz);
        strcat(cand_label[cand_count], ")");
        cand_items[cand_count] = cand_label[cand_count];
        cand[cand_count++] = i;
    }
}

// Catat hasil setelah pemeriksaan diska supaya pengujian tidak bergantung
// pada perkiraan waktu penyalinan.
static void catat_pemasangan(const char *pesan) {
    asm volatile ("int $0x80" : : "a"(1), "b"((unsigned int)pesan) : "memory");
}

static int fail(const char* why) {
    catat_pemasangan("Pemasangan gagal");
    catat_pemasangan(why);
    strcpy(error_text, why);
    page = PAGE_ERROR;
    return 0;
}

// Reads a whole file into dst (at most max bytes): its size, -1 on error
static int read_file(const char* path, uint8_t* dst, int max) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) return -1;
    int n = 0, r;
    while (n < max && (r = read(fd, dst + n, max - n)) > 0) n += r;
    close(fd);
    return n;
}

// Everything that can be checked before writing anything
static int prepare(void) {
    part_sectors = di.d[target].sectors - PART_START;
    // The system's files must fit, with room to spare
    sys_info_t si;
    sys_info(&si);
    uint32_t used_mb = (si.fs_blocks - si.fs_free_blocks) / (1024 * 1024 / (si.fs_block_size ? si.fs_block_size : 1024));
    if (di.d[target].sectors <= PART_START || part_sectors / 2048 < used_mb + 64)
        return fail("Ruang diska tidak cukup untuk sistem.");
    // GRUB's two pieces
    if (read_file("/system/install/boot.img", boot_code, 440) != 440)
        return fail("Berkas /system/install/boot.img tidak ditemukan.");
    int n = read_file("/system/install/core.img", core, sizeof(core));
    if (n <= 0) return fail("Berkas /system/install/core.img tidak ditemukan.");
    core_sectors = (n + 511) / 512;
    if (core_sectors >= PART_START) return fail("Ruang sebelum partisi tidak cukup untuk GRUB.");
    if (disk_unlock(target) != 0) return fail("Kernel menolak akses tulis ke diska.");
    return 1;
}

static void put32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}

static int write_mbr(void) {
    for (int i = 0; i < 512; i++) buf[i] = 0;
    for (int i = 0; i < 440; i++) buf[i] = boot_code[i];
    put32(buf + 440, 0x544D0000u | (get_ticks() & 0xFFFF));    // disk signature
    uint8_t* e = buf + 446;                                    // partition 1
    e[0] = 0x80;                                               // bootable
    e[1] = 0xFE; e[2] = 0xFF; e[3] = 0xFF;                     // CHS: "use the LBA"
    e[4] = 0x83;                                               // Linux
    e[5] = 0xFE; e[6] = 0xFF; e[7] = 0xFF;
    put32(e + 8, PART_START);
    put32(e + 12, di.d[target].sectors - PART_START);
    buf[510] = 0x55; buf[511] = 0xAA;
    return disk_write_raw(target, 0, 1, buf) == 1;
}

static int write_core(void) {
    // The sectors of core.img, from sector 1 (the tail of the last one is zero)
    for (int s = 0; s < core_sectors; s += CHUNK) {
        int n = core_sectors - s < CHUNK ? core_sectors - s : CHUNK;
        if (disk_write_raw(target, 1 + s, n, core + s * 512) != n) return 0;
    }
    return 1;
}

// Formatting: a few groups per frame
static int format_some(void) {
    if (groups == 0) {
        int g = target_format_begin(target, PART_START, part_sectors);
        if (g <= 0) return fail("Kernel gagal menyiapkan sistem berkas.");
        groups = (uint32_t)g;
        groups_done = 0;
        return 1;
    }
    for (int k = 0; k < 16 && groups_done < groups; k++, groups_done++)
        if (target_format_group(groups_done) != 0) return fail("Gagal menulis sistem berkas.");
    if (groups_done == groups && target_format_end() != 0)
        return fail("Gagal menyelesaikan sistem berkas.");
    return 1;
}

static void join(char* out, const char* dir, const char* name) {
    strcpy(out, dir);
    if (strcmp(dir, "/") != 0) strcat(out, "/");
    strcat(out, name);
}

// The list of what to copy: one directory per call
static int scan_some(void) {
    const char* dir = (scanned == 0) ? "/" : entry_path[scanned - 1];
    if (scanned > 0 && entry_dir[scanned - 1] != 1) { scanned++; return 1; }
    int n = list_dir(dir, &names[0][0], 128, 512);
    if (n < 0) return fail("Gagal membaca direktori sistem.");
    for (int i = 0; i < n; i++) {
        if (strlen(dir) + strlen(names[i]) + 2 > PATH_LEN) return fail("Jalur berkas terlalu panjang.");
        if (entry_count >= ENTRY_MAX) return fail("Jumlah berkas melebihi kapasitas pemasang.");
        char* p = entry_path[entry_count];
        join(p, dir, names[i]);
        if (strcmp(p, "/lost+found") == 0) continue;     // the new volume has its own
        int type = 0;
        uint32_t size = 0;
        // file_lstat: a symbolic link (type 2) is copied as a link, never
        // followed (a link to a folder would copy it twice, or forever)
        if (file_lstat(p, &type, &size) != 0) return fail("Berkas sistem tidak dapat dibaca.");
        entry_dir[entry_count] = (uint8_t)type;
        entry_size[entry_count] = size;
        if (type == 0) total_kb += size / 1024 + 1;
        entry_count++;
    }
    scanned++;
    return 1;
}

// The copy: files and directories until about 1 MB per frame
static int copy_some(void) {
    uint32_t kb = 0;
    while (copied_entries < entry_count && kb < 1024) {
        const char* p = entry_path[copied_entries];
        if (entry_dir[copied_entries] == 1) {
            if (target_mkdir(p) != 1) return fail("Gagal membuat direktori pada diska.");
        } else if (entry_dir[copied_entries] == 2) {
            static char to[256];
            if (readlink(p, to, sizeof(to)) < 0) return fail("Gagal membaca tautan.");
            if (target_symlink(to, p) != 1) return fail("Gagal membuat tautan pada diska.");
        } else {
            uint32_t size = entry_size[copied_entries];
            if (size > file_cap) {
                if (file_buf) free(file_buf);
                file_cap = size + 65536;
                file_buf = (uint8_t*)malloc(file_cap);
                if (!file_buf) { file_cap = 0; return fail("Memori tidak cukup untuk menyalin berkas."); }
            }
            if (size && read_file(p, file_buf, (int)size) != (int)size) return fail("Gagal membaca berkas sistem.");
            if (target_write(p, file_buf, size) != 1) return fail("Gagal menulis berkas ke diska.");
            kb += size / 1024 + 1;
            copied_kb += size / 1024 + 1;
        }
        copied_entries++;
    }
    return 1;
}

// Everything reached the disk: the volume is closed (written back, cache
// flushed), then its superblock and the partition table are read back
static int check(void) {
    if (target_close() != 0) return fail("Diska tidak mengonfirmasi penulisan.");
    if (disk_flush(target) != 0) return fail("Diska tidak mengonfirmasi penulisan.");
    if (disk_read_raw(target, PART_START + 2, 2, buf) != 2) return fail("Diska tidak dapat dibaca kembali.");
    if ((buf[56] | (buf[57] << 8)) != 0xEF53) return fail("Sistem berkas pada diska tidak valid.");
    if (disk_read_raw(target, 0, 1, buf) != 1 || buf[510] != 0x55 || buf[511] != 0xAA)
        return fail("Tabel partisi baru belum tersimpan.");
    return 1;
}

static void work(void) {
    switch (step) {
        case STEP_PREPARE: strcpy(status, "Memeriksa diska...");
                           if (prepare()) step = STEP_MBR; break;
        case STEP_MBR:     strcpy(status, "Menulis tabel partisi...");
                           if (write_mbr()) step = STEP_CORE; else fail("Gagal menulis tabel partisi."); break;
        case STEP_CORE:    strcpy(status, "Menulis pemuat awal GRUB...");
                           if (write_core()) step = STEP_FORMAT; else fail("Gagal menulis pemuat awal."); break;
        case STEP_FORMAT:  strcpy(status, "Menyiapkan sistem berkas...");
                           if (format_some() && groups && groups_done == groups) step = STEP_SCAN; break;
        case STEP_SCAN:    strcpy(status, "Mendata berkas sistem...");
                           if (scan_some() && scanned > entry_count) step = STEP_COPY; break;
        case STEP_COPY:    strcpy(status, "Menyalin sistem...");
                           if (copy_some() && copied_entries >= entry_count) step = STEP_CHECK; break;
        case STEP_CHECK:   strcpy(status, "Memeriksa salinan...");
                           if (check()) {
                               step = STEP_END;
                               page = PAGE_DONE;
                               catat_pemasangan("Pemasangan terverifikasi");
                           }
                           break;
    }
}

void cmd_next(void)    { find_disks(); chosen = 0; agree = 0; page = PAGE_DISK; }
void cmd_back(void)    { page = PAGE_WELCOME; }
void cmd_quit(void)    { exit(0); }
void cmd_restart(void) { system_restart(); }

void cmd_install(void) {
    if (!agree || chosen < 0 || chosen >= cand_count) return;
    char q[200];
    strcpy(q, "Seluruh isi ");
    strcat(q, cand_label[chosen]);
    strcat(q, " akan dihapus permanen. Lanjutkan?");
    if (!konfirmasi_hapus_diska(q)) return;
    target = cand[chosen];
    step = STEP_PREPARE;
    groups = groups_done = 0;
    entry_count = scanned = copied_entries = 0;
    total_kb = copied_kb = 0;
    page = PAGE_WORK;
}

void main() {
    gui_set_window_size(500, 330);
    gui_set_window_min_size(500, 330);
    find_disks();

    while (1) {
        gui_poll_events();
        if (page == PAGE_WORK) work();

        gui_set_context(main_win);
        gui_clear();
        const char* tahapan[] = {"Persiapan", "Diska tujuan", "Penyalinan", "Selesai", "Terhenti"};
        gui_text_bold(ANCHOR_TL, 16, 10, "VIBRION OS   /   Pemasangan", 0xFF075B59);
        gui_text(ANCHOR_TR, 24, 10, tahapan[page], 0xFF365953);
        for (int i = 0; i < 4; ++i) {
            uint32_t warna = page == PAGE_ERROR ? 0xFFAA392B : i <= page ? 0xFF08746B : 0xFFD8E5E1;
            gui_panel(ANCHOR_TL, 16 + i * 115, 33, 111, 3, warna);
        }
        gui_panel(ANCHOR_FILL_H, 16, 249, 24, 1, 0xFFD8E5E1);

        if (page == PAGE_WELCOME) {
            gui_text_bold(ANCHOR_TL, 16, 60, "Siapkan diska kosong", 0xFF102E32);
            gui_text(ANCHOR_TL, 16, 88, "Sistem akan membuat satu partisi ext2, menyalin berkas,", 0xFF365953);
            gui_text(ANCHOR_TL, 16, 110, "dan memasang GRUB untuk memulai tanpa CD.", 0xFF365953);
            gui_panel(ANCHOR_TL, 16, 154, 4, 54, 0xFFC34230);
            gui_text_bold(ANCHOR_TL, 32, 158, "Semua data pada diska tujuan akan dihapus.", 0xFFA62D20);
            gui_text(ANCHOR_TL, 32, 182, "Cadangkan berkas penting sebelum melanjutkan.", 0xFF365953);
            gui_action_button(ANCHOR_BR, 16, 12, 100, 25, BUTTON_DEFAULT, 0xFF000000, "Lanjut", cmd_next);
            gui_action_button(ANCHOR_BR, 126, 12, 100, 25, 0xFFE8E8E8, 0xFF000000, "Batal", cmd_quit);
        } else if (page == PAGE_DISK) {
            gui_text(ANCHOR_TL, 16, 44, "Pilih diska tujuan pemasangan.", 0xFF000000);
            if (cand_count == 0) {
                gui_text(ANCHOR_TL, 16, 72, "Tidak ada diska tujuan selain diska sistem.", 0xFFB02020);
            } else {
                int sebelumnya = chosen;
                gui_listbox(ANCHOR_TL, 16, 66, 456, 70, 0, cand_items, cand_count, &chosen);
                // Persetujuan hanya berlaku untuk diska yang dipilih.
                if (chosen != sebelumnya) agree = 0;
                int d = cand[chosen < 0 ? 0 : chosen], y = 146, any = 0;
                for (int q = 0; q < di.part_count && y < 210; q++) {
                    if (di.p[q].disk != d) continue;
                    char line[96], sz[24], n[12];
                    strcpy(line, "Partisi ");
                    itoa(di.p[q].number, n, 10); strcat(line, n);
                    strcat(line, ": ");
                    strcat(line, type_name(di.p[q].type));
                    strcat(line, ", ");
                    size_text(di.p[q].sectors, sz); strcat(line, sz);
                    strcat(line, " - akan dihapus");
                    gui_text(ANCHOR_TL, 16, y, line, 0xFF4A5566);
                    y += 18;
                    any = 1;
                }
                if (!any) gui_text(ANCHOR_TL, 16, y, "Diska belum memiliki partisi.", 0xFF4A5566);
                gui_checkbox(ANCHOR_TL, 16, 224, "Hapus seluruh isi diska ini", &agree);
            }
            gui_enabled(agree && cand_count > 0);
            gui_action_button(ANCHOR_BR, 16, 12, 100, 25, 0xFFAD3529, 0xFFFFFFFF, "Pasang", cmd_install);
            gui_enabled(1);
            gui_action_button(ANCHOR_BR, 126, 12, 100, 25, 0xFFE8E8E8, 0xFF000000, "Kembali", cmd_back);
        } else if (page == PAGE_WORK) {
            gui_text(ANCHOR_TL, 16, 52, status, 0xFF000000);
            // The rainbow bar: formatting is the first quarter, the copy
            // (measured in KB) the rest
            int p = 0;
            if (step == STEP_FORMAT && groups) p = (int)(groups_done * 25 / groups);
            else if (step == STEP_SCAN) p = 25;
            else if (step == STEP_COPY) p = 25 + (int)((copied_kb / 16) * 75 / (total_kb / 16 ? total_kb / 16 : 1));
            else if (step >= STEP_CHECK) p = 100;
            if (p > 100) p = 100;
            char pct[8];
            itoa(p, pct, 10);
            strcat(pct, "%");
            gui_progress(16, 84, 456, 26, p, 100, pct);
            gui_text(ANCHOR_TL, 16, 124, "Jangan matikan komputer.", 0xFF4A5566);
        } else if (page == PAGE_DONE) {
            gui_progress(16, 52, 456, 26, 1, 1, "100%");
            gui_text_bold(ANCHOR_TL, 16, 96, "Pemasangan selesai", 0xFF1C7A2C);
            gui_text(ANCHOR_TL, 16, 120, "Lepaskan media instalasi dan mulai ulang komputer.", 0xFF000000);
            gui_text(ANCHOR_TL, 16, 138, "Komputer akan memakai sistem pada diska.", 0xFF000000);
            gui_action_button(ANCHOR_BR, 16, 12, 100, 25, BUTTON_DEFAULT, 0xFF000000, "Mulai ulang", cmd_restart);
            gui_action_button(ANCHOR_BR, 126, 12, 100, 25, 0xFFE8E8E8, 0xFF000000, "Tutup", cmd_quit);
        } else {
            gui_text_bold(ANCHOR_TL, 16, 52, "Pemasangan terhenti.", 0xFFB02020);
            gui_text(ANCHOR_TL, 16, 76, error_text, 0xFF000000);
            gui_action_button(ANCHOR_BR, 16, 12, 100, 25, BUTTON_DEFAULT, 0xFF000000, "Tutup", cmd_quit);
        }

        // While working, do not sleep: the next piece comes at once
        if (page == PAGE_WORK) gui_yield_timeout(1);
        else                   gui_yield();
    }
}
