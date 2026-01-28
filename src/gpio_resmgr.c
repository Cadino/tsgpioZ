#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>

#include "board_ts7970.h"

/* HAL */
int gpio_hal_init(void);
int gpio_hal_set_direction(int gpio_num, int direction);
int gpio_hal_write(int gpio_num, int value);
int gpio_hal_read(int gpio_num);

/* =============================== */
typedef struct {
    iofunc_attr_t attr;
    int gpio_num;
} gpio_attr_t;

/* =============================== */
int gpio_read(resmgr_context_t *ctp, io_read_t *msg, gpio_attr_t *attr)
{
    char buf[8];
    int value;
    int n;

    value = gpio_hal_read(attr->gpio_num);
    snprintf(buf, sizeof(buf), "%d\n", value);

    n = strlen(buf);
    resmgr_msgwrite(ctp, buf, n, 0);
    _IO_SET_READ_NBYTES(ctp, n);

    return EOK;
}

/* =============================== */
int gpio_write(resmgr_context_t *ctp, io_write_t *msg, gpio_attr_t *attr)
{
    char buf[8];
    int nbytes;
    int value;

    nbytes = resmgr_msgread(ctp, buf, sizeof(buf) - 1, sizeof(msg->i));
    if (nbytes <= 0)
        return EOK;

    buf[nbytes] = '\0';
    value = atoi(buf);

    gpio_hal_write(attr->gpio_num, value ? 1 : 0);

    _IO_SET_WRITE_NBYTES(ctp, nbytes);
    return EOK;
}

/* =============================== */
int main(void)
{
    dispatch_t *dpp;
    dispatch_context_t *ctp;
    resmgr_attr_t resmgr_attr;
    resmgr_connect_funcs_t connect_funcs;
    resmgr_io_funcs_t io_funcs;

    int id;
    int i;

    dpp = dispatch_create();
    if (!dpp)
        return EXIT_FAILURE;

    memset(&resmgr_attr, 0, sizeof(resmgr_attr));
    resmgr_attr.nparts_max = 1;
    resmgr_attr.msg_max_size = 2048;

    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs,
                     _RESMGR_IO_NFUNCS, &io_funcs);

    io_funcs.read  = gpio_read;
    io_funcs.write = gpio_write;

    if (gpio_hal_init() != 0)
        return EXIT_FAILURE;

    for (i = 0; i < ts7970_gpio_count; i++) {

        gpio_attr_t *attr = calloc(1, sizeof(gpio_attr_t));
        if (!attr)
            continue;

        iofunc_attr_init(&attr->attr, S_IFCHR | 0666, NULL, NULL);
        attr->gpio_num = ts7970_gpio_table[i].gpio_num;

        id = resmgr_attach(
            dpp,
            &resmgr_attr,
            ts7970_gpio_table[i].name,
            _FTYPE_ANY,
            0,
            &connect_funcs,
            &io_funcs,
            attr
        );

        if (id == -1)
            perror("resmgr_attach");
    }

    ctp = dispatch_context_alloc(dpp);

    while (1) {
        ctp = dispatch_block(ctp);
        dispatch_handler(ctp);
    }

    return EXIT_SUCCESS;
}
