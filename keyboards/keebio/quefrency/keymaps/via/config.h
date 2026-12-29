// Copyright 2024 Danny Nguyen (@nooges)
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#if defined(KEYBOARD_keebio_quefrency_rev1)
    // Set 65% column (option 1) and Macro (option 2) on by default
    #define VIA_EEPROM_LAYOUT_OPTIONS_DEFAULT 0x60

#elif defined(KEYBOARD_keebio_quefrency_rev2)
    // Set 65% column (option 3) and Macro (option 4) on by default
    #define VIA_EEPROM_LAYOUT_OPTIONS_DEFAULT 0x00DE
    #define VIA_EEPROM_LAYOUT_OPTIONS_SIZE 2

#elif defined(KEYBOARD_keebio_quefrency_rev3)
    // Set 65% column (option 3) and Macro (option 4) on by default
    #define VIA_EEPROM_LAYOUT_OPTIONS_DEFAULT 0x00DE
    #define VIA_EEPROM_LAYOUT_OPTIONS_SIZE 2

#elif defined(KEYBOARD_keebio_quefrency_rev6) || defined(KEYBOARD_keebio_quefrency_rev7)
    #define VIA_EEPROM_LAYOUT_OPTIONS_SIZE 2

    // Per-key lighting layers and indicators for 101 LEDs take ~2.5 KB, so the default
    // 1 KB of emulated EEPROM is too small. 7 KB of flash backing gives 3.5 KB of EEPROM;
    // 4 KB doesn't fit in RAM, since wear leveling keeps a RAM copy of it all.
    #define WEAR_LEVELING_BACKING_SIZE 7168

    // Keep the lighting buffers in the G431's otherwise unused 6 KB SRAM2 bank
    #define VIA_PER_KEY_RAM_SECTION ".ram3_clear"

#endif
