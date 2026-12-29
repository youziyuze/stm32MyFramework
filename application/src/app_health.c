#include "app.h"
#include "app_internal.h"
#include "bsp_log.h"
#include "mod_gray.h"

bsp_err_t app_health_100ms(void)
{
    uint16_t raw[8];
    bsp_err_t err;

    if (app_get_state() != APP_STATE_RUN)
    {
        return BSP_OK;
    }

    err = mod_gray_get(raw);
    if (err != BSP_OK)
    {
        app_set_state(APP_STATE_FAULT);
        BSP_LOG_ERROR("GRAY", err);
        return err;
    }

    return BSP_OK;
}
