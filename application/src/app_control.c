#include "app.h"
#include "app_internal.h"
#include "mod_gray.h"
#include "mod_motor.h"

#define APP_MOTOR_BASE_DUTY 300
#define APP_STEER_DIVISOR 100

static int16_t app_limit_duty(int32_t duty)
{
    if (duty > 999)
    {
        return 999;
    }

    if (duty < -999)
    {
        return -999;
    }

    return (int16_t)duty;
}

bsp_err_t app_control_10ms(void)
{
    int32_t position;
    int32_t steer;
    bsp_err_t err;

    if (app_get_state() != APP_STATE_RUN)
    {
        (void)mod_motor_stop(MOD_MOTOR_A);
        (void)mod_motor_stop(MOD_MOTOR_B);
        mod_motor_enable(0);
        return BSP_OK;
    }

    err = mod_gray_get_position(&position);
    if (err != BSP_OK)
    {
        (void)mod_motor_stop(MOD_MOTOR_A);
        (void)mod_motor_stop(MOD_MOTOR_B);
        mod_motor_enable(0);
        return err;
    }

    steer = position / APP_STEER_DIVISOR;

    mod_motor_enable(1);

    err = mod_motor_set_duty(MOD_MOTOR_A,
                             app_limit_duty((int32_t)APP_MOTOR_BASE_DUTY + steer));
    if (err != BSP_OK)
    {
        return err;
    }

    err = mod_motor_set_duty(MOD_MOTOR_B,
                             app_limit_duty((int32_t)APP_MOTOR_BASE_DUTY - steer));
    if (err != BSP_OK)
    {
        return err;
    }

    return BSP_OK;
}
