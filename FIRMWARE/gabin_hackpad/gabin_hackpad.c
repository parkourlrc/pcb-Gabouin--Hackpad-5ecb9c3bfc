#include "quantum.h"

#define ENC_BTN_PIN GP3
#define ENC_BTN_KEYCODE KC_MUTE

void keyboard_post_init_kb(void) {
    gpio_set_pin_input_high(ENC_BTN_PIN);
    keyboard_post_init_user();
}

void matrix_scan_kb(void) {
    static bool     pressed     = false;
    static uint16_t last_change = 0;

    if (timer_elapsed(last_change) > 5) {
        bool now = !gpio_read_pin(ENC_BTN_PIN);
        if (now != pressed) {
            pressed     = now;
            last_change = timer_read();
            if (now) {
                register_code(ENC_BTN_KEYCODE);
            } else {
                unregister_code(ENC_BTN_KEYCODE);
            }
        }
    }
    matrix_scan_user();
}
