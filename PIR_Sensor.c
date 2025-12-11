#include <stdio.h>
#include "pico/stdlib.h"

const uint PIR_PIN    = 16;   // PIR sensor output
const uint LED_PIN    = 15;   // LED
const uint BUZZER_PIN = 14;   // Buzzer

// How long to keep alarm active after last detected motion (ms)
const uint32_t MOTION_TIMEOUT_MS = 5000;   // 5 seconds
const uint32_t BLINK_DELAY_MS    = 150;    // blink/beep speed when active
const uint32_t IDLE_DELAY_MS     = 50;     // loop delay when idle

int main() {
    stdio_init_all();

    // --- Pin setup ---
    gpio_init(PIR_PIN);
    gpio_set_dir(PIR_PIN, GPIO_IN);
    gpio_pull_down(PIR_PIN);          // matches INPUT with pull-down

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);

    gpio_init(BUZZER_PIN);
    gpio_set_dir(BUZZER_PIN, GPIO_OUT);
    gpio_put(BUZZER_PIN, 0);

    uint32_t last_motion_time = 0;
    bool led_state = false;
    bool buzzer_state = false;

    while (true) {
        // Check PIR sensor
        if (gpio_get(PIR_PIN)) {
            // Motion detected
            printf("ALARM! Motion detected!\n");
            last_motion_time = to_ms_since_boot(get_absolute_time());
        }

        uint32_t now = to_ms_since_boot(get_absolute_time());

        if (now - last_motion_time < MOTION_TIMEOUT_MS) {
            // Alarm active: blink LED and beep buzzer
            led_state = !led_state;
            buzzer_state = !buzzer_state;

            gpio_put(LED_PIN, led_state);
            gpio_put(BUZZER_PIN, buzzer_state);

            sleep_ms(BLINK_DELAY_MS);
        } else {
            // No recent motion: make sure everything is off
            if (led_state || buzzer_state) {
                led_state = false;
                buzzer_state = false;
                gpio_put(LED_PIN, 0);
                gpio_put(BUZZER_PIN, 0);
            }
            sleep_ms(IDLE_DELAY_MS);
        }
    }

    return 0;   // never reached
}
