#include QMK_KEYBOARD_H
#include "ergohaven.h"
#include "qmk_settings.h"
#include "src/eh_pointing.h"
#include "src/eh_ruen.h"

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_ESC,    KC_1,         KC_2,         KC_3,         KC_4,          KC_5,     KC_6,    KC_7,           KC_8,         KC_9,         KC_0,            C(KC_Z),
        KC_TAB,    KC_Q,         LCA_T(KC_W),  MEH_T(KC_E),  C_S_T(KC_R),   KC_T,     KC_Y,    C_S_T(KC_U),    MEH_T(KC_I),  LCA_T(KC_O),  KC_P,            KC_LBRC,
        A(KC_ESC), LGUI_T(KC_A), LALT_T(KC_S), LCTL_T(KC_D), LSFT_T(KC_F),  KC_G,     KC_H,    RSFT_T(KC_J),   RCTL_T(KC_K), RALT_T(KC_L), RGUI_T(KC_SCLN), KC_QUOT,
        KC_LSFT,   KC_Z,         KC_X,         KC_C,         KC_V,          KC_B,     KC_N,    KC_M,           KC_COMM,      KC_DOT,       KC_RBRC,         XXXXXXX,
        C(KC_C),   C(KC_V),      LG_MOD,       MO(1),        LT(2, KC_SPC), MO(3),    KC_BTN1, LT(5, KC_BSPC), MO(4),        KC_ENT,       EH_SCR,          KC_BTN2,
                                                                            KC_MPLY,   XXXXXXX
    ),

    [1] = LAYOUT(
        LG_WORD, EH_PRINFO, XXXXXXX,    XXXXXXX, XXXXXXX, KC_F10,        C(KC_L), C(KC_A),    G(KC_LBRC), G(KC_RBRC), G(KC_LBRC), C(S(KC_Z)),
        CW_TOGG, G(KC_UP),  G(KC_DOWN), XXXXXXX, XXXXXXX, HYPR(KC_T),    XXXXXXX, C(KC_LBRC), KC_PGUP,    KC_PGDN,    C(KC_RBRC), KC_INS,
        KC_CAPS, KC_LGUI,   KC_LALT,    KC_LCTL, KC_LSFT, XXXXXXX,       XXXXXXX, KC_LEFT,    KC_UP,      KC_DOWN,    KC_RIGHT,   QK_MACRO_0,
        QK_LLCK, XXXXXXX,   XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX,       XXXXXXX, KC_HOME,    WRD_PRV,    WRD_NXT,    KC_END,     C(S(KC_F)),
        XXXXXXX, XXXXXXX,   _______,    _______, _______, _______,       _______, KC_DEL,     A(KC_SPC),  _______,    C(KC_F),    C(KC_G),
                                                          _______,       XXXXXXX
    ),

    [2] = LAYOUT(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    LG_TILD, LG_CIRC,  LG_HASH, LG_DLR, LG_AT,    KC_EXLM,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    LG_PERC, KC_P7,    KC_P8,   KC_P9,  LG_COLON, LG_LT,
        KC_NUM,  KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, KC_ENT,     KC_PPLS, KC_P4,    KC_P5,   KC_P6,  KC_PAST,  LG_GT,
        QK_LLCK, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_BSPC,    KC_PMNS, KC_P1,    KC_P2,   KC_P3,  KC_PSLS,  KC_PEQL,
        XXXXXXX, XXXXXXX, _______, XXXXXXX, _______, XXXXXXX,    _______, LG_COMMA, LG_DOT,  KC_P0,  KC_LPRN,  KC_RPRN,
                                                     _______,    XXXXXXX
    ),

    [3] = LAYOUT(
        XXXXXXX, XXXXXXX, LG_TG_MAC, LG_SYNC, CG_TOGG, XXXXXXX,    XXXXXXX, XXXXXXX,    XXXXXXX,    XXXXXXX,      XXXXXXX,    KC_F12,
        XXXXXXX, XXXXXXX, XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX,    LSA(KC_UP), LSA(KC_DOWN), XXXXXXX,    XXXXXXX,
        XXXXXXX, KC_LGUI, KC_LALT,   KC_LCTL, KC_LSFT, XXXXXXX,    XXXXXXX, C(KC_SLSH), A(KC_UP),   A(KC_DOWN),   XXXXXXX,    XXXXXXX,
        QK_LLCK, XXXXXXX, XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX,    XXXXXXX,    XXXXXXX,      C(KC_SLSH), XXXXXXX,
        KC_BTN4, KC_BTN3, _______,   XXXXXXX, XXXXXXX, _______,    _______, XXXXXXX,    XXXXXXX,    XXXXXXX,      XXXXXXX,    XXXXXXX,
                                                       _______,    XXXXXXX
    ),

    [4] = LAYOUT(
        LG_TILD, KC_BSLS, KC_LPRN,  KC_RPRN,  LG_SCLN, LG_GRAVE,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        LG_AT,   LG_LCBR, LG_DQUO,  LG_QUOTE, LG_RCBR, LG_PERC,     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        LG_HASH, LG_CIRC, KC_EQL,   KC_UNDS,  LG_DLR,  KC_PAST,     XXXXXXX, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, XXXXXXX,
        KC_EXLM, LG_LT,   LG_PIPE,  KC_MINS,  LG_GT,   LG_SLASH,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, QK_LLCK,
        LG_AMPR, KC_PLUS, LG_COLON, LG_COMMA, LG_DOT,  LG_QUES,     _______, XXXXXXX, _______, _______, LG_LBR,  LG_RBR,
                                                       _______,     XXXXXXX
    ),

    [5] = LAYOUT(
        TG(10),  _______, _______, _______, _______, _______,    _______, _______,       _______,      _______,        _______,    QK_BOOT,
        _______, _______, _______, _______, _______, _______,    _______, C(KC_LBRC),    LAG(KC_UP),   _______,        C(KC_RBRC), _______,
        _______, _______, _______, _______, _______, _______,    _______, LAG(KC_LEFT),  LAG(KC_ENT),  LAG(KC_RIGHT),  _______,    _______,
        _______, _______, _______, _______, _______, _______,    _______, LCAG(KC_LEFT), LAG(KC_DOWN), LCAG(KC_RIGHT), _______,    _______,
        _______, _______, _______, _______, _______, _______,    _______, _______,       _______,      _______,        _______,    _______,
                                                     _______,    XXXXXXX
    ),

    [6] = LAYOUT(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                                     XXXXXXX,    XXXXXXX
    ),

    [7] = LAYOUT(
        _______,  _______, _______, _______, _______, _______,    _______, _______, C(S(KC_Z)), C(S(KC_Y)), _______,  _______,
        _______,  _______, _______, _______, _______, _______,    C(KC_X), KC_BSPC, C(KC_Z),    C(KC_Y),    KC_DEL,   KC_INS,
        KC_CAPS,  KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______,    C(KC_C), KC_LEFT, KC_UP,      KC_DOWN,    KC_RIGHT, QK_MACRO_0,
        EH_RSRV1, _______, _______, _______, _______, _______,    C(KC_V), KC_HOME, WRD_PRV,    WRD_NXT,    KC_END,   C(KC_H),
        _______,  _______, _______, _______, _______, _______,    _______, C(KC_L), C(KC_A),    _______,    C(KC_F),  C(KC_G),
                                                      _______,    XXXXXXX
    ),

    [8] = LAYOUT(
        _______,  _______, _______, _______, _______, _______,    LG_TILD, LG_CIRC,  LG_HASH, LG_DLR, LG_AT,    KC_EXLM,
        _______,  _______, _______, _______, _______, _______,    LG_PERC, KC_P7,    KC_P8,   KC_P9,  LG_COLON, LG_LT,
        KC_NUM,   KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, _______,    KC_PPLS, KC_P4,    KC_P5,   KC_P6,  KC_PMNS,  LG_GT,
        EH_RSRV1, _______, _______, _______, _______, _______,    KC_PAST, KC_P1,    KC_P2,   KC_P3,  KC_PSLS,  KC_PEQL,
        _______,  _______, _______, _______, _______, _______,    _______, LG_COMMA, LG_DOT,  KC_P0,  KC_9,     KC_0,
                                                      _______,    XXXXXXX
    ),

    [9] = LAYOUT(
        _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______,
                                                     _______,    XXXXXXX
    ),

    [10] = LAYOUT(
        KC_ESC, KC_1,    KC_2,    KC_3,   KC_4,    KC_5,    KC_F1,  KC_F2,   KC_F3,  KC_F4,   KC_F5,   TG(10),
        KC_TAB, KC_CAPS, KC_Q,    KC_W,   KC_E,    KC_R,    KC_T,   KC_Y,    KC_U,   KC_I,    KC_O,    KC_P,
        KC_G,   KC_LSFT, KC_A,    KC_S,   KC_D,    KC_F,    KC_G,   KC_H,    KC_J,   KC_K,    KC_L,    KC_SCLN,
        MO(11), KC_LALT, KC_Z,    KC_X,   KC_C,    KC_V,    KC_B,   KC_N,    KC_M,   KC_COMM, KC_DOT,  KC_SLSH,
        KC_I,   KC_T,    KC_LCTL, KC_SPC, KC_LSFT, KC_H,    KC_ENT, KC_BSPC, KC_DEL, KC_LGUI, KC_PGUP, KC_PGDN,
                                                   _______,   XXXXXXX
    ),

    [11] = LAYOUT(
        _______, KC_6,    KC_7,    KC_8,    KC_9,    KC_0,       KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
        _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, KC_HOME, KC_F12,
        _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______,
                                                     _______,    XXXXXXX
    ),
};

const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = {ENCODER_CCW_CW(SGUI(KC_RIGHT), SGUI(KC_LEFT))},
    [1] = {ENCODER_CCW_CW(_______, _______)},
    [2] = {ENCODER_CCW_CW(_______, _______)},
    [3] = {ENCODER_CCW_CW(_______, _______)},
    [4] = {ENCODER_CCW_CW(KC_WH_D, KC_WH_U)},
    [5] = {ENCODER_CCW_CW(_______, _______)},
    [6] = {ENCODER_CCW_CW(XXXXXXX, XXXXXXX)},
    [7] = {ENCODER_CCW_CW(_______, _______)},
    [8] = {ENCODER_CCW_CW(_______, _______)},
    [9] = {ENCODER_CCW_CW(_______, _______)},
    [10] = {ENCODER_CCW_CW(_______, _______)},
    [11] = {ENCODER_CCW_CW(_______, _______)},
};

#define SS_LCA_TAP(key) SS_DOWN(X_LCTL) SS_DOWN(X_LALT) SS_TAP(key) SS_UP(X_LCTL) SS_UP(X_LALT)
#define SS_LCAG_TAP(key) SS_DOWN(X_LCTL) SS_DOWN(X_LGUI) SS_DOWN(X_LALT) SS_TAP(key) SS_UP(X_LCTL) SS_UP(X_LGUI) SS_UP(X_LALT)

static const char *const macros[] = {
    [0]  = SS_DOWN(X_LGUI) SS_DOWN(X_LCTL) SS_DOWN(X_LSFT) SS_TAP(X_4) SS_UP(X_LGUI) SS_UP(X_LCTL) SS_UP(X_LSFT),
    [10] = SS_LCAG_TAP(X_RIGHT),
    [11] = SS_LCAG_TAP(X_LEFT),
    [12] = SS_LCA_TAP(X_ENTER),
    [13] = SS_LCA_TAP(X_RIGHT),
    [14] = SS_LCA_TAP(X_LEFT),
    [15] = SS_LCA_TAP(X_UP),
    [16] = SS_LCA_TAP(X_DOWN),
};
// clang-format on

static const vial_tap_dance_entry_t tap_dances[] = {
    {.on_tap = KC_M, .on_double_tap = KC_RBRC, .custom_tapping_term = 200},
    {.on_tap = KC_TAB, .on_double_tap = S(KC_TAB), .custom_tapping_term = 200},
};

static const vial_combo_entry_t combos[] = {
    {.input = {C(KC_C), C(KC_V)}, .output = C(KC_X)},
};

// The owner keeps this entry off in Vial, so vial_arep_enabled is absent.
static const vial_alt_repeat_key_entry_t alt_repeat_keys[] = {
    {.keycode = C(KC_Z), .alt_keycode = C(S(KC_Z)), .options = vial_arep_option_bidirectional | vial_arep_option_ignore_mod_handedness},
};

// Only the values that differ from the firmware defaults. The ids are the qsid values of the Vial settings.
static const struct {
    uint16_t qsid;
    uint32_t value;
} settings[] = {
    {21, 1 << 8 | 1 << 9},  // Mac mode: swap Ctrl and GUI on both sides
    {30, 0},                // QMK auto mouse layer: off
    {101, 1},               // RuEn layout: Mac
    {120, 4},               // Trackball DPI: 1000
    {122, 32},              // Scroll sensitivity
    {124, 1 << 0 | 1 << 4}, // Invert vertical and horizontal scroll, sticky mode off
    {142, 0},               // Trackball auto layer: off
};

// A reset zeroes the user word of the EEPROM, and the last write puts this mark there. If the power fails during the
// writes, the next boot repeats them.
#define OWNER_LAYOUT_WRITTEN 1

// The values are written here and not in eeconfig_init_user: a DPI write needs the trackball sensor, which starts later.
void keyboard_post_init_user(void) {
    if (eeconfig_read_user() == OWNER_LAYOUT_WRITTEN) {
        return;
    }

    uint16_t offset = 0;
    for (uint8_t i = 0; i < ARRAY_SIZE(macros); ++i) {
        if (macros[i]) {
            uint16_t length = strlen(macros[i]);
            dynamic_keymap_macro_set_buffer(offset, length, (uint8_t *)macros[i]);
            offset += length;
        }
        // The reset has filled the buffer with zeros, so the terminator is already there.
        ++offset;
    }
    for (uint8_t i = 0; i < ARRAY_SIZE(tap_dances); ++i) {
        dynamic_keymap_set_tap_dance(i, &tap_dances[i]);
    }
    for (uint8_t i = 0; i < ARRAY_SIZE(combos); ++i) {
        dynamic_keymap_set_combo(i, &combos[i]);
    }
    for (uint8_t i = 0; i < ARRAY_SIZE(alt_repeat_keys); ++i) {
        dynamic_keymap_set_alt_repeat_key(i, &alt_repeat_keys[i]);
    }
    for (uint8_t i = 0; i < ARRAY_SIZE(settings); ++i) {
        qmk_settings_set(settings[i].qsid, &settings[i].value, sizeof(settings[i].value));
    }
    eeconfig_update_user(OWNER_LAYOUT_WRITTEN);

    // Vial has filled its RAM tables before the reset. Without a reload the combos stay dead until the next boot.
    vial_init();
}
