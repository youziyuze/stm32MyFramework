#include "mod_encoder.h"
#include "bsp_encoder.h"
#include "bsp_tick.h"

static int16_t s_last_count = 0;
static int32_t s_speed_cps = 0;
static uint32_t s_last_tick = 0;

bsp_err_t mod_encoder_init(void)
{
    bsp_err_t status;

    status = bsp_encoder_init();
    if (status != BSP_OK)
    {
        return status;
    }

    s_last_count = 0;
    s_speed_cps = 0;
    s_last_tick = bsp_tick_get();

    return BSP_OK;
}

void mod_encoder_update(void)
{
    uint32_t now = bsp_tick_get();
    int32_t dt = (int32_t)(now - s_last_tick);
    int16_t count = bsp_encoder_get_count();

    if (dt >= 10)
    {
        int16_t delta = (int16_t)(count - s_last_count);

        s_speed_cps = ((int32_t)delta * 1000) / dt;
        s_last_count = count;
        s_last_tick = now;
    }
}

int16_t mod_encoder_get_count(void)
{
    return bsp_encoder_get_count();
}

int32_t mod_encoder_get_speed_cps(void)
{
    return s_speed_cps;
}

void mod_encoder_reset(void)
{
    bsp_encoder_reset();

    s_last_count = 0;
    s_speed_cps = 0;
    s_last_tick = bsp_tick_get();
}
