/* Caps Message: Caps Lock that lasts until you press Enter.
 *
 * This is the computer's own Caps Lock, so every key types what it always does
 * under Caps Lock and the Caps Lock light works. The module only remembers that
 * it should end, and taps Caps Lock again once Enter has been sent.
 */

#include "caps_message.h"

ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(1, 0, 0);

static bool active = false;  // Caps Lock is to end at the next end key
static bool lit    = false;  // the computer has reported Caps Lock on since then
static bool ending = false;  // the key going down now ends it, once it is sent

// A keymap can define its own to choose the keys
__attribute__((weak)) bool is_caps_message_end_key(uint16_t keycode, uint8_t mods) {
    switch (keycode) {
        case KC_ENT:
        case KC_PENT:
            return !(mods & MOD_MASK_SHIFT);  // Shift+Enter is a new line in the same message
        case KC_ESC:
            return true;
    }
    return false;
}

bool is_caps_message_on(void) {
    return active;
}

void caps_message_on(void) {
#ifdef CAPS_WORD_ENABLE
    caps_word_off();  // its Shift would turn the capitals around on some hosts
#endif
    active = true;
    lit    = false;
    if (!host_keyboard_led_state().caps_lock) {
        tap_code(KC_CAPS);
    }
}

void caps_message_off(void) {
    active = false;
    // only if it is on: this must never turn Caps Lock on
    if (host_keyboard_led_state().caps_lock) {
        tap_code(KC_CAPS);
    }
}

void caps_message_toggle(void) {
    if (active) {
        caps_message_off();
    } else {
        caps_message_on();
    }
}

static bool ends_message(uint16_t keycode, keyrecord_t *record) {
    uint8_t mods = get_mods();
#ifndef NO_ACTION_ONESHOT
    mods |= get_oneshot_mods();
#endif

    if (IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode)) {
#ifndef NO_ACTION_TAPPING
        if (record->tap.count == 0) {
            return false;  // held: a modifier or a layer key, not its tap key
        }
#endif
        keycode = get_tap_keycode(keycode);
    } else if (IS_QK_MODS(keycode)) {
        // C(KC_ENT) and the like: four modifiers, and a bit for the right-hand ones
        const uint8_t own = QK_MODS_GET_MODS(keycode);
        mods |= own & 0x10 ? (own & 0x0F) << 4 : own;
        keycode = QK_MODS_GET_BASIC_KEYCODE(keycode);
    }
    return is_caps_message_end_key(keycode, mods);
}

bool process_record_caps_message(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_caps_message_kb(keycode, record)) {
        return false;
    }

    if (keycode == CAPS_MESSAGE) {
        if (record->event.pressed) {
            caps_message_toggle();
        }
        return false;
    }

    // Decided here, while a one-shot Shift is still waiting: sending the key
    // uses it up
    if (record->event.pressed) {
        ending = active && ends_message(keycode, record);
    }
    return true;
}

// Runs once the key has been sent, and not at all if something else, such as
// the Leader key, took it. QMK holds Caps Lock down for 80 ms when it taps it
// (TAP_HOLD_CAPS_DELAY), so doing this first would hold Enter up.
void post_process_record_caps_message(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed && ending) {
        ending = false;
        caps_message_off();
    }
    post_process_record_caps_message_kb(keycode, record);
}

// Caps Lock turned off some other way, by its own key or another keyboard, ends
// the message, so a plain Caps Lock turned on later is left alone. The computer
// takes a moment to report Caps Lock on, so off counts only after on.
void housekeeping_task_caps_message(void) {
    if (active) {
        if (host_keyboard_led_state().caps_lock) {
            lit = true;
        } else if (lit) {
            active = false;
        }
    }
    housekeeping_task_caps_message_kb();
}
