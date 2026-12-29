#ifndef BSP_ERR_H
#define BSP_ERR_H

#include <stdint.h>

typedef enum
{
    BSP_OK = 0,
    BSP_ERR_PARAM,
    BSP_ERR_NOT_INIT,
    BSP_ERR_TIMEOUT,
    BSP_ERR_BUSY,
    BSP_ERR_IO,
    BSP_ERR_DATA,
    BSP_ERR_EMPTY,
    BSP_ERR_FULL,
    BSP_ERR_UNSUPPORTED
} bsp_err_t;

const char *bsp_err_str(bsp_err_t err);
bsp_err_t bsp_err_from_hal_status(int status);

#endif
