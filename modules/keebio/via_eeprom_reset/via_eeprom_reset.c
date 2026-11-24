// SPDX-License-Identifier: GPL-2.0-or-later
//
// VIA EEPROM Reset
//
// Handles VIA's id_eeprom_reset (0x0A) as a full EEPROM clear, the same as the
// EE_CLR / QK_CLEAR_EEPROM keycode: every eeconfig setting (RGB, keymap, macros,
// layout options, keyboard/user/module datablocks) goes back to firmware defaults.
//
// Stock QMK only handles id_eeprom_reset when VIA_EEPROM_ALLOW_RESET is defined,
// and even then only resets the VIA keymap, macros and layout options.
//
// The reply (the command echoed back) is sent first, then the keyboard clears
// EEPROM and reboots after VIA_EEPROM_RESET_DELAY_MS, so the host gets its
// acknowledgement before USB drops. The host should expect a disconnect and
// reconnect.

#include QMK_KEYBOARD_H

#ifdef VIA_ENABLE

#    include "via.h"
#    include "raw_hid.h"
#    include "eeconfig.h"

#    ifndef VIA_EEPROM_RESET_DELAY_MS
#        define VIA_EEPROM_RESET_DELAY_MS 100
#    endif

static bool     eeprom_reset_pending = false;
static uint16_t eeprom_reset_timer;

// Defined here rather than through via_custom_value_command_kb() because
// id_eeprom_reset is a top-level VIA command. A keyboard that also defines
// via_command_kb() will fail to link; merge the two by hand if that happens.
bool via_command_kb(uint8_t *data, uint8_t length) {
    if (data[0] != id_eeprom_reset) {
        return false;
    }

    raw_hid_send(data, length);
    eeprom_reset_pending = true;
    eeprom_reset_timer   = timer_read();
    return true;
}

void housekeeping_task_via_eeprom_reset(void) {
    if (!eeprom_reset_pending || timer_elapsed(eeprom_reset_timer) < VIA_EEPROM_RESET_DELAY_MS) {
        return;
    }
    eeprom_reset_pending = false;

#    ifdef NO_RESET
    eeconfig_init();
#    else
    eeconfig_disable();
    soft_reset_keyboard();
#    endif
}

#endif // VIA_ENABLE
