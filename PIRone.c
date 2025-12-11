#include <stdio.h>
#include <stdbool.h>
#include "pico/stdlib.h"

#define PIR_PIN 16
#define LED_PIN 15
#define BUZZER_PIN 14

int main() {
    stdio_init_all();

    gpio_init(PIR_PIN);
    gpio_set_dir(PIR_PIN, GPIO_IN);
    gpio_pull_down(PIR_PIN);

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);

    gpio_init(BUZZER_PIN);
    gpio_set_dir(BUZZER_PIN, GPIO_OUT);
    gpio_put(BUZZER_PIN, 0);

    int lastMotion = 0;
    int timeout = 5000;

    while (true) {
        bool motion = gpio_get(PIR_PIN);

        if (motion) {
            printf("ALARM! Motion detected!\n");
            lastMotion = to_ms_since_boot(get_absolute_time());
        }

        int now = to_ms_since_boot(get_absolute_time());

        if ((now - lastMotion) < timeout) {
            gpio_put(LED_PIN, 1);
            gpio_put(BUZZER_PIN, 1);
            sleep_ms(200);
            gpio_put(LED_PIN, 0);
            gpio_put(BUZZER_PIN, 0);
            sleep_ms(200);
        } else {
            gpio_put(LED_PIN, 0);
            gpio_put(BUZZER_PIN, 0);
            sleep_ms(200);
        }
    }
}
