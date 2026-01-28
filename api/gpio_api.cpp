#include "gpio_api.hpp"
#include "gpio_hal.h"
#include "board_ts7970.h"

static int initialized = 0;

int gpioInit(void)
{
    if (initialized)
        return 0;

    if (gpio_hal_init() != 0)
        return -1;

    initialized = 1;
    return 0;
}

void pinMode(int id)
{
    const auto &g = ts7970_gpio_table[id];
    if (g.dir == GPIO_OUTPUT) {
        gpio_hal_set_output(
            gpio_bank(g.gpio),
            gpio_bit(g.gpio)
        );
    }
}

void digitalWrite(int id, int value)
{
    const auto &g = ts7970_gpio_table[id];
    int v = g.active_low ? !value : value;

    gpio_hal_write(
        gpio_bank(g.gpio),
        gpio_bit(g.gpio),
        v
    );
}

int digitalRead(int id)
{
    const auto &g = ts7970_gpio_table[id];
    int v = gpio_hal_read(
        gpio_bank(g.gpio),
        gpio_bit(g.gpio)
    );
    return g.active_low ? !v : v;
}
