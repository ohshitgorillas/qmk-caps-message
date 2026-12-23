# QMK Caps Message

Caps Lock that lasts until you press Enter.

Tap `CAPSMSG`, type your message in capitals, spaces and all, and press Enter. The message goes, and so does Caps Lock.

[Caps Word](https://docs.qmk.fm/features/caps_word) ends at the first space, and plain Caps Lock is still on when you start the next message. This is for the length in between.

## Keycodes

| Key | Alias | Does |
| --- | --- | --- |
| `CAPS_MESSAGE` | `CAPSMSG` | Turns Caps Lock on until Enter, or off again if you change your mind |

Tap it while a plain Caps Lock is on, and that Caps Lock ends at Enter too.

## What ends it

- **Enter** and keypad Enter, alone or with Ctrl, Alt or Cmd, since some apps send with those.
- **Esc,** from `QK_GESC` too.
- **`CAPSMSG` again,** or anything else that turns Caps Lock off.

**Shift+Enter doesn't,** because in most chat apps it starts a new line in the same message. There is no timeout.

The keyboard can't tell what Enter does, so an Enter that accepts a suggestion or picks an emoji ends it as well.

To choose the keys yourself, define `is_caps_message_end_key()` in your keymap. It gets the plain key, `KC_ENT` for `LT(1, KC_ENT)`, and the modifiers sent with it. Here only Enter without Shift ends it, and Esc doesn't:

```c
#include "caps_message.h"

bool is_caps_message_end_key(uint16_t keycode, uint8_t mods) {
    return keycode == KC_ENT && !(mods & MOD_MASK_SHIFT);
}
```

## How it works

It uses the computer's own Caps Lock, so punctuation, numbers and shortcuts do what they always do under Caps Lock, and your Caps Lock light works. A plain Caps Lock, turned on with `KC_CAPS`, stays on past Enter as usual.

The module turns Caps Lock off only when the computer reports it on, so it can't turn it on by mistake. On a computer that doesn't report Caps Lock to the keyboard, Enter doesn't end it. If Caps Lock is remapped or turned off in the computer's settings, `CAPSMSG` does what your Caps Lock key does there.

## From your keymap

| Function | Does |
| --- | --- |
| `caps_message_on()` | Turns Caps Lock on until Enter |
| `caps_message_off()` | Turns Caps Lock off, whatever turned it on |
| `caps_message_toggle()` | On if no message is being typed, off if one is |
| `is_caps_message_on()` | True while Caps Lock is on until Enter, false for a plain Caps Lock |

For example, one key for all three with a [tap dance](https://docs.qmk.fm/features/tap_dance): one tap for Caps Word, two for Caps Message, three for Caps Lock, and one to turn Caps Lock off.

```c
#include "caps_message.h"

void caps_finished(tap_dance_state_t *state, void *user_data) {
    if (host_keyboard_led_state().caps_lock) {
        caps_message_off();
    } else if (state->count == 1) {
        caps_word_on();
    } else if (state->count == 2) {
        caps_message_on();
    } else {
        caps_word_off();
        tap_code(KC_CAPS);
    }
}
```

An Enter sent by your own code, a macro, a tap dance or Space Cadet's `SC_SENT` isn't seen. In your own code, call `caps_message_off()` after it.

## Installation

Add the module to your userspace, from its root:

```bash
git submodule add https://github.com/ohshitgorillas/qmk-caps-message.git modules/ohshitgorillas/caps_message
```

The folder must be named `caps_message`: QMK names the module's functions after it.

Then list it in your keymap's `keymap.json`:

```json
{
    "modules": ["ohshitgorillas/caps_message"]
}
```

## Tests

`make -C tests` builds the module on your computer against a small stand-in for QMK and checks it, with no keyboard or QMK needed.
