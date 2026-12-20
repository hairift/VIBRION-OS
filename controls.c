// VIBRION OS - Controls test app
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

// Built by build_apps.sh (header_gui.bin), installed as /apps/controls.edxi.
//
// Shows check boxes, radio buttons and drop-down menus, and writes the state
// of all of them at the bottom: you see at once whether a click reached the
// right control. The "Position" menu sits low, to test the list that opens
// upwards; under the "Color" menu there is a button, to test that an open
// list takes the click. On the right a list box (double click or Enter to
// "open"), and at the top the "Kontrol aktif" box, which turns radios,
// menus and list off to test the disabled state. Below, four buttons open
// the dialogs (message, question, open, save); the bottom line shows the
// answer.

#include "antem_libc/stdio.h"
#include "antem_libc/stdlib.h"

int main_win = 0;

// The state of the controls: the app keeps it, the library changes it on clicks
static int sound = 1, network = 0, robot = 1;
static int size = 1;                         // 0 small, 1 medium, 2 large
static int color = 0, position = 2;
static int resets = 0;                       // how many times Reset was pressed
static int enabled = 1;                      // the "Kontrol aktif" box
static int city = 0;                         // the item chosen in the list
static int opened = -1;                      // the last item "opened" (double click)

static const char* cities[] = {
    "Amsterdam", "Athens", "Berlin", "Brussels", "Budapest", "Copenhagen", "Dublin",
    "Helsinki", "Lisbon", "London", "Madrid", "Oslo", "Paris", "Prague",
    "Rome", "Stockholm", "Tokyo", "Vienna", "Warsaw", "Washington"
};
#define N_CITIES 20

// The dialogs open from the buttons; the answer goes on the bottom line
static char answer[300] = "Coba dialog dengan tombol di atas.";
static char path[256] = "/";

static void say(const char* a, const char* b) {
    int k = 0;
    while (*a && k < 298) answer[k++] = *a++;
    while (b && *b && k < 298) answer[k++] = *b++;
    answer[k] = '\0';
}

void cmd_message(void) {
    gui_message("Pesan", "Contoh pesan panjang. Teks berpindah baris saat "
                "mencapai tepi jendela.\nBaris baru juga dapat ditentukan sendiri.");
    say("Pesan ditutup.", 0);
}
void cmd_question(void) {
    if (gui_ask("Pertanyaan", "Apakah Anda menyukai kontrol baru ini?")) say("Jawaban ya.", 0);
    else                                                       say("Jawaban tidak.", 0);
}
void cmd_open(void) {
    if (gui_file_open("Buka", path, sizeof(path))) say("Buka ", path);
    else                                           say("Batal membuka.", 0);
}
void cmd_save(void) {
    if (gui_file_save("Simpan", path, sizeof(path))) say("Simpan ", path);
    else                                           say("Batal menyimpan.", 0);
}

static const char* colors[]    = { "Laut", "Leopard", "Gelap", "Pelangi" };
static const char* positions[] = { "Atas", "Tengah", "Bawah", "Bebas" };
static const char* sizes[]     = { "kecil", "sedang", "besar" };

void cmd_reset(void) {
    sound = network = robot = 0;
    size = 0;
    color = position = 0;
    city = 0;
    opened = -1;
    resets++;
}

// Appends s to d (the caller guarantees the room)
static void append(char* d, const char* s) {
    while (*d) d++;
    while ((*d++ = *s++)) ;
}

void main() {
    gui_set_window_size(600, 410);
    gui_set_window_min_size(600, 410);

    while (1) {
        gui_poll_events();
        gui_set_context(main_win);
        gui_clear();

        // On the left the check boxes, independent of each other
        gui_text_bold(ANCHOR_TL, 16, 10, "Kotak centang", 0xFF000000);
        gui_checkbox(ANCHOR_TL, 16, 36, "Suara", &sound);
        gui_checkbox(ANCHOR_TL, 16, 60, "Jaringan", &network);
        gui_checkbox(ANCHOR_TL, 16, 84, "Robot", &robot);

        gui_checkbox(ANCHOR_TL, 16, 108, "Kontrol aktif", &enabled);

        // From here on, with "Kontrol aktif" off, everything is grey
        gui_enabled(enabled);

        // Below, a group of radio buttons: one at a time
        gui_text_bold(ANCHOR_TL, 16, 140, "Pilihan", 0xFF000000);
        gui_radio(ANCHOR_TL, 16, 166, "Kecil", &size, 0);
        gui_radio(ANCHOR_TL, 16, 190, "Sedang", &size, 1);
        gui_radio(ANCHOR_TL, 16, 214, "Besar", &size, 2);

        // On the right the drop-down menus
        gui_text_bold(ANCHOR_TL, 200, 10, "Menu tarik", 0xFF000000);
        gui_text(ANCHOR_TL, 200, 36, "Warna:", 0xFF4A5566);
        gui_dropdown(ANCHOR_TL, 200, 56, 190, colors, 4, &color);
        gui_enabled(1);                      // Reset is always enabled
        gui_action_button(ANCHOR_TL, 200, 100, 100, 25, BUTTON_DEFAULT, 0xFF000000,
                          "Atur ulang", cmd_reset);
        gui_enabled(enabled);
        gui_text(ANCHOR_TL, 200, 186, "Posisi:", 0xFF4A5566);
        gui_dropdown(ANCHOR_TL, 200, 206, 190, positions, 4, &position);

        // Further right the list: a click picks, a double click "opens"
        gui_text_bold(ANCHOR_TL, 410, 10, "Daftar", 0xFF000000);
        if (gui_listbox(ANCHOR_TL, 410, 36, 170, 210, 0, cities, N_CITIES, &city) == 2)
            opened = city;
        gui_enabled(1);

        // The dialogs
        gui_text_bold(ANCHOR_TL, 16, 250, "Dialog", 0xFF000000);
        gui_action_button(ANCHOR_TL, 16,  272, 110, 25, BUTTON_DEFAULT, 0xFF000000, "Pesan", cmd_message);
        gui_action_button(ANCHOR_TL, 136, 272, 110, 25, BUTTON_DEFAULT, 0xFF000000, "Pertanyaan", cmd_question);
        gui_action_button(ANCHOR_TL, 256, 272, 110, 25, BUTTON_DEFAULT, 0xFF000000, "Buka...", cmd_open);
        gui_action_button(ANCHOR_TL, 376, 272, 110, 25, BUTTON_DEFAULT, 0xFF000000, "Simpan...", cmd_save);

        // At the bottom the state of everything
        gui_text(ANCHOR_BL, 16, 50, answer, 0xFF1C4E9A);
        char line[160];
        line[0] = '\0';
        append(line, "Suara ");     append(line, sound ? "aktif" : "mati");
        append(line, ", jaringan "); append(line, network ? "aktif" : "mati");
        append(line, ", robot ");   append(line, robot ? "aktif" : "mati");
        append(line, ", daftar ");    append(line, cities[city]);
        if (opened >= 0) { append(line, " (dibuka "); append(line, cities[opened]); append(line, ")"); }
        gui_text(ANCHOR_BL, 16, 30, line, 0xFF000000);

        line[0] = '\0';
        append(line, "Ukuran ");        append(line, sizes[size]);
        append(line, ", warna ");     append(line, colors[color]);
        append(line, ", posisi ");  append(line, positions[position]);
        if (resets) {
            char n[12];
            itoa(resets, n, 10);
            append(line, " (diatur ulang "); append(line, n); append(line, ")");
        }
        gui_text(ANCHOR_BL, 16, 10, line, 0xFF000000);

        gui_yield();
    }
}
