#include "bsp_tick.h"
#include "tim.h"

static volatile uint32_t s_tick = 0;

bsp_err_t bsp_tick_init(void)
{
    s_tick = 0;

    if (HAL_TIM_Base_Start_IT(&htim6) != HAL_OK)
    {
        return BSP_ERR_IO;
    }

    return BSP_OK;
}

uint32_t bsp_tick_get(void)
{
    return s_tick;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
    {
        s_tick++;
    }
}
