#include "bcm2835.h"
#include <stdio.h>

#define PWM_PIN RPI_BPLUS_GPIO_J8_12
#define PWM_CHANNEL 0
#define RANGE 1024

int main() {
    if (!bcm2835_init()) {
        printf("Init failed\n");
        return 1;
    }

    bcm2835_gpio_fsel(PWM_PIN, BCM2835_GPIO_FSEL_ALT5);

    bcm2835_pwm_set_clock(BCM2835_PWM_CLOCK_DIVIDER_16);
    bcm2835_pwm_set_mode(PWM_CHANNEL, 1, 1);
    bcm2835_pwm_set_range(PWM_CHANNEL, RANGE);

    while (1) {
        for (int i = 0; i < RANGE; i++) {
            bcm2835_pwm_set_data(PWM_CHANNEL, i);
            bcm2835_delay(1);
        }
        for (int i = RANGE; i >= 0; i--) {
            bcm2835_pwm_set_data(PWM_CHANNEL, i);
            bcm2835_delay(1);
        }
    }

    bcm2835_close();
    return 0;
}