#include "bsp_tick.h"
#include "tim.h"

static volatile uint32_t s_tick = 0;

bsp_err_t bsp_tick_init(void)
{
    HAL_StatusTypeDef status;

    s_tick = 0;

    status = HAL_TIM_Base_Start_IT(&htim3);
    if (status != HAL_OK)
    {
        return bsp_err_from_hal_status((int)status);
    }

    return BSP_OK;
}

uint32_t bsp_tick_get(void)
{
    return s_tick;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3)
    {
        s_tick++;
    }
}
