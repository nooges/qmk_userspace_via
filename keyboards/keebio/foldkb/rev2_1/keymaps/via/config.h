// Copyright 2026 Keebio (@keebio)
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// Rev. 2.1 enables 6 effects beyond VIA's built-in list, so Direct comes after all 49.
// The VIA definition's effect dropdown must match.
#define VIA_PER_KEY_EFFECT_ID 51

// Per-key lighting layers and indicators for 89 LEDs take ~2.2 KB, so the default 1 KB
// of emulated EEPROM is too small. 7 KB of flash backing gives 3.5 KB of EEPROM;
// 4 KB would leave almost no free RAM, since wear leveling keeps a RAM copy of it all.
#define WEAR_LEVELING_BACKING_SIZE 7168

// Keep the lighting buffers in the G431's otherwise unused 6 KB SRAM2 bank
#define VIA_PER_KEY_RAM_SECTION ".ram3_clear"
