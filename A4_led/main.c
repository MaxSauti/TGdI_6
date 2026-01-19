#include <stdio.h>
#include "bcm2835.h"

#define LED_PIN RPI_BPLUS_GPIO_J8_12   // BCM 18

int main() {
    if (!bcm2835_init()) {
        printf("Init failed\n");
        return 1;
    }

    bcm2835_gpio_fsel(LED_PIN, BCM2835_GPIO_FSEL_OUTP);

    while (1) {
        bcm2835_gpio_set(LED_PIN);   // LED an
        bcm2835_delay(500);          // 500 ms
        bcm2835_gpio_clr(LED_PIN);   // LED aus
        bcm2835_delay(500);
    }

    bcm2835_close();
    return 0;
}
