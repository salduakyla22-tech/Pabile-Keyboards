#include QMK_KEYBOARD_H

enum custom_keycodes {
    NATURAL_TOGGLE = QK_KB_0
};

static bool natural_active = false;
static uint32_t next_action_timer = 0;
static uint32_t next_delay = 5000;
static uint8_t step_index = 0;

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_P4,   KC_P5,   KC_P6,
        KC_P1,   KC_P2,   NATURAL_TOGGLE)
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU) }
};
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == NATURAL_TOGGLE && record->event.pressed) {
        natural_active = !natural_active;
        if (natural_active) {
            tap_code(KC_LSFT);
            next_delay = 15000;
            next_action_timer = timer_read32();
        }
        return false;
    }
    return true;
}

void matrix_scan_user(void) {
    if (!natural_active) return;

    if (timer_elapsed32(next_action_timer) >= next_delay) {
        next_action_timer = timer_read32();
        uint16_t jitter = (timer_read32() % 25000);

        switch (step_index) {
            case 0:
                register_code(KC_LCTL);
                tap_code(KC_TAB);
                unregister_code(KC_LCTL);
                next_delay = 3500 + (timer_read32() % 2000);
                break;
            case 1:
                tap_code(KC_MS_WH_DOWN);
                wait_ms(400);
                tap_code(KC_MS_WH_UP);
                next_delay = 48000 + jitter;
                break;
            case 2:
                tap_code(KC_F15);
                wait_ms(300);
                tap_code(KC_F16);
                next_delay = 62000 + jitter;
                break;
            case 3:
                tap_code(KC_MS_LEFT);
                tap_code(KC_MS_LEFT);
                wait_ms(350);
                tap_code(KC_MS_RIGHT);
                tap_code(KC_MS_RIGHT);
                next_delay = 55000 + jitter;
                break;
            case 4:
                register_code(KC_LCTL);
                register_code(KC_LSFT);
                tap_code(KC_TAB);
                unregister_code(KC_LSFT);
                unregister_code(KC_LCTL);
                next_delay = 51000 + jitter;
                break;
            case 5:
                tap_code(KC_LSFT);
                next_delay = 68000 + jitter;
                break;
        }
        step_index = (step_index + 1) % 6;
    }
}
