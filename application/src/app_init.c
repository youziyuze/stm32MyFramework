#include "app.h"
#include "bsp_can.h"
#include "bsp_log.h"
#include "bsp_tick.h"
#include "bsp_uart.h"
#include "mod_encoder.h"
#include "mod_gray.h"
#include "mod_motor.h"
#include "mod_oled.h"

bsp_err_t app_init(void)
{
    bsp_err_t err;

    err = bsp_tick_init();
    if (err != BSP_OK)
    {
        BSP_LOG_ERROR("TIM3", err);
        return err;
    }

    err = mod_motor_init();
    if (err != BSP_OK)
    {
        BSP_LOG_ERROR("MOTOR", err);
        return err;
    }

    err = mod_encoder_init();
    if (err != BSP_OK)
    {
        BSP_LOG_ERROR("ENCODER", err);
        return err;
    }

    err = mod_gray_init();
    if (err != BSP_OK)
    {
        BSP_LOG_ERROR("GRAY", err);
        return err;
    }

    err = bsp_can_init();
    if (err != BSP_OK)
    {
        BSP_LOG_ERROR("CAN", err);
        return err;
    }

    err = mod_oled_init();
    if (err != BSP_OK)
    {
        BSP_LOG_ERROR("OLED", err);
        return err;
    }

    app_set_state(APP_STATE_IDLE);

    err = mod_oled_show_string(0, 0, "APP READY");
    if (err != BSP_OK)
    {
        BSP_LOG_ERROR("OLED", err);
        return err;
    }

    err = bsp_uart_write((const uint8_t *)"app ready\r\n", 11);
    if (err != BSP_OK)
    {
        BSP_LOG_ERROR("UART", err);
        return err;
    }

    return BSP_OK;
}
