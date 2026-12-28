/**
 * Copyright 2021 Charly Delay <charly@codesink.dev> (@0xcharly)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include QMK_KEYBOARD_H

#include "layout.h"
#ifdef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE
#    include "timer.h"
#endif // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE


#ifndef COMMUNITY_MODULE_PALETTEFX_ENABLE
#define LUMINO XXXXXXX
#endif

enum custom_keycodes {
  ARROW = SAFE_RANGE,    // -> =>
  SWIME,   // switch ime
  CLOSAPP, // close app, alt-f4/gui-q according to OS
  APPPREV, // swap forground app to previous
  APPNEXT, // swap forground app to next
  RGBHRND, // random select effect

  // dummy tap keycodes for NAV_A..NAV_F mod-taps (tap: ctrl/gui-<key>).
  // Kept distinct from KC_A/... so NAV_x != HRM_x and the NAV keys don't
  // inherit the home-row-mod per-key settings. Only the low byte survives in
  // a mod-tap, so the tap action must always be handled in process_record_user.
  CA,
  CS,
  CD,
  CF,

  /*
     vim navigation
     the LBRC/RBRC keys must be both defined and in same order
   */
  LBRC_a,
  LBRC_b,
  LBRC_c,
  LBRC_d,
  LBRC_e,
  LBRC_f,
  LBRC_g,
  LBRC_h,
  LBRC_i,
  LBRC_j,
  LBRC_k,
  LBRC_l,
  LBRC_m,
  LBRC_n,
  LBRC_o,
  LBRC_p,
  LBRC_q,
  LBRC_r,
  LBRC_s,
  LBRC_t,
  LBRC_u,
  LBRC_v,
  LBRC_w,
  LBRC_x,
  LBRC_y,
  LBRC_z,

  LBRC_A,
  LBRC_B,
  LBRC_C,
  LBRC_D,
  LBRC_E,
  LBRC_F,
  LBRC_G,
  LBRC_H,
  LBRC_I,
  LBRC_J,
  LBRC_K,
  LBRC_L,
  LBRC_M,
  LBRC_N,
  LBRC_O,
  LBRC_P,
  LBRC_Q,
  LBRC_R,
  LBRC_S,
  LBRC_T,
  LBRC_U,
  LBRC_V,
  LBRC_W,
  LBRC_X,
  LBRC_Y,
  LBRC_Z,

  RBRC_a,
  RBRC_b,
  RBRC_c,
  RBRC_d,
  RBRC_e,
  RBRC_f,
  RBRC_g,
  RBRC_h,
  RBRC_i,
  RBRC_j,
  RBRC_k,
  RBRC_l,
  RBRC_m,
  RBRC_n,
  RBRC_o,
  RBRC_p,
  RBRC_q,
  RBRC_r,
  RBRC_s,
  RBRC_t,
  RBRC_u,
  RBRC_v,
  RBRC_w,
  RBRC_x,
  RBRC_y,
  RBRC_z,

  RBRC_A,
  RBRC_B,
  RBRC_C,
  RBRC_D,
  RBRC_E,
  RBRC_F,
  RBRC_G,
  RBRC_H,
  RBRC_I,
  RBRC_J,
  RBRC_K,
  RBRC_L,
  RBRC_M,
  RBRC_N,
  RBRC_O,
  RBRC_P,
  RBRC_Q,
  RBRC_R,
  RBRC_S,
  RBRC_T,
  RBRC_U,
  RBRC_V,
  RBRC_W,
  RBRC_X,
  RBRC_Y,
  RBRC_Z,

  UPDIR, // input ../ per press
  KEYSTR_MIN = UPDIR,
  TMUXESC,  // c-a esc: copy mode
  TMUXPAST, // c-a ]  : paste in tmux

  KEYSTR_MAX = TMUXPAST,
};

_Static_assert(LBRC_A - LBRC_a == 26 && RBRC_a - LBRC_a == 52 &&
               RBRC_A - LBRC_a == 78 && RBRC_Z - LBRC_a == 103,
               "LBRC/RBRC keycodes must be contiguous: [a-z, [A-Z, ]a-z, ]A-Z");

struct keystring_t {
    const char *str;
};

enum {
    QWERTY = 0,
    SYM,
    NAV,
    EXT,
    FN,
    LDIR,
    RDIR,
};

enum keycode_aliases {
    HRM_A   = LGUI_T(KC_A),
    HRM_S   = LALT_T(KC_S),
    HRM_D   = LCTL_T(KC_D),
    // HRM_F   = LSFT_T(KC_F),

    HRM_G    = LT(EXT, KC_G),

    HRM_J    = RSFT_T(KC_J),
    HRM_K    = RCTL_T(KC_K),
    HRM_L    = LALT_T(KC_L),
    HRM_SCLN = RGUI_T(KC_SCLN),

    HRM_DOT  = LT(LDIR, KC_DOT),
    HRM_X    = LT(RDIR, KC_X),

    HRM_ENT  = LT(NAV, KC_ENT),
    HRM_BSPC = LT(SYM, KC_BSPC),

    OSM_SFT  = OSM(MOD_LSFT),

    NAV_A = LGUI_T(CA),
    NAV_S = LALT_T(CS),
    NAV_D = LCTL_T(CD),
    NAV_F = LSFT_T(CF),
};


/** \brief Automatically enable sniping-mode on the pointer layer. */
// #define CHARYBDIS_AUTO_SNIPING_ON_LAYER LAYER_POINTER

#ifdef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE
static uint16_t auto_pointer_layer_timer = 0;

#    ifndef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS
#        define CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS 1000
#    endif // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS

#    ifndef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD
#        define CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD 8
#    endif // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD
#endif     // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE

#ifndef POINTING_DEVICE_ENABLE
#    define DRGSCRL KC_NO
#    define DPI_MOD KC_NO
#    define S_D_MOD KC_NO
#    define SNIPING KC_NO
#endif // !POINTING_DEVICE_ENABLE

static bool isMacOS = false;
#if defined(COMMUNITY_MODULE_SELECT_WORD_ENABLE) && defined(SELECT_WORD_OS_DYNAMIC)
bool select_word_host_is_mac(void) {
    return isMacOS;
}
#endif /* defined(COMMUNITY_MODULE_SELECT_WORD_ENABLE) && defined(SELECT_WORD_OS_DYNAMIC) */
#ifdef OS_DETECTION_ENABLE
bool process_detected_host_os_user(os_variant_t os) {
    isMacOS = (os == OS_MACOS || os == OS_IOS);
    return true;
}
#endif /* OS_DETECTION_ENABLE */

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [QWERTY] = LAYOUT_LR(
            KC_ESC,  KC_1,  KC_2,  KC_3,    KC_4,    KC_5,
            KC_TAB,  KC_Q,  KC_W,  KC_E,    KC_R,    KC_T,
            KC_UNDS, HRM_A, HRM_S, HRM_D,   KC_F,    HRM_G,
            SWIME,   KC_Z,  HRM_X, KC_C,    KC_V,    KC_B,
                                   OSM_SFT, HRM_ENT, QK_REP,
                                            MS_BTN2, MS_BTN1,

                        KC_6,     KC_7,  KC_8,     KC_9,    KC_0,     KC_EQL,
                        KC_Y,     KC_U,  KC_I,     KC_O,    KC_P,     KC_MINS,
                        KC_H,     HRM_J, HRM_K,    HRM_L,   HRM_SCLN, KC_QUOT,
                        KC_N,     KC_M,  KC_COMM,  HRM_DOT, KC_SLSH,  KC_BSLS,
                        HRM_BSPC, KC_SPC,
                        QK_AREP
    ),

      /* getreuer's symbol layer
       \ ' < > - |
       X ! * / = &
       X ~ + [ ] %
                 X

              ^ { } $ X -
              # ( ) ; " X
              @ : , . ' \
              X
    [SYM] = LAYOUT_LR(
            _______,  _______, _______, _______, _______, _______,
            UPDIR,    KC_GRV , KC_LABK, KC_RABK, KC_MINS, KC_PIPE,
            TMUXESC,  KC_EXLM, KC_ASTR, KC_SLSH, KC_EQL,  KC_AMPR,
            TMUXPAST, KC_TILD, KC_PLUS, KC_LBRC, KC_RBRC, KC_PERC,
                                        XXXXXXX,  _______, _______,
                                                 XXXXXXX, XXXXXXX,

                     _______, _______,  _______, _______, _______, _______,
                     KC_CIRC, KC_LCBR,  KC_RCBR, KC_DLR,  ARROW  , KC_MINS,
                     KC_HASH, KC_LPRN,  KC_RPRN, KC_SCLN, KC_DQUO, UPDIR,
                     KC_AT,   KC_COLN,  KC_COMM, KC_DOT,  KC_QUOT, KC_BSLS,
                     _______, _______,
                     XXXXXXX
    ),
    */

    // left-hand side SYM layer
    [SYM] = LAYOUT_LR(
            _______, _______,  _______, _______, _______, _______,
            KC_GRV,  ARROW,    KC_CIRC, KC_LCBR, KC_RCBR, KC_DLR,
            KC_TILD, TMUXESC,  KC_ASTR, KC_LPRN, KC_RPRN, KC_HASH,
            CW_TOGG, TMUXPAST, UPDIR,   KC_LBRC, KC_RBRC, KC_PERC,
                                        KC_SPC,  KC_ENT,  _______,
                                                 _______, _______,

                     _______, _______, _______, _______, _______, _______,
                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                     XXXXXXX, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI, _______,
                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                     KC_BSPC, KC_SPC,
                     _______
            ),

    // shortcuts that can be done with one-hand
    // navigation layer
    [NAV] = LAYOUT_LR(
            _______, _______, _______, _______, _______, _______,
            XXXXXXX, C(KC_Q), C(KC_W), C(KC_E), C(KC_R), C(KC_T),
            CLOSAPP, NAV_A,   NAV_S,   NAV_D,   NAV_F,   C(KC_G),
            XXXXXXX, C(KC_Z), C(KC_X), C(KC_C), C(KC_V), C(KC_B),
                                       XXXXXXX, KC_ENT,  _______,
                                                _______, _______,

                     SELWBAK,   SELLINE, SELLUP,  SELWORD, XXXXXXX, QK_LLCK,
                     KC_HOME,   KC_PGDN, KC_PGUP, KC_END,  KC_INS,  KC_BRK,
                     KC_LEFT,   KC_DOWN, KC_UP,   KC_RGHT, KC_BSPC, KC_PSCR,
                     G(KC_TAB), APPPREV, APPNEXT, KC_APP,  KC_DEL,  KC_SCRL,
                     MO(FN),    KC_SPC,
                     _______
     ),

    [FN] = LAYOUT_LR(
            QK_LLCK, KC_MPLY, KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT,
            QK_BOOT, KC_F12,  KC_F9,   KC_F8,   KC_F7,   DB_TOGG,
            QK_RBT,  KC_F11,  KC_F6,   KC_F5,   KC_F4,   LUMINO,
            XXXXXXX, KC_F10,  KC_F3,   KC_F2,   KC_F1,   RGBHRND,
                                       XXXXXXX, KC_ENT,  _______,
                                                _______, _______,

                     _______, _______, _______, _______, _______, _______,
                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                     XXXXXXX, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI, _______,
                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                     KC_BSPC, KC_SPC,
                     _______
            ),

    [EXT] = LAYOUT_LR(
            _______, _______, _______, _______, _______, _______,
            _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
            _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,
            _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                       XXXXXXX, XXXXXXX, _______,
                                                _______, _______,

                     XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, XXXXXXX, QK_LLCK,
                     XXXXXXX, DRG_TOG,  SNP_TOG, XXXXXXX, XXXXXXX, XXXXXXX,
                     XXXXXXX, DPI_RMOD, DPI_MOD, XXXXXXX, XXXXXXX, XXXXXXX,
                     XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                     KC_BSPC, KC_SPC,
                     _______
            ),

    [LDIR] = LAYOUT_LR(
            _______, _______, _______, _______, _______, _______,
            _______, RBRC_q,  RBRC_w,  RBRC_e,  RBRC_r,  RBRC_t,
            _______, RBRC_a,  RBRC_s,  RBRC_d,  RBRC_f,  RBRC_g,
            _______, RBRC_z,  RBRC_x,  RBRC_c,  RBRC_v,  RBRC_b,
                                       XXXXXXX, XXXXXXX, _______,
                                                _______, _______,

                     _______, _______, _______, _______, _______, _______,
                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                     XXXXXXX, KC_LSFT, KC_LCTL, XXXXXXX, XXXXXXX, _______,
                     XXXXXXX, XXXXXXX,
                     _______
            ),

    [RDIR] = LAYOUT_LR(
            _______, _______, _______, _______, _______, _______,
            _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
            _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
            _______, XXXXXXX, XXXXXXX, KC_LCTL, KC_LSFT, XXXXXXX,
                                       XXXXXXX, XXXXXXX, _______,
                                                _______, _______,

                     _______, _______, _______, _______, _______, _______,
                     RBRC_y,  RBRC_u,  RBRC_i,  RBRC_o,  RBRC_p,  _______,
                     RBRC_h,  RBRC_j,  RBRC_k,  RBRC_l,  XXXXXXX, _______,
                     RBRC_n,  RBRC_m,  XXXXXXX, XXXXXXX, XXXXXXX, _______,
                     XXXXXXX, XXXXXXX,
                     _______
            ),
};
// clang-format on

#ifdef POINTING_DEVICE_ENABLE
#    ifdef CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE
report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    if (abs(mouse_report.x) > CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD || abs(mouse_report.y) > CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_THRESHOLD) {
        if (auto_pointer_layer_timer == 0) {
            layer_on(LAYER_POINTER);
#        ifdef RGB_MATRIX_ENABLE
            rgb_matrix_mode_noeeprom(RGB_MATRIX_NONE);
            rgb_matrix_sethsv_noeeprom(HSV_GREEN);
#        endif // RGB_MATRIX_ENABLE
        }
        auto_pointer_layer_timer = timer_read();
    }
    return mouse_report;
}

void matrix_scan_user(void) {
    if (auto_pointer_layer_timer != 0 && TIMER_DIFF_16(timer_read(), auto_pointer_layer_timer) >= CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_TIMEOUT_MS) {
        auto_pointer_layer_timer = 0;
        layer_off(LAYER_POINTER);
#        ifdef RGB_MATRIX_ENABLE
        rgb_matrix_mode_noeeprom(RGB_MATRIX_DEFAULT_MODE);
#        endif // RGB_MATRIX_ENABLE
    }
}
#    endif // CHARYBDIS_AUTO_POINTER_LAYER_TRIGGER_ENABLE

#    ifdef CHARYBDIS_AUTO_SNIPING_ON_LAYER
layer_state_t layer_state_set_user(layer_state_t state) {
    charybdis_set_pointer_sniping_enabled(layer_state_cmp(state, CHARYBDIS_AUTO_SNIPING_ON_LAYER));
    retun state;
}
#    endif // CHARYBDIS_AUTO_SNIPING_ON_LAYER
#endif     // POINTING_DEVICE_ENABLE

#ifdef RGB_MATRIX_ENABLE
// Forward-declare this helper function since it is defined in rgb_matrix.c.
void rgb_matrix_update_pwm_buffers(void);
#endif

#if defined(COMBO_ENABLE)
const uint16_t PROGMEM combo_cv[] = {KC_C, KC_V, COMBO_END};
const uint16_t PROGMEM combo_hj[] = {KC_H, HRM_J, COMBO_END};
const uint16_t PROGMEM combo_m_comm[] = {KC_M, KC_COMM, COMBO_END};

combo_t key_combos[] = {
    COMBO(combo_cv, CW_TOGG),
    COMBO(combo_m_comm, SWIME),
};
#endif /* COMBO_ENABLE */

#ifdef TAPPING_TERM_PER_KEY
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // case HRM_F:
        case HRM_J:
            return TAPPING_TERM - 70; // 180ms
    }
    return TAPPING_TERM; /* 250ms */
}
#endif /* TAPPING_TERM_PER_KEY */

#ifdef PERMISSIVE_HOLD_PER_KEY
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // disable permissive hold for gui on windows
        // ; is frequently used in vim as leader key
        case HRM_A: case HRM_SCLN:
            return isMacOS;
        // disable permissive hold for alt
        case HRM_S: case HRM_L:
            return false;
    }
    return true;
}
#endif /* PERMISSIVE_HOLD_PER_KEY */

#ifdef HOLD_ON_OTHER_KEY_PRESS_PER_KEY
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case HRM_ENT:
        case HRM_BSPC:
            return true;
    }
    return false;
}
#endif

#ifdef QUICK_TAP_TERM_PER_KEY
uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t* record) {
  // If you quickly hold a tap-hold key after tapping it, the tap action is
  // repeated. Key repeating is useful e.g. for Vim navigation keys, but can
  // lead to missed triggers in fast typing. Here, returning 0 means we
  // instead want to "force hold" and disable key repeating.
  switch (keycode) {
    case HRM_J:
    case HRM_K:
    case HRM_L:
    case HRM_DOT:
    case HRM_ENT:
    case HRM_BSPC:
      return QUICK_TAP_TERM;  // Enable key repeating.
  }
  return 0;
}
#endif /* QUICK_TAP_TERM_PER_KEY */

#ifdef COMMUNITY_MODULE_PALETTEFX_ENABLE
static uint8_t myrand(void) {
  static uint16_t state = 1;
#ifdef __CHIBIOS__  // Use high-res timer on ChibiOS.
  state += (uint16_t)chVTGetSystemTimeX();
#else
  state += timer_read();
#endif
  state *= UINT16_C(36563);
  return state >> 8;
}

static void lighting_set_palette(uint8_t palette) {
  if (lumino_get_value() == 0) {
    lumino_cycle_3_state();
  }
  rgb_matrix_enable_noeeprom();
  rgb_matrix_sethsv_noeeprom(
      RGB_MATRIX_HUE_STEP * palette, 255, rgb_matrix_get_val());
}

static void lighting_preset(uint8_t effect, uint8_t palette) {
  lighting_set_palette(palette);
  rgb_matrix_mode_noeeprom(effect);
  rgb_matrix_set_speed_noeeprom(80);
}
#endif /* COMMUNITY_MODULE_PALETTEFX_ENABLE */

#ifdef COMMUNITY_MODULE_NAVIGATOR_TRACKBALL_ENABLE
extern bool set_scrolling;
extern bool scroll_vertical_only;

void keyboard_post_init_user(void) {
#ifdef COMMUNITY_MODULE_PALETTEFX_ENABLE
  lighting_preset(RGB_MATRIX_COMMUNITY_MODULE_PALETTEFX_FLOW + (myrand() % 4),
          myrand());
#endif
  scroll_vertical_only = true;
}
#endif

#ifdef CHORDAL_HOLD
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM =
  LAYOUT_LR(
        'L'    , 'L'    , 'L'    , 'L'    , 'L'    , 'L'    ,
        'L'    , 'L'    , 'L'    , 'L'    , 'L'    , 'L'    ,
        'L'    , 'L'    , 'L'    , 'L'    , 'L'    , 'L'    ,
        'L'    , 'L'    , 'L'    , 'L'    , 'L'    , 'L'    ,
                                   '*'    , '*'    , '*'    ,
                                            '*'    , '*'    ,

                 'R'    , 'R'    , 'R'    , 'R'    , 'R'    , 'R'    ,
                 'R'    , 'R'    , 'R'    , 'R'    , 'R'    , 'R'    ,
                 'R'    , 'R'    , 'R'    , 'R'    , 'R'    , 'R'    ,
                 'R'    , 'R'    , 'R'    , 'R'    , 'R'    , 'R'    ,
                 '*'    , '*',
                 '*'
);

bool get_chordal_hold(
        uint16_t tap_hold_keycode, keyrecord_t* tap_hold_record,
        uint16_t other_keycode, keyrecord_t* other_record) {
    switch (tap_hold_keycode) {
        case HRM_DOT:
            switch (other_keycode) {
                case KC_M: case KC_COMM:
                    return true;
            }
            break;
        case HRM_X:
            switch (other_keycode) {
                case KC_C: case KC_V:
                    return true;
            }
            break;
    /*
        case HRM_A:
            switch (other_keycode) {
                // gui+E: explorer/gui+R: run
                case KC_E:
                case KC_R:
                    return true;
            }
            break;
    */
    }
    return get_chordal_hold_default(tap_hold_record, other_record);
}
#endif  // CHORDAL_HOLD

#ifdef FLOW_TAP_TERM
static bool is_typing(uint16_t keycode) {
  switch (get_tap_keycode(keycode)) {
      case KC_A ... KC_Z:
      case KC_COMM:
      case KC_DOT:
      case KC_SCLN:
      case KC_SLSH:
      case KC_QUOT:
      case SWIME:
      case KC_BSLS:
      case KC_MINS:
      case KC_UNDS: // XXX: get_tap_keycode(HRM_UNDS) returns KC_MINS
      // thumb
      case KC_SPC:
      // case KC_BSPC:
          return true;
  }
  return false;
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t* record,
                           uint16_t prev_keycode) {
    const uint8_t all_mods = (get_mods() | get_weak_mods());
    if (is_typing(prev_keycode) &&
            (all_mods & MOD_MASK_CAG) == 0) {
        // determine FLOW_TAP_TERM per key
        switch (keycode) {
            /*
             * XXX: tried investigating proper FLOW_TAP_TERM with qmk module dave-thompson/lumberjack
             *      the most suitable value for me should be around 60ms
            case HRM_D: case HRM_K:         // ctrl
               return FLOW_TAP_TERM - 40;   // 60ms
            */

            // LT(LDIR/RDIR)
            case HRM_DOT:
            case HRM_X:
            // LT(EXT)
            case HRM_G:
                 return FLOW_TAP_TERM;

            // GUI
            case HRM_A:
            case HRM_SCLN:
                 if (isMacOS)
                     return FLOW_TAP_TERM;
                return FLOW_TAP_TERM + 50;
            // ALT
            case HRM_S:
            case HRM_L:
                return FLOW_TAP_TERM + 50;
        }
    }
    return 0;
}
#endif /* FLOW_TAP_TERM */

#if defined(REPEAT_KEY_ENABLE)
bool remember_last_key_user(uint16_t keycode, keyrecord_t* record,
                            uint8_t* remembered_mods) {

    // Unpack tapping keycode for tap-hold keys.
    keycode = get_tap_keycode(keycode);

    // Forget Shift on most letters when Shift or AltGr are the only mods. Some
    // letters are excluded, e.g. for "NN" and "ZZ" in Vim.
    // NN, SS, ZZ are excluded
    switch (keycode) {
        case KC_A ... KC_M:
        case KC_O ...KC_Y:
        if ((*remembered_mods & ~(MOD_MASK_SHIFT | MOD_BIT(KC_RALT))) == 0) {
            *remembered_mods &= ~MOD_MASK_SHIFT;
        }
        break;

      case LBRC_a ... RBRC_Z:
      case KEYSTR_MIN ... KEYSTR_MAX: // forget all mods
        *remembered_mods = 0;
        break;
    }

    return true;
}

#ifndef NO_ALT_REPEAT_KEY
uint16_t get_alt_repeat_key_keycode_user(uint16_t keycode, uint8_t mods) {
    if (keycode == KC_TAB) {
        // ctrl+tab <=> ctrl+shift+tab
        if ((mods & ~MOD_MASK_CS) == 0 && (mods & MOD_MASK_CTRL)) {
            if (mods & MOD_MASK_SHIFT)
                return C(KC_TAB);
            return C(S(KC_TAB));
        }
    }
    switch (keycode) {
        /* reverse vim navigation: [x <=> ]x (LBRC_* and RBRC_* are 52 apart) */
        case LBRC_a ... RBRC_Z:
            return (keycode < RBRC_a) ? keycode + (RBRC_a - LBRC_a)
                                      : keycode - (RBRC_a - LBRC_a);
    }
    return KC_TRNS;
}
#endif /* NO_ALT_REPEAT_KEY */
#endif /* REPEAT_KEY_ENABLE */

#define TAP_LONG_DELAY 10
static const struct keystring_t keystrings[] = {
    [UPDIR - KEYSTR_MIN]     = {"../"},
    [TMUXESC - KEYSTR_MIN]   = {SS_LCTL(SS_TAP(X_A)) SS_TAP(X_ESC)},
    [TMUXPAST - KEYSTR_MIN]   = {SS_LCTL(SS_TAP(X_A)) SS_TAP(X_RBRC)},
};

#ifndef NO_DEBUG
#pragma message "dlog_record enabled."
#include "print.h"

static void dlog_record(uint16_t keycode, keyrecord_t* record) {
  if (!debug_enable) { return; }
  uint8_t layer = read_source_layers_cache(record->event.key);
  bool is_tap_hold = IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode);
  xprintf("L%-2u ", layer);  // Log the layer.
  if (IS_COMBOEVENT(record->event)) {  // Combos don't have a position.
    xprintf("combo   ");
  } else {  // Log the "(row,col)" position.
    xprintf("(%2u,%2u) ", record->event.key.row, record->event.key.col);
  }
  xprintf("%-4s %-7s %s\n",  // "(tap|hold) (press|release) <keycode>".
      is_tap_hold ? (record->tap.count ? "tap" : "hold") : "",
      record->event.pressed ? "press" : "release",
      get_keycode_string(keycode));
}
#else
#pragma message "dlog_record disabled."
#define dlog_record(keycode, record)
#endif  // NO_DEBUG

// customize tap behavior
// returning true means already handled
__attribute__((weak)) bool process_tap(keyrecord_t *record, uint16_t tap) {
    if (!record->tap.count)
        return false;
    // tap
    if (record->event.pressed) {
        tap_code16_delay(tap, TAP_CODE_DELAY);
     }
     return true;
}

__attribute__((weak)) bool add_mod_when_held(keyrecord_t *record, uint8_t mod) {
    if (record->tap.count)
        return false;
    if (record->event.pressed)
        register_mods(mod);
    else
        unregister_mods(mod);
    return true;
}

// ctrl-<key> on Windows/Linux, gui-<key> on MacOS
#define CTL_OR_GUI(kc) (isMacOS ? G(kc) : C(kc))

// register/unregister ctrl-<key> (gui-<key> on MacOS) following the key event
// always returns false (event handled)
static bool send_ctl_or_gui(uint16_t kc, keyrecord_t *record) {
    const uint16_t k = CTL_OR_GUI(kc);
    if (record->event.pressed)
        register_code16(k);
    else
        unregister_code16(k);
    return false;
}

#if  defined(STATUS_LED_4) && !defined(NO_ACTION_ONESHOT)
// LED 4 indicate OSM_SFT status
void oneshot_mods_changed_user(uint8_t mods) {
    STATUS_LED_4(!!(mods & MOD_MASK_SHIFT));
}
#endif


static uint8_t swapp_mod = 0; // record app switch mod key status, alt for WIN, gui for MAC

// layer mask for which layers APPPREV/APPNEXT on
#define SWAPP_LAYER_MASK ((1 << NAV))
layer_state_t layer_state_set_user(layer_state_t state) {
#if defined(STATUS_LED_1) && defined(STATUS_LED_2) && defined(STATUS_LED_3)
    uint8_t layer = get_highest_layer(state);

    STATUS_LED_1(layer & (1 << 0));
    STATUS_LED_2(layer & (1 << 1));
    STATUS_LED_3(layer & (1 << 2));
#endif

    // release swapp_mod when the layer is released
    if (swapp_mod && !(state & SWAPP_LAYER_MASK)) {
        unregister_mods(swapp_mod);
        wait_ms(TAP_CODE_DELAY);
        swapp_mod = 0;
    }

    return state;
}

static void send_string_delay_mods(const char* buf, uint8_t mods, uint32_t delay) {
    clear_mods();
    clear_weak_mods();
#ifndef NO_ACTION_ONESHOT
    clear_oneshot_mods();
#endif
    SEND_STRING_DELAY(buf, delay);
    set_mods(mods);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {

  const uint8_t mods = get_mods();
  const uint8_t all_mods = (mods | get_weak_mods()
#ifndef NO_ACTION_ONESHOT
          | get_oneshot_mods()
#endif
          );
  const uint8_t layer = read_source_layers_cache(record->event.key);

  dlog_record(keycode, record);

  // XXX: WA to address unintended shift
  if (layer == SYM && record->event.pressed) {
      clear_weak_mods();
      send_keyboard_report();
  }

  if (swapp_mod) {
    // release swapp mod when the layer where APPPREV/APPNEXT are on
    // any tap/hold key pressed other than APPPREV/APPNEXT
    if ((keycode != APPPREV && keycode != APPNEXT && record->event.pressed)) {
        unregister_mods(swapp_mod);
        wait_ms(TAP_CODE_DELAY);
        swapp_mod = 0;
    }
  }

  switch (keycode) {
    case APPPREV:
    case APPNEXT:
        if (record->event.pressed) {
          if (!swapp_mod) {
              swapp_mod = (isMacOS ? MOD_BIT_LGUI : MOD_BIT_LALT);
              wait_ms(TAP_CODE_DELAY);
              register_mods(swapp_mod);
              wait_ms(TAP_LONG_DELAY);
          }
          tap_code16((keycode == APPNEXT ? KC_TAB : S(KC_TAB)));
        }
        return false;

    /* switch IME */
    case SWIME:
        if (record->event.pressed) {
#ifdef CAPS_WORD_ENABLE
            caps_word_off();
#endif /* CAPS_WORD_ENABLE */
            if (isMacOS) {
                /* send global key */
                host_consumer_send(AC_NEXT_KEYBOARD_LAYOUT_SELECT);
                wait_ms(TAP_CODE_DELAY);
                host_consumer_send(0);
            } else {
                register_mods(MOD_BIT_LGUI);
                wait_ms(TAP_LONG_DELAY);
                tap_code16_delay(KC_SPC, TAP_CODE_DELAY);
                unregister_mods(MOD_BIT_LGUI);
            }
        }
        return false;

    /*
     * close app
     * gui+q in MacOS
     * alt+f4 in Windows
     */
    case CLOSAPP:
        {
            uint8_t hold_mod = (isMacOS ? MOD_BIT_LGUI : MOD_BIT_LALT);
            uint16_t tap_key = (isMacOS ? KC_Q : KC_F4);
            if (record->event.pressed) {
                register_mods(hold_mod);
                wait_ms(TAP_LONG_DELAY);
                tap_code16_delay(tap_key, TAP_CODE_DELAY);
                unregister_mods(hold_mod);
            }
        }
        return false;

    // convert ctrl-<key> shortcuts to gui-<key> on MacOS
    // tap is sent as a complete tap: chordal hold can settle it as a tap while
    // the key is still physically held, so don't keep the key registered
    case NAV_A: if (process_tap(record, CTL_OR_GUI(KC_A))) return false; break;
    case NAV_S: if (process_tap(record, CTL_OR_GUI(KC_S))) return false; break;
    case NAV_D: if (process_tap(record, CTL_OR_GUI(KC_D))) return false; break;
    case NAV_F: if (process_tap(record, CTL_OR_GUI(KC_F))) return false; break;

    case C(KC_A) ... C(KC_Z):
        if (isMacOS)
            return send_ctl_or_gui(QK_MODS_GET_BASIC_KEYCODE(keycode), record);
        break;

    case HRM_ENT:
      if (!record->tap.count)
          charybdis_set_pointer_dragscroll_enabled(!!record->event.pressed);
      break;
  }

  if (record->event.pressed) {
      const bool shift = !!(all_mods & MOD_MASK_SHIFT);
      const bool alt = !!(all_mods & MOD_MASK_ALT);
      const bool ctrl = !!(all_mods & MOD_MASK_CTRL);

#ifdef REPEAT_KEY_ENABLE
      if (get_repeat_key_count() == 0) {
#endif
        switch (keycode) {
          case RBRC_a ... RBRC_z:
              if (ctrl && shift)
                  keycode += LBRC_A - RBRC_a;
              else if (ctrl)
                  keycode += LBRC_a - RBRC_a;
              else if (shift)
                  keycode += RBRC_A - RBRC_a;
              del_mods(MOD_MASK_CS);
#ifdef REPEAT_KEY_ENABLE
              set_last_keycode(keycode);
#endif
              break;
        }
#ifdef REPEAT_KEY_ENABLE
      }
#endif

    switch (keycode) {
        case ARROW:
          send_string_delay_mods((ctrl) ?
                  (alt ? "<=>" : "=>") :
                  (alt ? "<->" : "->"), mods, 0);
          return false;

        case LBRC_a ... RBRC_Z:
          {
              // enum order: LBRC_a-z, LBRC_A-Z, RBRC_a-z, RBRC_A-Z (26 each)
              const uint8_t idx = keycode - LBRC_a;
              const char buf[] = {
                  (idx < 2 * 26) ? '[' : ']',
                  (idx % 26) + (((idx / 26) & 1) ? 'A' : 'a'),
                  '\0'};
              send_string_delay_mods(buf, mods, TAP_CODE_DELAY);
          }
          return false;

        case UPDIR ... TMUXPAST:
          {
              const struct keystring_t *p = &keystrings[keycode - KEYSTR_MIN];
              send_string_delay_mods(p->str, mods, TAP_CODE_DELAY);
          }
          return false;

#ifdef COMMUNITY_MODULE_PALETTEFX_ENABLE
        case RGBHRND:
          lighting_preset(RGB_MATRIX_COMMUNITY_MODULE_PALETTEFX_FLOW +
                  (myrand() % 4), myrand());
          return false;
#endif /* COMMUNITY_MODULE_PALETTEFX_ENABLE */
    }
  }
  return true;
}

///////////////////////////////////////////////////////////////////////////////
// Caps word (https://docs.qmk.fm/features/caps_word)
///////////////////////////////////////////////////////////////////////////////
#ifdef CAPS_WORD_ENABLE
bool caps_word_press_user(uint16_t keycode) {
  switch (keycode) {
    // Keycodes that continue Caps Word, with shift applied.
    case KC_A ... KC_Z:
      add_weak_mods(MOD_BIT(KC_LSFT));  // Apply shift to the next key.
      return true;

    // Keycodes that continue Caps Word, without shifting.
    case KC_1 ... KC_0:
    case KC_BSPC:
    case KC_DEL:
    case KC_UNDS:
      return true;

    default:
      return false;  // Deactivate Caps Word.
  }
}
#endif  // CAPS_WORD_ENABLE
