#include "bsp_pwm.h"
#include "tim.h"

bsp_err_t bsp_pwm_init(void)
{
    HAL_StatusTypeDef status;

    status = HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    if (status != HAL_OK)
    {
        return bsp_err_from_hal_status((int)status);
    }

    status = HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
    if (status != HAL_OK)
    {
        return bsp_err_from_hal_status((int)status);
    }

    return BSP_OK;
}

void bsp_pwm_set_ch1(uint16_t compare)
{
    if (compare > 999)
    {
        compare = 999;
    }

    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, compare);
}

void bsp_pwm_set_ch2(uint16_t compare)
{
    if (compare > 999)
    {
        compare = 999;
    }

    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, compare);
}
