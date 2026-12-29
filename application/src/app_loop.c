#include "app.h"
#include "app_internal.h"
#include "bsp_err.h"
#include "bsp_log.h"
#include "bsp_tick.h"
#include "mod_encoder.h"
#include "mod_gray.h"
#include "mod_motor.h"

static app_state_t s_app_state = APP_STATE_IDLE;

void app_set_state(app_state_t state)
{
    if (state > APP_STATE_FAULT)
    {
        return;
    }

    s_app_state = state;

    if (state != APP_STATE_RUN)
    {
        (void)mod_motor_stop(MOD_MOTOR_A);
        (void)mod_motor_stop(MOD_MOTOR_B);
        mod_motor_enable(0);
    }
}

app_state_t app_get_state(void)
{
    return s_app_state;
}

void app_loop(void)
{
    static uint32_t last_1ms = 0;
    static uint32_t last_5ms = 0;
    static uint32_t last_10ms = 0;
    static uint32_t last_100ms = 0;
    static uint32_t last_200ms = 0;

    uint32_t now = bsp_tick_get();
    bsp_err_t err;

    if ((uint32_t)(now - last_1ms) >= 1u)
    {
        last_1ms = now;
        mod_encoder_update();
    }

    if ((uint32_t)(now - last_5ms) >= 5u)
    {
        last_5ms = now;
        err = mod_gray_process();
        if (err == BSP_ERR_DATA)
        {
            BSP_LOG_ERROR("GRAY", err);
        }
    }

    if ((uint32_t)(now - last_10ms) >= 10u)
    {
        last_10ms = now;
        err = app_control_10ms();
        if (err != BSP_OK && err != BSP_ERR_EMPTY)
        {
            BSP_LOG_ERROR("CONTROL", err);
        }
    }

    if ((uint32_t)(now - last_100ms) >= 100u)
    {
        last_100ms = now;

        err = app_comm_100ms();
        if (err != BSP_OK)
        {
            BSP_LOG_ERROR("COMM", err);
        }

        err = app_health_100ms();
        if (err != BSP_OK)
        {
            BSP_LOG_ERROR("HEALTH", err);
        }
    }

    if ((uint32_t)(now - last_200ms) >= 200u)
    {
        last_200ms = now;
        err = app_display_200ms();
        if (err != BSP_OK)
        {
            BSP_LOG_ERROR("DISPLAY", err);
        }
    }
}
