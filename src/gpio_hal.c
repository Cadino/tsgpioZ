#define _QNX_SOURCE

#include "gpio_hal.h"

#include <stdint.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#define GPIO_BANK_SIZE 0x1000
#define GPIO_DR   0x00
#define GPIO_GDIR 0x04
#define GPIO_PSR  0x08

static volatile uint32_t *gpio_map[GPIO_BANK_COUNT] = {0};

static const uintptr_t gpio_base_addr[GPIO_BANK_COUNT] = {
    0x0209C000, 0x020A0000, 0x020A4000,
    0x020A8000, 0x020AC000, 0x020B0000, 0x020B4000
};

int gpio_hal_init(void)
{
    int i;

    if (gpio_map[0])
        return 0;

    if (ThreadCtl(_NTO_TCTL_IO, NULL) == -1)
        return -1;
    
    for (i = 0; i < GPIO_BANK_COUNT; i++) {
        gpio_map[i] = (volatile uint32_t *)mmap_device_memory(
            NULL, GPIO_BANK_SIZE,
            PROT_READ | PROT_WRITE | PROT_NOCACHE,
            MAP_SHARED,
            gpio_base_addr[i]
        );
        if (gpio_map[i] == MAP_FAILED)
            return -2 - i;
    }
    return 0;
}

int gpio_hal_set_output(int bank, int bit)
{
    gpio_map[bank][GPIO_GDIR / 4] |= (1u << bit);
    return 0;
}

int gpio_hal_write(int bank, int bit, int value)
{
    if (value)
        gpio_map[bank][GPIO_DR / 4] |= (1u << bit);
    else
        gpio_map[bank][GPIO_DR / 4] &= ~(1u << bit);
    return 0;
}

int gpio_hal_read(int bank, int bit)
{
    return (gpio_map[bank][GPIO_PSR / 4] & (1u << bit)) ? 1 : 0;
}
