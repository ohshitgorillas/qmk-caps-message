// Caps Message: Caps Lock that lasts until you press Enter. See README.md.
#pragma once

#include "quantum.h"

// Turns Caps Lock on until Enter. If Caps Lock is already on, it stays on and
// now ends at Enter too.
void caps_message_on(void);

// Turns Caps Lock off, whatever turned it on
void caps_message_off(void);

// On if no message is being typed, off if one is
void caps_message_toggle(void);

// True while Caps Lock is on until Enter; false for a plain Caps Lock
bool is_caps_message_on(void);

// The keys that end the message, once they have been sent. The default is Enter
// and keypad Enter without Shift, and Esc, from QK_GESC too. Define it in your
// keymap to choose. `keycode` is the plain key, such as KC_ENT for LT(1, KC_ENT)
// or C(KC_ENT), and `mods` the modifiers sent with it, as MOD_BIT()s.
bool is_caps_message_end_key(uint16_t keycode, uint8_t mods);
