#include "bcm2835.h"
#include <stdio.h>
#include <stdint.h>

#define LM75_ADDR 0x48
#define LED_PIN RPI_BPLUS_GPIO_J8_12

int main() {
    if (!bcm2835_init()) {
        printf("Init failed\n");
        return 1;
    }

    bcm2835_gpio_fsel(LED_PIN, BCM2835_GPIO_FSEL_OUTP);

    if (!bcm2835_i2c_begin()) {
        printf("I2C init failed\n");
        return 1;
    }

    bcm2835_i2c_setSlaveAddress(LM75_ADDR);
    bcm2835_i2c_setClockDivider(BCM2835_I2C_CLOCK_DIVIDER_2500); // 100 kHz

    char buf[2];

    while (1) {
        bcm2835_i2c_read(buf, 2);

        int16_t raw = ((int16_t)buf[0] << 8) | buf[1];
        raw >>= 5; // 11-bit Wert

        float temp = raw * 0.125f;

        printf("Temperatur: %.3f °C\n", temp);

        if (temp < 0.0f)
            bcm2835_gpio_set(LED_PIN);
        else
            bcm2835_gpio_clr(LED_PIN);

        bcm2835_delay(1000);
    }

    bcm2835_i2c_end();
    bcm2835_close();
    return 0;
}