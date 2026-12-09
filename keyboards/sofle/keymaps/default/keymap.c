#include QMK_KEYBOARD_H
#if __has_include("keymap.h")
#    include "keymap.h"
#endif

#include "quantum.h"

#define TMUX 3

enum {
    TD_SHIFT_CAPS
};

tap_dance_action_t tap_dance_actions[] = {
    [TD_SHIFT_CAPS] = ACTION_TAP_DANCE_DOUBLE(KC_LSFT, KC_CAPS)
};

// TMUX layer: each TX_ key sends the tmux prefix (C-b), then a tmux key.
// With Shift held it sends the second key of the pair, the "move / resize" variant.
enum tmux_keycodes {
    TX_FIRST = SAFE_RANGE,
    TX_LSESS = TX_FIRST, // L       last session
    TX_W1, TX_W2, TX_W3, TX_W4, TX_W5, TX_W6, TX_W7, TX_W8, TX_W9,
    TX_PANES,            // q       pane numbers
    TX_TREE,             // w       session and window tree
    TX_EVEN,             // E       spread the panes evenly
    TX_RENAME,           // , / $   rename window / session
    TX_SESS,             // s       session list
    TX_DETACH,           // d
    TX_LASTW,            // Tab     last window
    TX_ZOOM,             // z
    TX_KILL,             // x / &   kill pane / window
    TX_NEWW,             // c       new window
    TX_SPLITV,           // v       split side by side
    TX_BREAK,            // ! / B   pane to its own window / join the marked pane
    TX_COPY,             // [       copy mode
    TX_PASTE,            // ]
    TX_PANE_L,           // h / Left   focus / resize
    TX_PANE_D,           // j / Down
    TX_PANE_U,           // k / Up
    TX_PANE_R,           // l / Right
    TX_LASTP,            // ; / :   last pane / command prompt
    TX_MARK,             // m       mark the pane
    TX_PREVW,            // p / <   previous window / move it left
    TX_NEXTW,            // n / >   next window / move it right
    TX_SPLITH,           // -       split one above the other
    TX_RSZ_W,            // Left / Up      right knob: resize left / up
    TX_RSZ_E,            // Right / Down   right knob: resize right / down
    TX_LAST,
    TX_EXIT,             // leaves the layer, locked or not
};

// Keys that open a prompt or a menu leave the layer by themselves: when it is
// locked, the next keys must reach that prompt or menu, not go out as C-b + key
#define EXIT_N 1 // leaves with the plain key
#define EXIT_S 2 // leaves with Shift

typedef struct {
    uint16_t key, shifted;
    uint8_t  exits;
} tmux_action_t;

static const tmux_action_t PROGMEM tmux_actions[] = {
    [TX_LSESS  - TX_FIRST] = { S(KC_L),  KC_NO,   0               },
    [TX_W1     - TX_FIRST] = { KC_1,     KC_NO,   0               },
    [TX_W2     - TX_FIRST] = { KC_2,     KC_NO,   0               },
    [TX_W3     - TX_FIRST] = { KC_3,     KC_NO,   0               },
    [TX_W4     - TX_FIRST] = { KC_4,     KC_NO,   0               },
    [TX_W5     - TX_FIRST] = { KC_5,     KC_NO,   0               },
    [TX_W6     - TX_FIRST] = { KC_6,     KC_NO,   0               },
    [TX_W7     - TX_FIRST] = { KC_7,     KC_NO,   0               },
    [TX_W8     - TX_FIRST] = { KC_8,     KC_NO,   0               },
    [TX_W9     - TX_FIRST] = { KC_9,     KC_NO,   0               },
    [TX_PANES  - TX_FIRST] = { KC_Q,     KC_NO,   EXIT_N          },
    [TX_TREE   - TX_FIRST] = { KC_W,     KC_NO,   EXIT_N          },
    [TX_EVEN   - TX_FIRST] = { S(KC_E),  KC_NO,   0               },
    [TX_RENAME - TX_FIRST] = { KC_COMM,  KC_DLR,  EXIT_N | EXIT_S },
    [TX_SESS   - TX_FIRST] = { KC_S,     KC_NO,   EXIT_N          },
    [TX_DETACH - TX_FIRST] = { KC_D,     KC_NO,   EXIT_N          },
    [TX_LASTW  - TX_FIRST] = { KC_TAB,   KC_NO,   0               },
    [TX_ZOOM   - TX_FIRST] = { KC_Z,     KC_NO,   0               },
    [TX_KILL   - TX_FIRST] = { KC_X,     KC_AMPR, EXIT_N | EXIT_S },
    [TX_NEWW   - TX_FIRST] = { KC_C,     KC_NO,   0               },
    [TX_SPLITV - TX_FIRST] = { KC_V,     KC_NO,   0               },
    [TX_BREAK  - TX_FIRST] = { KC_EXLM,  S(KC_B), 0               },
    [TX_COPY   - TX_FIRST] = { KC_LBRC,  KC_NO,   EXIT_N          },
    [TX_PASTE  - TX_FIRST] = { KC_RBRC,  KC_NO,   0               },
    [TX_PANE_L - TX_FIRST] = { KC_H,     KC_LEFT, 0               },
    [TX_PANE_D - TX_FIRST] = { KC_J,     KC_DOWN, 0               },
    [TX_PANE_U - TX_FIRST] = { KC_K,     KC_UP,   0               },
    [TX_PANE_R - TX_FIRST] = { KC_L,     KC_RGHT, 0               },
    [TX_LASTP  - TX_FIRST] = { KC_SCLN,  KC_COLN, EXIT_S          },
    [TX_MARK   - TX_FIRST] = { KC_M,     KC_NO,   0               },
    [TX_PREVW  - TX_FIRST] = { KC_P,     KC_LT,   0               },
    [TX_NEXTW  - TX_FIRST] = { KC_N,     KC_GT,   0               },
    [TX_SPLITH - TX_FIRST] = { KC_MINS,  KC_NO,   0               },
    [TX_RSZ_W  - TX_FIRST] = { KC_LEFT,  KC_UP,   0               },
    [TX_RSZ_E  - TX_FIRST] = { KC_RGHT,  KC_DOWN, 0               },
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_GRV, KC_1,   KC_2,   KC_3,   KC_4,   KC_5,                     KC_6,   KC_7,   KC_8,   KC_9,   KC_0,    KC_QUOT,
        KC_ESC, KC_Q,   KC_W,   KC_E,   KC_R,   KC_T,                     KC_Y,   KC_U,   KC_I,   KC_O,   KC_P,    KC_BSPC,
        TD(TD_SHIFT_CAPS), KC_A, KC_S,  KC_D,   KC_F,   KC_G,             KC_H,   KC_J,   KC_K,   KC_L,   KC_SCLN, KC_RSFT,
        KC_TAB,  KC_Z,  KC_X,   KC_C,   KC_V,   KC_B, KC_NO,       KC_MUTE,KC_N,  KC_M,   KC_COMM,KC_DOT, KC_SLSH, KC_MINS,
                        KC_LCTL,KC_LALT,KC_LGUI,TT(1), KC_ENT,     KC_SPC, TT(2), OSL(TMUX),KC_RALT,KC_RCTL
    ),

    [1] = LAYOUT(
        KC_TILD,KC_EXLM,KC_AT,  KC_HASH,KC_DLR, KC_PERC,                  KC_CIRC,KC_AMPR,KC_ASTR,KC_NO,  KC_NO,   KC_NO,
        KC_TAB, KC_NO,  KC_NO,  KC_NO,  QK_MACRO_1, KC_UNDS,              KC_QUOT,KC_DQUO,KC_LPRN,KC_RPRN,KC_KB_VOLUME_UP, KC_BSPC,
        KC_CAPS,KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_PMNS,                  KC_PEQL,KC_PPLS,KC_LBRC,KC_RBRC,KC_KB_VOLUME_DOWN, KC_RSFT,
        KC_TAB, KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO, KC_NO,     QK_MACRO_2,KC_BSLS,KC_PIPE,KC_LCBR,KC_RCBR,KC_KB_MUTE,KC_MPLY,
                        KC_LCTL,KC_LALT,KC_LGUI,KC_NO, KC_NO,      QK_MACRO_0,KC_RGUI,KC_RALT,KC_RCTL,KC_NO
    ),

    [2] = LAYOUT(
        KC_NO,  KC_NO,  KC_F2,  KC_NO,  KC_NO,  KC_NO,                    KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,   KC_NO,
        KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,                    QK_MACRO_3,QK_MACRO_4,QK_MACRO_5, KC_NO, KC_NO, KC_NO,
        KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,                    KC_LEFT,KC_DOWN,KC_UP, KC_RGHT,KC_NO,   KC_NO,
        KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO, KC_NO,     KC_MUTE,KC_NO,  KC_NO,  KC_NO,  KC_NO,  KC_NO,   KC_NO,
                        KC_NO,  KC_NO,  KC_NO,  KC_NO, KC_NO,      KC_NO, KC_NO,  KC_NO,  KC_NO,  KC_NO
    ),

    // Left Shift is a plain KC_LSFT here: the tap dance would use up the one-shot
    [TMUX] = LAYOUT(
        TX_LSESS,TX_W1, TX_W2,  TX_W3,  TX_W4,  TX_W5,                    TX_W6,  TX_W7,  TX_W8,  TX_W9,  KC_NO,   KC_NO,
        TX_EXIT,TX_PANES,TX_TREE,TX_EVEN,TX_RENAME,KC_NO,                 TX_COPY,KC_NO,  KC_NO,  KC_NO,  TX_PASTE,KC_NO,
        KC_LSFT,KC_NO,  TX_SESS,TX_DETACH,KC_NO,KC_NO,                    TX_PANE_L,TX_PANE_D,TX_PANE_U,TX_PANE_R,TX_LASTP,KC_RSFT,
        TX_LASTW,TX_ZOOM,TX_KILL,TX_NEWW,TX_SPLITV,TX_BREAK,_______, _______,KC_NO,TX_MARK,TX_PREVW,TX_NEXTW,KC_NO,  TX_SPLITH,
                        _______,_______,_______,KC_NO,  KC_NO,      KC_NO,  KC_NO,  _______,_______,_______
    ),

};

#if defined(ENCODER_ENABLE) && defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {

};
#endif // defined(ENCODER_ENABLE) && defined(ENCODER_MAP_ENABLE)

static void tmux_exit(void) {
    reset_oneshot_layer();
    layer_off(TMUX);
}

static void tmux_send(uint16_t keycode) {
    tmux_action_t a;
    memcpy_P(&a, &tmux_actions[keycode - TX_FIRST], sizeof(a));

    uint8_t mods    = get_mods();
    bool    shifted = (mods & MOD_MASK_SHIFT) && a.shifted;

    // The prefix goes out with no modifier held, or Shift would make it C-S-b
    clear_mods();
    send_keyboard_report();
    tap_code16(C(KC_B));
    tap_code16(shifted ? a.shifted : a.key);
    set_mods(mods);
    send_keyboard_report();

    if (a.exits & (shifted ? EXIT_S : EXIT_N)) {
        tmux_exit();
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode >= TX_FIRST && keycode < TX_LAST) {
        if (record->event.pressed) {
            tmux_send(keycode);
        }
        return false;
    }

    if (record->event.pressed) {
        switch (keycode) {
            case TX_EXIT:
                tmux_exit();
                return false;
            case QK_MACRO_0:
                SEND_STRING(SS_DOWN(X_LSFT)SS_DOWN(X_LCMD)SS_TAP(X_SPC)SS_UP(X_LCMD)SS_UP(X_LSFT));
                return false;
            case QK_MACRO_1:
                SEND_STRING("->");
                return false;
            case QK_MACRO_2:
                SEND_STRING(SS_DOWN(X_LCTL)SS_DOWN(X_LALT)SS_DOWN(X_LCMD)SS_TAP(X_C)SS_UP(X_LCMD)SS_UP(X_LALT)SS_UP(X_LCTL));
                return false;
            case QK_MACRO_3:
                SEND_STRING(SS_DOWN(X_LALT)SS_DOWN(X_LSFT)SS_TAP(X_EQL)SS_UP(X_LSFT)SS_UP(X_LALT));
                return false;
            case QK_MACRO_4:
                SEND_STRING(SS_DOWN(X_LALT)SS_DOWN(X_LSFT)SS_TAP(X_MINS)SS_UP(X_LSFT)SS_UP(X_LALT));
                return false;
            case QK_MACRO_5: // AeroSpace: center floating window (alt-shift-0)
                SEND_STRING(SS_DOWN(X_LALT)SS_DOWN(X_LSFT)SS_TAP(X_0)SS_UP(X_LSFT)SS_UP(X_LALT));
                return false;
        }
    }

    return true;
};

#ifdef ENCODER_ENABLE
// In the TMUX layer the knobs drive tmux; outside it they keep what sofle.c
// gives them. Directions follow sofle.c: the way the left knob pages down goes
// to the next window, the way the right knob raises the volume resizes right.
bool encoder_update_user(uint8_t index, bool clockwise) {
    if (!layer_state_is(TMUX)) {
        return true;
    }
    if (index == 0) {
        tmux_send(clockwise ? TX_NEXTW : TX_PREVW);   // with Shift: move the window
    } else if (index == 1) {
        tmux_send(clockwise ? TX_RSZ_W : TX_RSZ_E);   // with Shift: height
    }
    return false;
}
#endif

#ifdef OLED_ENABLE
// On the half with the USB cable the logo gives way to "TMUX" while the layer
// is on. When it is locked "LOCKED" shows too, and the screen stays awake.
bool oled_task_user(void) {
    static bool shown = false;
    bool        on    = layer_state_is(TMUX);

    if (on != shown) {
        oled_clear();
        shown = on;
    }
    if (!on) {
        return true;
    }

    bool locked = get_oneshot_layer_state() == ONESHOT_TOGGLED;
    if (locked) {
        oled_on();
    }
    oled_set_cursor(8, 1);
    oled_write_P(PSTR("TMUX"), false);
    oled_set_cursor(7, 2);
    oled_write_P(locked ? PSTR("LOCKED") : PSTR("      "), locked);
    return false;
}
#endif
