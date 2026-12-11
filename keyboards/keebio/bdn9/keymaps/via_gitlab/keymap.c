#include QMK_KEYBOARD_H

enum layer_names {
  _MAIN,
  _FN1,
  _FN2,
  _FN3
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[_MAIN] = LAYOUT(
    KC_MUTE, QK_MACRO_0, QK_MACRO_1,
    QK_MACRO_2, QK_MACRO_3, QK_MACRO_4,
    QK_MACRO_5, QK_MACRO_6, QK_MACRO_7
),

[_FN1] = LAYOUT(
    QK_BOOT, BL_STEP, KC_STOP,
    _______, KC_HOME, RM_NEXT,
    KC_MPRV, KC_END , KC_MNXT
),

[_FN2] = LAYOUT(
    _______, _______, _______,
    _______, _______, _______,
    _______, _______, _______
),

[_FN3] = LAYOUT(
    _______, _______, _______,
    _______, _______, _______,
    _______, _______, _______
)

};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_MAIN] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_UP, KC_DOWN), ENCODER_CCW_CW(KC_PGUP, KC_PGDN) },
    [_FN1] = { ENCODER_CCW_CW(RM_HUED, RM_HUEU), ENCODER_CCW_CW(RM_SATD, RM_SATU), ENCODER_CCW_CW(RM_VALD, RM_VALU) },
    [_FN2] = { ENCODER_CCW_CW(RM_PREV, RM_NEXT), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [_FN3] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
};
#endif

// Default VIA macros: NUL-terminated, in VIA's macro buffer format. A {A,B,C} chord
// in VIA is every key down, then up in reverse.
static const char default_macros[] =
    SS_DOWN(X_LCTL) SS_DOWN(X_LSFT) SS_DOWN(X_TAB) SS_UP(X_TAB) SS_UP(X_LSFT) SS_UP(X_LCTL) "\0"
    SS_DOWN(X_LCTL) SS_DOWN(X_TAB) SS_UP(X_TAB) SS_UP(X_LCTL) "\0"
    ":eyes:\0"
    ":tada:\0"
    ":rocket:\0"
    ":white_check_mark:\0"
    ":pray:\0"
    ":thumbsup:";

// Per-key lighting: {hue, sat, val, transparent} per LED, for each lighting layer then
// each indicator overlay. LEDs 9 and 10 are underglow.
const uint8_t gitlab_lighting[VIA_PER_KEY_LAYERS + 4][RGB_MATRIX_LED_COUNT][4] = {
    // Layer 0
    {
        {  0, 255, 255, 0}, { 11, 255, 255, 0}, { 11, 255, 255, 0},
        { 11, 255, 255, 0}, { 11, 255, 255, 0}, { 11, 255, 255, 0},
        { 11, 255, 255, 0}, { 11, 255, 255, 0}, { 11, 255, 255, 0},
        { 11, 255, 255, 0}, { 11, 255, 255, 0},
    },
    // Layer 1
    {
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1},
    },
    // Layer 2
    {
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1},
    },
    // Layer 3
    {
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1},
    },
    // Caps Lock
    {
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        { 85, 255, 255, 0}, { 85, 255, 255, 0},
    },
    // Num Lock
    {
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1},
    },
    // Scroll Lock
    {
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1},
    },
    // Caps Word
    {
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1}, {  0, 255, 255, 1},
        {  0, 255, 255, 1}, {  0, 255, 255, 1},
    },
};

static void load_default_macros(void) {
    dynamic_keymap_macro_set_buffer(0, sizeof(default_macros), (uint8_t *)default_macros);
}

// Full EEPROM reset (fresh board or EE_CLR): QMK has already reset the RGB matrix,
// per-key lighting and VIA, leaving the macros empty
void eeconfig_init_user(void) {
    load_default_macros();
}

// New firmware build: VIA resets the keymap and clears the macros, but leaves the
// lighting as it was. Reset all of it so the board matches this keymap.
static bool via_reset = false;

void via_init_kb(void) {
    via_reset = !via_eeprom_is_valid();
}

void keyboard_post_init_user(void) {
    if (via_reset) {
        load_default_macros();
        eeconfig_update_rgb_matrix_default();
        rgb_matrix_mode_noeeprom(rgb_matrix_get_mode());
        eeconfig_init_via_per_key_rgb_datablock();
    }
}
