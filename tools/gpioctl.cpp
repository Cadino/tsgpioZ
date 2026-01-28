#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "gpio_api.hpp"
#include "pwm_api.hpp"
#include "board_ts7970.h"

static const ts7970_gpio_desc_t* find_by_name(const char *name)
{
    for (int i = 0; i < ts7970_gpio_count; i++) {
        if (strcmp(ts7970_gpio_table[i].name, name) == 0)
            return &ts7970_gpio_table[i];
    }
    return 0;
}

static void usage(void)
{
    printf(
        "gpioctl <command> <pin> [value]\n"
        "  list\n"
        "  set <pin> <0|1>\n"
        "  get <pin>\n"
        "  pwm <pin> <0-255>\n"
    );
}

int main(int argc, char *argv[])
{
    if (gpioInit() != 0) {
        printf("gpioctl: gpioInit failed\n");
        return -1;
    }

    if (argc < 2) {
        usage();
        return -1;
    }

    if (strcmp(argv[1], "list") == 0) {
        for (int i = 0; i < ts7970_gpio_count; i++) {
            printf("%s (GPIO %d)\n",
                   ts7970_gpio_table[i].name,
                   ts7970_gpio_table[i].gpio);
        }
        return 0;
    }

    if (argc < 3) {
        usage();
        return -1;
    }

    const ts7970_gpio_desc_t *g = find_by_name(argv[2]);
    if (!g) {
        printf("Unknown pin\n");
        return -1;
    }

    if (strcmp(argv[1], "set") == 0) {
        digitalWrite(g->id, atoi(argv[3]));
        return 0;
    }

    if (strcmp(argv[1], "get") == 0) {
        printf("%d\n", digitalRead(g->id));
        return 0;
    }

    if (strcmp(argv[1], "pwm") == 0) {
        analogWrite(g->id, atoi(argv[3]));
        return 0;
    }

    usage();
    return -1;
}
