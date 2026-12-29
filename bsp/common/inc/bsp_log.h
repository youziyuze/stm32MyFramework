#ifndef BSP_LOG_H
#define BSP_LOG_H

#include <stdint.h>
#include "bsp_err.h"

void bsp_log_info(const char *tag, const char *message);
void bsp_log_error(const char *tag,
                   bsp_err_t err,
                   const char *file,
                   uint32_t line);

#define BSP_LOG_ERROR(tag, err) \
    bsp_log_error((tag), (err), __FILE__, (uint32_t)__LINE__)
#define BSP_LOG_INFO(tag, message) \
    bsp_log_info((tag), (message))

#endif
