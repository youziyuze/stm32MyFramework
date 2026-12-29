#ifndef APP_INTERNAL_H
#define APP_INTERNAL_H

#include "bsp_err.h"

bsp_err_t app_control_10ms(void);
bsp_err_t app_comm_100ms(void);
bsp_err_t app_health_100ms(void);
bsp_err_t app_display_200ms(void);

#endif
