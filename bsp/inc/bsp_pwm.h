#ifndef BSP_PWM_H
#define BSP_PWM_H

#include <stdint.h>
#include "bsp_err.h"

bsp_err_t bsp_pwm_init(void);
void bsp_pwm_set_ch1(uint16_t compare);
void bsp_pwm_set_ch2(uint16_t compare);

#endif
