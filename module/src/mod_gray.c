#include "mod_gray.h"
#include "bsp_tick.h"
#include "bsp_uart.h"

#include <stddef.h>

#define MOD_GRAY_LINE_MAX 96u

static uint16_t s_gray_raw[MOD_GRAY_CHANNELS];
static uint8_t s_gray_valid = 0;
static uint8_t s_gray_invert = 0;
static uint32_t s_gray_last_tick = 0;
static char s_gray_line[MOD_GRAY_LINE_MAX];
static uint8_t s_gray_line_len = 0;

static bsp_err_t mod_gray_check_timeout(void)
{
    if (s_gray_valid != 0 &&
        (uint32_t)(bsp_tick_get() - s_gray_last_tick) > 200u)
    {
        s_gray_valid = 0;
        return BSP_ERR_TIMEOUT;
    }

    return BSP_OK;
}

static uint8_t mod_gray_parse_line(const char *line, uint16_t out[MOD_GRAY_CHANNELS])
{
    const char *p = line;
    uint8_t channel;

    if (p[0] != '$' || p[1] != 'A')
    {
        return 0;
    }

    p += 2;

    for (channel = 0; channel < MOD_GRAY_CHANNELS; channel++)
    {
        uint32_t value = 0;
        uint8_t digits = 0;

        while (*p != '\0' && *p != ':')
        {
            p++;
        }

        if (*p == '\0')
        {
            return 0;
        }

        p++;

        while (*p >= '0' && *p <= '9')
        {
            value = value * 10u + (uint32_t)(*p - '0');
            p++;
            digits++;
        }

        if (digits == 0)
        {
            return 0;
        }

        if (value > 65535u)
        {
            value = 65535u;
        }

        out[channel] = (uint16_t)value;

        while (*p != '\0' && *p != ',' && *p != ':')
        {
            p++;
        }

        if (*p == ',')
        {
            p++;
        }
    }

    return 1;
}

bsp_err_t mod_gray_init(void)
{
    uint8_t i;
    bsp_err_t status;

    for (i = 0; i < MOD_GRAY_CHANNELS; i++)
    {
        s_gray_raw[i] = 0;
    }

    s_gray_valid = 0;
    s_gray_line_len = 0;
    s_gray_last_tick = bsp_tick_get();

    status = bsp_uart2_start_receive();
    if (status != BSP_OK)
    {
        return status;
    }

    return BSP_OK;
}

bsp_err_t mod_gray_process(void)
{
    uint8_t byte;
    bsp_err_t result = BSP_ERR_EMPTY;

    while (bsp_uart2_read(&byte, 1) == 1)
    {
        if (byte == '$')
        {
            s_gray_line_len = 0;
        }

        if (s_gray_line_len < (MOD_GRAY_LINE_MAX - 1u))
        {
            s_gray_line[s_gray_line_len++] = (char)byte;
        }
        else
        {
            s_gray_line_len = 0;
            result = BSP_ERR_DATA;
            continue;
        }

        if (byte == '#')
        {
            uint16_t tmp[MOD_GRAY_CHANNELS];

            s_gray_line[s_gray_line_len] = '\0';

            if (mod_gray_parse_line(s_gray_line, tmp) != 0)
            {
                uint8_t i;

                for (i = 0; i < MOD_GRAY_CHANNELS; i++)
                {
                    s_gray_raw[i] = tmp[i];
                }

                s_gray_valid = 1;
                s_gray_last_tick = bsp_tick_get();
                result = BSP_OK;
            }
            else
            {
                result = BSP_ERR_DATA;
            }

            s_gray_line_len = 0;
        }
    }

    return result;
}

bsp_err_t mod_gray_get(uint16_t raw[MOD_GRAY_CHANNELS])
{
    uint8_t i;

    bsp_err_t timeout_status;

    if (raw == NULL)
    {
        return BSP_ERR_PARAM;
    }

    timeout_status = mod_gray_check_timeout();
    if (timeout_status != BSP_OK)
    {
        return timeout_status;
    }

    if (s_gray_valid == 0)
    {
        return BSP_ERR_EMPTY;
    }

    for (i = 0; i < MOD_GRAY_CHANNELS; i++)
    {
        raw[i] = s_gray_raw[i];
    }

    return BSP_OK;
}

bsp_err_t mod_gray_get_position(int32_t *position)
{
    uint32_t sum = 0;
    int64_t weighted = 0;
    uint8_t i;
    bsp_err_t timeout_status;

    if (position == NULL)
    {
        return BSP_ERR_PARAM;
    }

    timeout_status = mod_gray_check_timeout();
    if (timeout_status != BSP_OK)
    {
        return timeout_status;
    }

    if (s_gray_valid == 0)
    {
        return BSP_ERR_EMPTY;
    }

    for (i = 0; i < MOD_GRAY_CHANNELS; i++)
    {
        uint32_t value = s_gray_raw[i];

        if (s_gray_invert != 0)
        {
            value = 65535u - value;
        }

        sum += value;
        weighted += (int64_t)value * ((int32_t)(2u * i) - 7);
    }

    if (sum == 0)
    {
        return BSP_ERR_DATA;
    }

    *position = (int32_t)((weighted * 1000) / (int64_t)sum);

    return BSP_OK;
}

void mod_gray_set_invert(uint8_t enable)
{
    s_gray_invert = enable ? 1u : 0u;
}

void mod_gray_invalidate(void)
{
    s_gray_valid = 0;
}
