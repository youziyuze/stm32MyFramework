#ifndef BSP_I2C_H
#define BSP_I2C_H

#include <stdint.h>
#include "bsp_err.h"

bsp_err_t bsp_i2c_write(uint8_t address,
                        const uint8_t *data,
                        uint16_t len,
                        uint32_t timeout);

bsp_err_t bsp_i2c_read(uint8_t address,
                       uint8_t *data,
                       uint16_t len,
                       uint32_t timeout);

bsp_err_t bsp_i2c_mem_write(uint8_t address,
                            uint16_t mem_address,
                            uint16_t mem_address_size,
                            const uint8_t *data,
                            uint16_t len,
                            uint32_t timeout);

bsp_err_t bsp_i2c_mem_read(uint8_t address,
                           uint16_t mem_address,
                           uint16_t mem_address_size,
                           uint8_t *data,
                           uint16_t len,
                           uint32_t timeout);

bsp_err_t bsp_i2c_write_it(uint8_t address,
                           const uint8_t *data,
                           uint16_t len);

bsp_err_t bsp_i2c_read_it(uint8_t address,
                          uint8_t *data,
                          uint16_t len);

bsp_err_t bsp_i2c_mem_write_it(uint8_t address,
                               uint16_t mem_address,
                               uint16_t mem_address_size,
                               const uint8_t *data,
                               uint16_t len);

bsp_err_t bsp_i2c_mem_read_it(uint8_t address,
                              uint16_t mem_address,
                              uint16_t mem_address_size,
                              uint8_t *data,
                              uint16_t len);

uint8_t bsp_i2c_is_busy(void);
bsp_err_t bsp_i2c_get_last_status(void);

#endif
