#include "bsp_i2c.h"
#include "i2c.h"

#include <stddef.h>

static volatile uint8_t s_i2c_busy = 0;
static volatile bsp_err_t s_i2c_status = BSP_OK;

static void bsp_i2c_complete(bsp_err_t status)
{
    s_i2c_status = status;
    s_i2c_busy = 0;
}

bsp_err_t bsp_i2c_write(uint8_t address,
                        const uint8_t *data,
                        uint16_t len,
                        uint32_t timeout)
{
    if (data == NULL && len > 0)
    {
        return BSP_ERR_PARAM;
    }

    return bsp_err_from_hal_status((int)HAL_I2C_Master_Transmit(&hi2c2,
                                                                (uint16_t)(address << 1),
                                                                (uint8_t *)data,
                                                                len,
                                                                timeout));
}

bsp_err_t bsp_i2c_read(uint8_t address,
                       uint8_t *data,
                       uint16_t len,
                       uint32_t timeout)
{
    if (data == NULL && len > 0)
    {
        return BSP_ERR_PARAM;
    }

    return bsp_err_from_hal_status((int)HAL_I2C_Master_Receive(&hi2c2,
                                                               (uint16_t)(address << 1),
                                                               data,
                                                               len,
                                                               timeout));
}

bsp_err_t bsp_i2c_mem_write(uint8_t address,
                            uint16_t mem_address,
                            uint16_t mem_address_size,
                            const uint8_t *data,
                            uint16_t len,
                            uint32_t timeout)
{
    if (data == NULL && len > 0)
    {
        return BSP_ERR_PARAM;
    }

    return bsp_err_from_hal_status((int)HAL_I2C_Mem_Write(&hi2c2,
                                                          (uint16_t)(address << 1),
                                                          mem_address,
                                                          mem_address_size,
                                                          (uint8_t *)data,
                                                          len,
                                                          timeout));
}

bsp_err_t bsp_i2c_mem_read(uint8_t address,
                           uint16_t mem_address,
                           uint16_t mem_address_size,
                           uint8_t *data,
                           uint16_t len,
                           uint32_t timeout)
{
    if (data == NULL && len > 0)
    {
        return BSP_ERR_PARAM;
    }

    return bsp_err_from_hal_status((int)HAL_I2C_Mem_Read(&hi2c2,
                                                         (uint16_t)(address << 1),
                                                         mem_address,
                                                         mem_address_size,
                                                         data,
                                                         len,
                                                         timeout));
}

bsp_err_t bsp_i2c_write_it(uint8_t address,
                           const uint8_t *data,
                           uint16_t len)
{
    HAL_StatusTypeDef status;

    if (data == NULL && len > 0)
    {
        return BSP_ERR_PARAM;
    }

    if (s_i2c_busy != 0)
    {
        return BSP_ERR_BUSY;
    }

    s_i2c_busy = 1;
    s_i2c_status = BSP_OK;

    status = HAL_I2C_Master_Transmit_IT(&hi2c2,
                                        (uint16_t)(address << 1),
                                        (uint8_t *)data,
                                        len);
    if (status != HAL_OK)
    {
        s_i2c_busy = 0;
        s_i2c_status = bsp_err_from_hal_status((int)status);
        return s_i2c_status;
    }

    return BSP_OK;
}

bsp_err_t bsp_i2c_read_it(uint8_t address,
                          uint8_t *data,
                          uint16_t len)
{
    HAL_StatusTypeDef status;

    if (data == NULL && len > 0)
    {
        return BSP_ERR_PARAM;
    }

    if (s_i2c_busy != 0)
    {
        return BSP_ERR_BUSY;
    }

    s_i2c_busy = 1;
    s_i2c_status = BSP_OK;

    status = HAL_I2C_Master_Receive_IT(&hi2c2,
                                       (uint16_t)(address << 1),
                                       data,
                                       len);
    if (status != HAL_OK)
    {
        s_i2c_busy = 0;
        s_i2c_status = bsp_err_from_hal_status((int)status);
        return s_i2c_status;
    }

    return BSP_OK;
}

bsp_err_t bsp_i2c_mem_write_it(uint8_t address,
                               uint16_t mem_address,
                               uint16_t mem_address_size,
                               const uint8_t *data,
                               uint16_t len)
{
    HAL_StatusTypeDef status;

    if (data == NULL && len > 0)
    {
        return BSP_ERR_PARAM;
    }

    if (s_i2c_busy != 0)
    {
        return BSP_ERR_BUSY;
    }

    s_i2c_busy = 1;
    s_i2c_status = BSP_OK;

    status = HAL_I2C_Mem_Write_IT(&hi2c2,
                                  (uint16_t)(address << 1),
                                  mem_address,
                                  mem_address_size,
                                  (uint8_t *)data,
                                  len);
    if (status != HAL_OK)
    {
        s_i2c_busy = 0;
        s_i2c_status = bsp_err_from_hal_status((int)status);
        return s_i2c_status;
    }

    return BSP_OK;
}

bsp_err_t bsp_i2c_mem_read_it(uint8_t address,
                              uint16_t mem_address,
                              uint16_t mem_address_size,
                              uint8_t *data,
                              uint16_t len)
{
    HAL_StatusTypeDef status;

    if (data == NULL && len > 0)
    {
        return BSP_ERR_PARAM;
    }

    if (s_i2c_busy != 0)
    {
        return BSP_ERR_BUSY;
    }

    s_i2c_busy = 1;
    s_i2c_status = BSP_OK;

    status = HAL_I2C_Mem_Read_IT(&hi2c2,
                                 (uint16_t)(address << 1),
                                 mem_address,
                                 mem_address_size,
                                 data,
                                 len);
    if (status != HAL_OK)
    {
        s_i2c_busy = 0;
        s_i2c_status = bsp_err_from_hal_status((int)status);
        return s_i2c_status;
    }

    return BSP_OK;
}

uint8_t bsp_i2c_is_busy(void)
{
    return s_i2c_busy;
}

bsp_err_t bsp_i2c_get_last_status(void)
{
    return s_i2c_status;
}

void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C2)
    {
        bsp_i2c_complete(BSP_OK);
    }
}

void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C2)
    {
        bsp_i2c_complete(BSP_OK);
    }
}

void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C2)
    {
        bsp_i2c_complete(BSP_OK);
    }
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C2)
    {
        bsp_i2c_complete(BSP_OK);
    }
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C2)
    {
        bsp_i2c_complete(BSP_ERR_IO);
    }
}
