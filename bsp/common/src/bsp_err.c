#include "bsp_err.h"

const char *bsp_err_str(bsp_err_t err)
{
    switch (err)
    {
    case BSP_OK:
        return "BSP_OK";
    case BSP_ERR_PARAM:
        return "BSP_ERR_PARAM";
    case BSP_ERR_NOT_INIT:
        return "BSP_ERR_NOT_INIT";
    case BSP_ERR_TIMEOUT:
        return "BSP_ERR_TIMEOUT";
    case BSP_ERR_BUSY:
        return "BSP_ERR_BUSY";
    case BSP_ERR_IO:
        return "BSP_ERR_IO";
    case BSP_ERR_DATA:
        return "BSP_ERR_DATA";
    case BSP_ERR_EMPTY:
        return "BSP_ERR_EMPTY";
    case BSP_ERR_FULL:
        return "BSP_ERR_FULL";
    case BSP_ERR_UNSUPPORTED:
        return "BSP_ERR_UNSUPPORTED";
    default:
        return "BSP_ERR_UNKNOWN";
    }
}

bsp_err_t bsp_err_from_hal_status(int status)
{
    switch (status)
    {
    case 0:
        return BSP_OK;
    case 1:
        return BSP_ERR_IO;
    case 2:
        return BSP_ERR_BUSY;
    case 3:
        return BSP_ERR_TIMEOUT;
    default:
        return BSP_ERR_IO;
    }
}
