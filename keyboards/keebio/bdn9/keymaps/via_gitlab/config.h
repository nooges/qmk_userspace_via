// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// VIA layout options: Left Encoder on; Middle and Right Encoder off. VIA packs the
// first option into the highest bits.
#define VIA_EEPROM_LAYOUT_OPTIONS_DEFAULT 0b100

// Lighting from the GitLab VIA export
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_GRADIENT_UP_DOWN
#define RGB_MATRIX_DEFAULT_HUE 201
#define RGB_MATRIX_DEFAULT_SAT 247
#define RGB_MATRIX_DEFAULT_VAL 255
#define RGB_MATRIX_DEFAULT_SPD 63

// Per-key lighting defaults, defined in keymap.c
#define VIA_PER_KEY_DEFAULTS gitlab_lighting
