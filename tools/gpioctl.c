#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "board_ts7970.h"
#include "gpio_api.hpp"
#include "pwm_api.hpp"

/* =========================================================
 * Helpers
 * ========================================================= */

static const ts7970_gpio_desc_t* find_by_name(const char *name)
{
    int i;
    for (i = 0; i < ts7970_gpio_count; i++) {
        if (strcmp(ts7970_gpio_table[i].name, name) == 0)
            return &ts7970_gpio_table[i];
    }
    return NULL;
}

static void usage(void)
{
    printf(
        "gpioctl <command> <pin> [value]\n\n"
        "Commands:\n"
        "  list\n"
        "  set <pin> <0|1>\n"
        "  get <pin>\n"
        "  pwm <pin> <0-255>\n\n"
        "Examples:\n"
        "  gpioctl list\n"
        "  gpioctl set green-led 1\n"
        "  gpioctl get modbus-fault\n"
        "  gpioctl pwm yellow-led 128\n"
    );
}

/* =========================================================
 * Main
 * ========================================================= */

int main(int argc, char *argv[])
{
    if (argc < 2) {
        usage();
        return -1;
    }

    if (gpioInit() != 0) {
        fprintf(stderr, "gpioctl: gpioInit failed\n");
        return -1;
    }

    /* ---------------- list ---------------- */
    if (strcmp(argv[1], "list") == 0) {

        printf("Available GPIOs:\n");
        printf("---------------------------------------------\n");
        int i;
        for (i = 0; i < ts7970_gpio_count; i++) {
            const ts7970_gpio_desc_t *g = &ts7970_gpio_table[i];

            printf("%-16s GPIO=%-4d %s %s\n",
                   g->name,
                   g->gpio,
                   g->dir == GPIO_OUTPUT ? "OUT" : "IN ",
                   g->active_low ? "active-low" : "active-high");
        }
        return 0;
    }

    /* from here, need pin */
    if (argc < 3) {
        usage();
        return -1;
    }

    const ts7970_gpio_desc_t *g = find_by_name(argv[2]);
    if (!g) {
        fprintf(stderr, "gpioctl: unknown pin '%s'\n", argv[2]);
        return -1;
    }

    /* configure output if needed */
    if (g->dir == GPIO_OUTPUT)
        pinMode(g->id);

    /* ---------------- set ---------------- */
    if (strcmp(argv[1], "set") == 0) {

        if (argc < 4) {
            fprintf(stderr, "gpioctl: missing value\n");
            return -1;
        }

        int v = atoi(argv[3]);
        if (v != 0 && v != 1) {
            fprintf(stderr, "gpioctl: value must be 0 or 1\n");
            return -1;
        }

        if (g->dir != GPIO_OUTPUT) {
            fprintf(stderr, "gpioctl: pin '%s' is not OUTPUT\n", g->name);
            return -1;
        }

        digitalWrite(g->id, v);
        return 0;
    }

    /* ---------------- get ---------------- */
    if (strcmp(argv[1], "get") == 0) {
        int v = digitalRead(g->id);
        printf("%d\n", v);
        return 0;
    }

    /* ---------------- pwm ---------------- */
    if (strcmp(argv[1], "pwm") == 0) {

        if (argc < 4) {
            fprintf(stderr, "gpioctl: missing duty\n");
            return -1;
        }

        int duty = atoi(argv[3]);
        if (duty < 0 || duty > 255) {
            fprintf(stderr, "gpioctl: duty must be 0-255\n");
            return -1;
        }

        if (g->dir != GPIO_OUTPUT) {
            fprintf(stderr, "gpioctl: pin '%s' is not OUTPUT\n", g->name);
            return -1;
        }

        analogWrite(g->id, duty);
        return 0;
    }

    fprintf(stderr, "gpioctl: unknown command '%s'\n", argv[1]);
    usage();
    return -1;
}
