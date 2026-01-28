#include <stdio.h>
#include <unistd.h>

#include "gpio_api.hpp"
#include "board_ts7970.h"

int main(void)
{
    if (gpioInit() != 0) {
        printf("GPIO init failed\n");
        return -1;
    }

    printf("Reading button (CTRL+C to exit)\n");

    while (1) {
        int val = digitalRead(TS7970_GPIO_HD2_3); /* ajusta ao botão real */
        printf("Button: %d\n", val);
        sleep(1);
    }

    return 0;
}
