// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

#ifndef CONVERT_TO_HELIOS
#    error "Build this diagnostic with CONVERT_TO=helios"
#endif
#ifdef SPLIT_KEYBOARD
#    error "GP1 diagnostic must not use the split transport"
#endif

// Helios converter maps Pro Micro D2 to RP2040 GP1.
_Static_assert(D2 == 1U, "Unexpected Helios GP1 mapping");

enum diagnostic_keycodes { DIAG_NEXT = SAFE_RANGE, DIAG_READ };
enum diagnostic_mode { INPUT_MODE, LOW_MODE, HIGH_MODE };
static enum diagnostic_mode mode = INPUT_MODE;

// Same matrix wiring on either Sofle Choc half; no handedness or split code.
// Any top-row key changes mode. Every other key only reports the current state.
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = {
        {DIAG_NEXT, DIAG_NEXT, DIAG_NEXT, DIAG_NEXT, DIAG_NEXT, DIAG_NEXT},
        {DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ},
        {DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ},
        {DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ},
        {DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ, DIAG_READ}
    }
};

void keyboard_pre_init_user(void) {
    // High impedance at startup; no internal pull-up or pull-down.
    gpio_set_pin_input(D2);
}

static void apply_mode(void) {
    // Release before changing the output latch to avoid switching glitches.
    gpio_set_pin_input(D2);
    if (mode != INPUT_MODE) {
        gpio_write_pin(D2, mode == HIGH_MODE);
        gpio_set_pin_output(D2);
    }
}

static void report_state(void) {
    // Sample before USB typing so the reported value belongs to this keypress.
    const bool level = gpio_read_pin(D2);
    send_string("GP1 ");
    switch (mode) {
        case INPUT_MODE: send_string("INPUT"); break;
        case LOW_MODE: send_string("LOW"); break;
        case HIGH_MODE: send_string("HIGH"); break;
    }
    send_string(level ? " READ 1\n" : " READ 0\n");
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode != DIAG_NEXT && keycode != DIAG_READ) {
        return false;
    }
    if (record->event.pressed) {
        if (keycode == DIAG_NEXT) {
            mode = (mode + 1) % 3;
            apply_mode();
            wait_us(10);
        }
        report_state();
    }
    return false;
}
