#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>

#define GPIO_BANK_COUNT 7

int gpio_hal_init(void);

int gpio_hal_set_output(int bank, int bit);
int gpio_hal_write(int bank, int bit, int value);
int gpio_hal_read(int bank, int bit);

#ifdef __cplusplus
}
#endif
