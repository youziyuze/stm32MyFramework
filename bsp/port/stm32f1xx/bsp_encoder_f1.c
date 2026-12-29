#include "bsp_encoder.h"
#include "tim.h"

bsp_err_t bsp_encoder_init(void)
{
    HAL_StatusTypeDef status;

    status = HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
    if (status != HAL_OK)
    {
        return bsp_err_from_hal_status((int)status);
    }

    return BSP_OK;
}

int16_t bsp_encoder_get_count(void)
{
    return (int16_t)__HAL_TIM_GET_COUNTER(&htim4);
}

void bsp_encoder_reset(void)
{
    __HAL_TIM_SET_COUNTER(&htim4, 0);
}
