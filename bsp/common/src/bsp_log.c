#include "bsp_log.h"
#include "bsp_uart.h"

#include <stdio.h>

void bsp_log_info(const char *tag, const char *message)
{
    char buffer[160];
    int length;

    if (tag == NULL || message == NULL)
    {
        return;
    }

    length = snprintf(buffer, sizeof(buffer), "[%s] %s\r\n", tag, message);
    if (length >= (int)sizeof(buffer))
    {
        length = (int)sizeof(buffer) - 1;
    }
    if (length > 0)
    {
        (void)bsp_uart_write((const uint8_t *)buffer, (size_t)length);
    }
}

void bsp_log_error(const char *tag,
                   bsp_err_t err,
                   const char *file,
                   uint32_t line)
{
    char buffer[192];
    int length;

    if (tag == NULL || file == NULL)
    {
        return;
    }

    length = snprintf(buffer,
                      sizeof(buffer),
                      "[%s] %s %s:%lu\r\n",
                      tag,
                      bsp_err_str(err),
                      file,
                      (unsigned long)line);
    if (length >= (int)sizeof(buffer))
    {
        length = (int)sizeof(buffer) - 1;
    }
    if (length > 0)
    {
        (void)bsp_uart_write((const uint8_t *)buffer, (size_t)length);
    }
}
