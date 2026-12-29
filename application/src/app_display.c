#include "app.h"
#include "app_internal.h"
#include "mod_encoder.h"
#include "mod_gray.h"
#include "mod_oled.h"

#include <stdio.h>

bsp_err_t app_display_200ms(void)
{
    char text[22];
    int32_t position = 0;
    bsp_err_t err;

    (void)mod_gray_get_position(&position);

    snprintf(text, sizeof(text), "CNT:%-16d", mod_encoder_get_count());
    err = mod_oled_show_string(0, 0, text);
    if (err != BSP_OK)
    {
        return err;
    }

    snprintf(text, sizeof(text), "CPS:%-16ld",
             (long)mod_encoder_get_speed_cps());
    err = mod_oled_show_string(1, 0, text);
    if (err != BSP_OK)
    {
        return err;
    }

    snprintf(text, sizeof(text), "POS:%-16ld", (long)position);
    err = mod_oled_show_string(2, 0, text);
    if (err != BSP_OK)
    {
        return err;
    }

    snprintf(text, sizeof(text), "STATE:%d", (int)app_get_state());
    err = mod_oled_show_string(3, 0, text);
    if (err != BSP_OK)
    {
        return err;
    }

    return BSP_OK;
}
