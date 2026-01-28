#include "gpio_api.hpp"
#include "board_ts7970.h"
#include <unistd.h>

int main(void)
{
    gpioInit();
    pinMode(TS7970_LED_GREEN);

    while (1) {
        digitalWrite(TS7970_LED_GREEN, 1);
        sleep(1);
        digitalWrite(TS7970_LED_GREEN, 0);
        sleep(1);
    }
}
