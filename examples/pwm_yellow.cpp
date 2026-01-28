#include "gpio_api.hpp"
#include "pwm_api.hpp"
#include "board_ts7970.h"

#include <unistd.h>

int main(void)
{
    /* Inicializa GPIO / HAL */
    if (gpioInit() != 0)
        return -1;

    /* Configura LED amarelo como saída */
    pinMode(TS7970_LED_YELLOW);

    /* Fade contínuo */
    while (1) {

        /* Aumenta brilho */
        for (int duty = 0; duty <= 255; duty += 5) {
            analogWrite(TS7970_LED_YELLOW, duty);
            usleep(10000);   // controla a velocidade do fade
        }

        /* Diminui brilho */
        for (int duty = 255; duty >= 0; duty -= 5) {
            analogWrite(TS7970_LED_YELLOW, duty);
            usleep(10000);
        }
    }

    return 0;
}
