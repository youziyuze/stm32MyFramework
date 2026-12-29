#ifndef BSP_GPIO_H
#define BSP_GPIO_H

#include <stdint.h>

typedef enum
{
    BSP_GPIO_MOTOR_STBY = 0,
    BSP_GPIO_MOTOR_AIN1,
    BSP_GPIO_MOTOR_AIN2,
    BSP_GPIO_MOTOR_BIN1,
    BSP_GPIO_MOTOR_BIN2,
    BSP_GPIO_SPI1_CS
} bsp_gpio_pin_t;

void bsp_gpio_write(bsp_gpio_pin_t pin, uint8_t level);
void bsp_gpio_set(bsp_gpio_pin_t pin);
void bsp_gpio_reset(bsp_gpio_pin_t pin);

#endif
