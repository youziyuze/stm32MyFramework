#include "bsp_gpio.h"
#include "main.h"

static void bsp_gpio_write_raw(GPIO_TypeDef *port, uint16_t pin, uint8_t level)
{
    HAL_GPIO_WritePin(port, pin, level ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void bsp_gpio_write(bsp_gpio_pin_t pin, uint8_t level)
{
    switch (pin)
    {
    case BSP_GPIO_MOTOR_STBY:
        bsp_gpio_write_raw(MOTOR_STBY_GPIO_Port, MOTOR_STBY_Pin, level);
        break;
    case BSP_GPIO_MOTOR_AIN1:
        bsp_gpio_write_raw(AIN1_GPIO_Port, AIN1_Pin, level);
        break;
    case BSP_GPIO_MOTOR_AIN2:
        bsp_gpio_write_raw(AIN2_GPIO_Port, AIN2_Pin, level);
        break;
    case BSP_GPIO_MOTOR_BIN1:
        bsp_gpio_write_raw(BIN1_GPIO_Port, BIN1_Pin, level);
        break;
    case BSP_GPIO_MOTOR_BIN2:
        bsp_gpio_write_raw(BIN2_GPIO_Port, BIN2_Pin, level);
        break;
    case BSP_GPIO_SPI1_CS:
        bsp_gpio_write_raw(GPIOA, GPIO_PIN_4, level);
        break;
    default:
        break;
    }
}

void bsp_gpio_set(bsp_gpio_pin_t pin)
{
    bsp_gpio_write(pin, 1);
}

void bsp_gpio_reset(bsp_gpio_pin_t pin)
{
    bsp_gpio_write(pin, 0);
}
