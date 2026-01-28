#ifndef BOARD_TS7970_H
#define BOARD_TS7970_H

/* Direção do GPIO */
typedef enum {
    GPIO_INPUT  = 0,
    GPIO_OUTPUT = 1
} gpio_dir_t;

/* IDs simbólicos */
typedef enum {
    TS7970_LED_RED = 0,
    TS7970_LED_GREEN,
    TS7970_LED_YELLOW,
    TS7970_LED_BLUE,

    TS7970_GPIO_USB_HUB_RESET,
    TS7970_GPIO_SEL_DC_USB,
    TS7970_GPIO_EN_USB_5V,

    TS7970_GPIO_FPGA_IRQ_0,
    TS7970_GPIO_FPGA_IRQ_1,

    TS7970_GPIO_JTAG_FPGA_TMS,
    TS7970_GPIO_JTAG_FPGA_TCK,
    TS7970_GPIO_JTAG_FPGA_TDO,
    TS7970_GPIO_JTAG_FPGA_TDI,

    TS7970_GPIO_GYRO_IRQ,

    TS7970_GPIO_MODBUS_FAULT,
    TS7970_GPIO_EN_MODBUS_24V,
    TS7970_GPIO_EN_MODBUS_3V,

    TS7970_GPIO_EN_RTC_PWR,
    TS7970_GPIO_EN_CAN_1,
    TS7970_GPIO_EN_CAN_2,

    /* HD1 */
    TS7970_GPIO_HD1_7,
    TS7970_GPIO_HD1_21,
    TS7970_GPIO_HD1_9,
    TS7970_GPIO_HD1_14,

    /* HD2 */
    TS7970_GPIO_HD2_3,
    TS7970_GPIO_HD2_22,
    TS7970_GPIO_HD2_5,
    TS7970_GPIO_HD2_12,
    TS7970_GPIO_HD2_11,
    TS7970_GPIO_HD2_10,
    TS7970_GPIO_HD2_2,
    TS7970_GPIO_HD2_4,
    TS7970_GPIO_HD2_6,
    TS7970_GPIO_HD2_8,
    TS7970_GPIO_HD2_7,
    TS7970_GPIO_HD2_9,
    TS7970_GPIO_HD2_13,
    TS7970_GPIO_HD2_15,
    TS7970_GPIO_HD2_16,
    TS7970_GPIO_HD2_17,
    TS7970_GPIO_HD2_14,
    TS7970_GPIO_HD2_24,
    TS7970_GPIO_HD2_21,
    TS7970_GPIO_HD2_19,
    TS7970_GPIO_HD2_20,
    TS7970_GPIO_HD2_18,

    TS7970_GPIO_COUNT,
    TS7970_GPIO_MAX
} ts7970_gpio_id_t;

/* Descritor completo */
typedef struct {
    ts7970_gpio_id_t id;
    const char *name;
    int gpio;          /* GPIO global (doc TS-7970) */
    gpio_dir_t dir;
    int active_low;
} ts7970_gpio_desc_t;

extern const ts7970_gpio_desc_t ts7970_gpio_table[];
extern const int ts7970_gpio_count;

/* Helpers */
static inline int gpio_bank(int gpio) { return gpio / 32; }
static inline int gpio_bit(int gpio)  { return gpio % 32; }

#endif
