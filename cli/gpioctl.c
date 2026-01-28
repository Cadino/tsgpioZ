#include "gpio_api.hpp"
#include <cstring>
#include <cstdlib>
#include <fcntl.h>
#include <unistd.h>

static int ser1 = -1;

static void log(const char *s)
{
    if (ser1 < 0)
        ser1 = open("/dev/ser1", O_WRONLY);
    if (ser1 >= 0)
        write(ser1, s, strlen(s));
}

static ts7970_gpio_id_t parse(const char *n)
{
    if (!strcmp(n,"red"))    return TS7970_LED_RED;
    if (!strcmp(n,"green"))  return TS7970_LED_GREEN;
    if (!strcmp(n,"yellow")) return TS7970_LED_YELLOW;
    if (!strcmp(n,"blue"))   return TS7970_LED_BLUE;
    return TS7970_GPIO_MAX;
}

int main(int argc, char **argv)
{
    log("\n[gpioctl]\n");

    if (argc < 3) {
        log("uso: gpioctl set|get <red|green|yellow|blue> [0|1]\n");
        return -1;
    }

    if (!GPIO::init()) {
        log("erro: gpio init\n");
        return -1;
    }

    auto pin = parse(argv[2]);
    if (pin == TS7970_GPIO_MAX) {
        log("erro: pino invalido\n");
        return -1;
    }

    if (!strcmp(argv[1], "set")) {
        int v = atoi(argv[3]);
        GPIO::pinMode(pin, GPIO::OUTPUT);
        GPIO::digitalWrite(pin, v ? GPIO::HIGH : GPIO::LOW);
        log("ok\n");
    }
    else if (!strcmp(argv[1], "get")) {
        GPIO::pinMode(pin, GPIO::INPUT);
        int v = GPIO::digitalRead(pin);
        log(v ? "1\n" : "0\n");
    }
    else {
        log("erro: comando\n");
    }

    return 0;
}
