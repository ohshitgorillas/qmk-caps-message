// Host tests for Caps Message. A small stand-in for QMK and the computer: a key
// goes through the module, is sent, and goes through the module again, in QMK's
// order. The computer reports its Caps Lock light once per loop.
//
// What the computer receives is written down as it arrives: letters in the case
// they come out in, ^ for Caps Lock, / for Enter, | for Shift+Enter, ! for Esc.

#include <stdio.h>
#include <string.h>

#include "../caps_message.h"

bool process_record_caps_message(uint16_t keycode, keyrecord_t *record);
void post_process_record_caps_message(uint16_t keycode, keyrecord_t *record);
void housekeeping_task_caps_message(void);

static bool    caps;          // Caps Lock, on the computer
static bool    light;         // as last reported to the keyboard
static bool    slow;          // the computer is slow to report
static bool    taken;         // something after the module takes the key, as the Leader does
static bool    caps_word;
static uint8_t mods, oneshot;
static char    got[64];

static void put(char c) { strncat(got, (const char[]){c, 0}, sizeof got - strlen(got) - 1); }

static void loop(void) {
    if (!slow) {
        light = caps;
    }
    housekeeping_task_caps_message();
}

uint8_t  get_mods(void) { return mods; }
uint8_t  get_oneshot_mods(void) { return oneshot; }
uint16_t get_tap_keycode(uint16_t keycode) { return keycode & 0xFF; }
led_t    host_keyboard_led_state(void) { return (led_t){.caps_lock = light}; }
void     caps_word_off(void) { caps_word = false; }
bool     process_record_caps_message_kb(uint16_t keycode, keyrecord_t *record) { return true; }
void     post_process_record_caps_message_kb(uint16_t keycode, keyrecord_t *record) {}
void     housekeeping_task_caps_message_kb(void) {}

static void send(uint16_t keycode) {
    const bool shift = (mods | oneshot) & MOD_MASK_SHIFT || (IS_QK_MODS(keycode) && QK_MODS_GET_MODS(keycode) & 0x02);
    oneshot          = 0;
    switch (keycode & 0xFF) {
        case KC_A:    put(caps != shift ? 'A' : 'a'); break;
        case KC_ENT:
        case KC_PENT: put(shift ? '|' : '/'); break;
        case KC_ESC:  put('!'); break;
        case KC_CAPS: put('^'), caps = !caps; break;
    }
}

void tap_code(uint8_t code) { send(code); }

static void event(uint16_t keycode, bool pressed, uint8_t count) {
    keyrecord_t record = {.event = {.pressed = pressed}, .tap = {.count = count}};
    const bool  held   = count == 0 && (IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode));
    if (process_record_caps_message(keycode, &record) && !taken) {
        if (pressed && !held) {
            send(keycode);
        }
        post_process_record_caps_message(keycode, &record);
    }
    loop();
}

static void tap(uint16_t keycode) { event(keycode, true, 1), event(keycode, false, 1); }
static void hold(uint16_t keycode) { event(keycode, true, 0), event(keycode, false, 0); }

static void tap_with(uint8_t with, uint16_t keycode) {
    mods = with;
    tap(keycode);
    mods = 0;
}

static int failures;

static void check(const char *name, const char *want) {
    const bool ok = strcmp(got, want) == 0;
    printf(ok ? "ok   %s\n" : "FAIL %s: got \"%s\", want \"%s\"\n", name, got, want);
    failures += !ok;
}

// Start each test with Caps Lock off and no message
static void reset(void) {
    slow = taken = false;
    mods = oneshot = 0;
    loop();
    caps_message_off();
    loop();
    got[0] = 0;
}

int main(void) {
    reset();
    tap(KC_A), tap(CAPS_MESSAGE), tap(KC_A), tap(KC_A), tap(KC_ENT), tap(KC_A);
    check("capitals until Enter, which is sent before Caps Lock goes off", "a^AA/^a");

    tap(KC_ENT), tap(KC_A);
    check("the next Enter is just Enter", "a^AA/^a/a");

    reset();
    tap(CAPS_MESSAGE), tap(KC_A), tap(CAPS_MESSAGE), tap(KC_A);
    check("the key again ends it", "^A^a");

    reset();
    tap(CAPS_MESSAGE), tap_with(MOD_BIT(KC_LSFT), KC_ENT), tap(KC_A), tap(KC_ENT), tap(KC_A);
    check("Shift+Enter carries on", "^|A/^a");

    reset();
    tap(CAPS_MESSAGE), oneshot = MOD_BIT(KC_LSFT), tap(KC_ENT), tap(KC_A);
    check("so does Enter with a one-shot Shift", "^|A");

    reset();
    tap(CAPS_MESSAGE), tap(S(KC_ENT)), tap(RSFT(KC_ENT)), tap(KC_A);
    check("and a Shift+Enter key, left or right", "^||A");

    reset();
    tap(CAPS_MESSAGE), tap_with(MOD_BIT(KC_LGUI), KC_ENT), tap(KC_A);
    check("Cmd+Enter ends it", "^/^a");

    reset();
    tap(CAPS_MESSAGE), tap(C(KC_ENT)), tap(KC_A);
    check("a Ctrl+Enter key ends it", "^/^a");

    reset();
    tap(CAPS_MESSAGE), tap(KC_PENT), tap(KC_A);
    check("keypad Enter ends it", "^/^a");

    reset();
    tap(CAPS_MESSAGE), tap(KC_ESC), tap(KC_A);
    check("Esc ends it", "^!^a");

    reset();
    tap(CAPS_MESSAGE), hold(RSFT_T(KC_ENT)), hold(LT(1, KC_ENT)), tap(KC_A);
    check("a tap-hold Enter that is held carries on", "^A");

    tap(LT(1, KC_ENT)), tap(KC_A);
    check("and ends it when tapped", "^A/^a");

    reset();
    tap(KC_CAPS), tap(KC_A), tap(KC_ENT), tap(KC_A);
    check("a plain Caps Lock outlasts Enter", "^A/A");

    tap(CAPS_MESSAGE), tap(KC_A), tap(KC_ENT), tap(KC_A);
    check("the key makes a plain Caps Lock end at Enter", "^A/AA/^a");

    reset();
    tap(CAPS_MESSAGE), tap(KC_CAPS), tap(KC_ENT), tap(KC_A);
    check("Caps Lock turned off by its own key: Enter doesn't turn it on", "^^/a");

    tap(KC_CAPS), tap(KC_ENT), tap(KC_A);
    check("and a plain Caps Lock after that outlasts Enter", "^^/a^/A");

    reset();
    slow = true;
    tap(CAPS_MESSAGE), tap(KC_A);
    slow = false;
    loop(), tap(KC_ENT), tap(KC_A);
    check("a computer slow to report Caps Lock doesn't end it early", "^A/^a");

    reset();
    tap(CAPS_MESSAGE);
    taken = true;
    tap(KC_ENT);
    taken = false;
    tap(KC_A), tap(KC_ENT), tap(KC_A);
    check("an Enter something else takes carries on", "^A/^a");

    reset();
    caps_word = true;
    tap(CAPS_MESSAGE);
    if (caps_word) {
        put('w');
    }
    check("Caps Word goes off when the message starts", "^");

    printf(failures ? "%d failed\n" : "all passed\n", failures);
    return failures != 0;
}
