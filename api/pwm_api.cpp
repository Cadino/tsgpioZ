#include "pwm_api.hpp"
#include "gpio_api.hpp"
#include <time.h>

#define PWM_FREQ_HZ   1000
#define PWM_PERIOD_NS (1000000000 / PWM_FREQ_HZ)

void analogWrite(int id, int duty)
{
    if (duty <= 0) {
        digitalWrite(id, 0);
        return;
    }
    if (duty >= 255) {
        digitalWrite(id, 1);
        return;
    }

    int on = (PWM_PERIOD_NS * duty) / 255;
    int off = PWM_PERIOD_NS - on;

    struct timespec ts;

    digitalWrite(id, 1);
    ts.tv_sec = 0;
    ts.tv_nsec = on;
    nanosleep(&ts, NULL);

    digitalWrite(id, 0);
    ts.tv_nsec = off;
    nanosleep(&ts, NULL);
}
