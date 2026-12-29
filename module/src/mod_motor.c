#include "mod_motor.h"
#include "bsp_pwm.h"
#include "bsp_gpio.h"

#define MOD_MOTOR_DUTY_MAX 999

static void mod_motor_set_direction(mod_motor_id_t motor, int16_t duty)
{
    if (motor == MOD_MOTOR_A)
    {
        if (duty > 0)
        {
            bsp_gpio_set(BSP_GPIO_MOTOR_AIN1);
            bsp_gpio_reset(BSP_GPIO_MOTOR_AIN2);
        }
        else if (duty < 0)
        {
            bsp_gpio_reset(BSP_GPIO_MOTOR_AIN1);
            bsp_gpio_set(BSP_GPIO_MOTOR_AIN2);
        }
        else
        {
            bsp_gpio_reset(BSP_GPIO_MOTOR_AIN1);
            bsp_gpio_reset(BSP_GPIO_MOTOR_AIN2);
        }
    }
    else if (motor == MOD_MOTOR_B)
    {
        if (duty > 0)
        {
            bsp_gpio_set(BSP_GPIO_MOTOR_BIN1);
            bsp_gpio_reset(BSP_GPIO_MOTOR_BIN2);
        }
        else if (duty < 0)
        {
            bsp_gpio_reset(BSP_GPIO_MOTOR_BIN1);
            bsp_gpio_set(BSP_GPIO_MOTOR_BIN2);
        }
        else
        {
            bsp_gpio_reset(BSP_GPIO_MOTOR_BIN1);
            bsp_gpio_reset(BSP_GPIO_MOTOR_BIN2);
        }
    }
}

bsp_err_t mod_motor_init(void)
{
    bsp_err_t status;

    status = bsp_pwm_init();
    if (status != BSP_OK)
    {
        return status;
    }

    bsp_gpio_reset(BSP_GPIO_MOTOR_STBY);
    bsp_gpio_reset(BSP_GPIO_MOTOR_AIN1);
    bsp_gpio_reset(BSP_GPIO_MOTOR_AIN2);
    bsp_gpio_reset(BSP_GPIO_MOTOR_BIN1);
    bsp_gpio_reset(BSP_GPIO_MOTOR_BIN2);

    bsp_pwm_set_ch1(0);
    bsp_pwm_set_ch2(0);

    return BSP_OK;
}

void mod_motor_enable(uint8_t enable)
{
    bsp_gpio_write(BSP_GPIO_MOTOR_STBY, enable ? 1 : 0);
}

bsp_err_t mod_motor_set_duty(mod_motor_id_t motor, int16_t duty)
{
    uint16_t compare;

    if (motor >= MOD_MOTOR_COUNT)
    {
        return BSP_ERR_PARAM;
    }

    if (duty > MOD_MOTOR_DUTY_MAX)
    {
        duty = MOD_MOTOR_DUTY_MAX;
    }
    else if (duty < -MOD_MOTOR_DUTY_MAX)
    {
        duty = -MOD_MOTOR_DUTY_MAX;
    }

    mod_motor_set_direction(motor, duty);

    compare = (uint16_t)(duty < 0 ? -duty : duty);

    if (motor == MOD_MOTOR_A)
    {
        bsp_pwm_set_ch1(compare);
    }
    else
    {
        bsp_pwm_set_ch2(compare);
    }

    return BSP_OK;
}

bsp_err_t mod_motor_stop(mod_motor_id_t motor)
{
    return mod_motor_set_duty(motor, 0);
}
