// The parts of QMK the module uses, for the host tests. The functions are in
// test_caps_message.c.
#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    struct {
        bool pressed;
    } event;
    struct {
        uint8_t count;
    } tap;
} keyrecord_t;

typedef struct {
    bool caps_lock;
} led_t;

#define ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(major, minor, patch)

#define CAPS_WORD_ENABLE

#define KC_A    0x04
#define KC_ENT  0x28
#define KC_ESC  0x29
#define KC_CAPS 0x39
#define KC_PENT 0x58
#define KC_LCTL 0xE0
#define KC_LSFT 0xE1
#define KC_LGUI 0xE3

#define MOD_BIT(code)  (1 << ((code) & 0x07))
#define MOD_MASK_SHIFT 0x22
#define MOD_MASK_SG    0xAA

#define C(kc)    (0x0100 | (kc))
#define S(kc)    (0x0200 | (kc))
#define RSFT(kc) (0x1200 | (kc))
#define IS_QK_MODS(code)              ((code) >= 0x0100 && (code) <= 0x1FFF)
#define QK_MODS_GET_MODS(kc)          (((kc) >> 8) & 0x1F)
#define QK_MODS_GET_BASIC_KEYCODE(kc) ((kc) & 0xFF)

#define RSFT_T(kc)            (0x3200 | (kc))
#define LT(layer, kc)         (0x4000 | (layer) << 8 | (kc))
#define IS_QK_MOD_TAP(code)   ((code) >= 0x2000 && (code) <= 0x3FFF)
#define IS_QK_LAYER_TAP(code) ((code) >= 0x4000 && (code) <= 0x4FFF)

#define SH_T(kc)               (0x5600 | (kc))
#define IS_QK_SWAP_HANDS(code) ((code) >= 0x5600 && (code) <= 0x56FF)

#define QK_GRAVE_ESCAPE 0x7C16

#define CAPS_MESSAGE 0x7E00

uint8_t  get_mods(void);
uint8_t  get_oneshot_mods(void);
uint16_t get_tap_keycode(uint16_t keycode);
uint16_t keycode_config(uint16_t keycode);
led_t    host_keyboard_led_state(void);
void     tap_code(uint8_t code);
void     caps_word_off(void);
bool     process_record_caps_message_kb(uint16_t keycode, keyrecord_t *record);
void     post_process_record_caps_message_kb(uint16_t keycode, keyrecord_t *record);
void     housekeeping_task_caps_message_kb(void);
