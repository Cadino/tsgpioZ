#include "board_ts7970.h"

/* TABELA COMPLETA DA TS-7970 */
const ts7970_gpio_desc_t ts7970_gpio_table[] = {

    /* LEDs */
    { TS7970_LED_RED,    "red-led",    2,   GPIO_OUTPUT, 1 },
    { TS7970_LED_GREEN,  "green-led",  91,  GPIO_OUTPUT, 1 },
    { TS7970_LED_YELLOW, "yellow-led", 9,   GPIO_OUTPUT, 1 },
    { TS7970_LED_BLUE,   "blue-led",   121, GPIO_OUTPUT, 1 },

    /* USB / Power */
    { TS7970_GPIO_USB_HUB_RESET, "usb-hub-reset", 43, GPIO_OUTPUT, 0 },
    { TS7970_GPIO_SEL_DC_USB,    "sel-dc-usb",    145, GPIO_OUTPUT, 0 },
    { TS7970_GPIO_EN_USB_5V,     "en-usb-5v",     54, GPIO_OUTPUT, 0 },

    /* FPGA / IRQ */
    { TS7970_GPIO_FPGA_IRQ_0, "fpga-irq-0", 148, GPIO_INPUT, 0 },
    { TS7970_GPIO_FPGA_IRQ_1, "fpga-irq-1", 4,   GPIO_INPUT, 0 },

    /* JTAG FPGA */
    { TS7970_GPIO_JTAG_FPGA_TMS, "jtag-fpga-tms", 136, GPIO_INPUT, 0 },
    { TS7970_GPIO_JTAG_FPGA_TCK, "jtag-fpga-tck", 139, GPIO_INPUT, 0 },
    { TS7970_GPIO_JTAG_FPGA_TDO, "jtag-fpga-tdo", 140, GPIO_INPUT, 0 },
    { TS7970_GPIO_JTAG_FPGA_TDI, "jtag-fpga-tdi", 144, GPIO_INPUT, 0 },

    { TS7970_GPIO_GYRO_IRQ, "gyro-irq", 142, GPIO_INPUT, 0 },

    /* Modbus / CAN */
    { TS7970_GPIO_MODBUS_FAULT,  "modbus-fault", 57,  GPIO_INPUT,  0 },
    { TS7970_GPIO_EN_MODBUS_24V, "en-modbus-24v",51,  GPIO_OUTPUT, 0 },
    { TS7970_GPIO_EN_MODBUS_3V,  "en-modbus-3v", 122, GPIO_OUTPUT, 0 },
    { TS7970_GPIO_EN_RTC_PWR,    "en-rtc-pwr",   87,  GPIO_OUTPUT, 0 },
    { TS7970_GPIO_EN_CAN_1,      "en-can-1",     117, GPIO_OUTPUT, 0 },
    { TS7970_GPIO_EN_CAN_2,      "en-can-2",     191, GPIO_OUTPUT, 0 },

    /* HD1 */
    { TS7970_GPIO_HD1_7,  "hd1-7",  124, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD1_21, "hd1-21", 126, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD1_9,  "hd1-9",  127, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD1_14, "hd1-14", 133, GPIO_INPUT, 0 },

    /* HD2 */
    { TS7970_GPIO_HD2_3,  "hd2-3",  59, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_22, "hd2-22", 58, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_5,  "hd2-5",  55, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_12, "hd2-12", 132,GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_11, "hd2-11", 128,GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_10, "hd2-10", 61, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_2,  "hd2-2",  64, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_4,  "hd2-4",  65, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_6,  "hd2-6",  66, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_8,  "hd2-8",  67, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_7,  "hd2-7",  68, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_9,  "hd2-9",  69, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_13, "hd2-13", 70, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_15, "hd2-15", 71, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_16, "hd2-16", 72, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_17, "hd2-17", 73, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_14, "hd2-14", 74, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_24, "hd2-24", 75, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_21, "hd2-21", 76, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_19, "hd2-19", 77, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_20, "hd2-20", 78, GPIO_INPUT, 0 },
    { TS7970_GPIO_HD2_18, "hd2-18", 79, GPIO_INPUT, 0 },
};

const int ts7970_gpio_count = TS7970_GPIO_COUNT;
