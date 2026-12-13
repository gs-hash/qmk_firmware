// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <stdint.h>
typedef struct {
    uint32_t attempts, handshake_ok, handshake_bad, handshake_missing;
    uint32_t rx_bytes, rx_timeouts, frame_irqs;
    uint8_t id, expected, received, received_valid, last_byte;
} helios_rx_diag_t;
extern volatile helios_rx_diag_t helios_rx_diag;
