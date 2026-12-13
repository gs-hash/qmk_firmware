// SPDX-License-Identifier: GPL-2.0-or-later
#include "../gs_hash/keymap.c"
#include "helios_rx_diag.h"
#include <stdio.h>

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    (void)keycode;
    // Both halves' number rows. Other keys keep the normal keymap.
    if (record->event.key.row % (MATRIX_ROWS / 2) != 0) {
        return true;
    }
    if (record->event.pressed) {
        // On master, only the framing IRQ count can advance during this copy.
        const helios_rx_diag_t d = helios_rx_diag;
        char report[240];
        snprintf(report, sizeof(report),
                 "id %02X expected %02X received %02X valid %u\n"
                 "attempts %lu ok %lu bad %lu missing %lu\n"
                 "rxbytes %lu timeouts %lu frameirqs %lu lastbyte %02X\n",
                 (unsigned)d.id, (unsigned)d.expected, (unsigned)d.received,
                 (unsigned)d.received_valid, (unsigned long)d.attempts,
                 (unsigned long)d.handshake_ok, (unsigned long)d.handshake_bad,
                 (unsigned long)d.handshake_missing, (unsigned long)d.rx_bytes,
                 (unsigned long)d.rx_timeouts, (unsigned long)d.frame_irqs,
                 (unsigned)d.last_byte);
        send_string(report);
    }
    return false;
}
