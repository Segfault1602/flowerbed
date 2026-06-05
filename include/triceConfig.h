#pragma once

#include "cmsis_gcc.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

    uint32_t Flowerbed_TriceMs(void);
    uint16_t Flowerbed_TriceUs16(void);

#ifdef __cplusplus
}
#endif

#define TRICE_CLEAN 0
#define TRICE_BUFFER TRICE_STACK_BUFFER
#define TRICE_DIRECT_OUTPUT 1
#define TRICE_DIRECT_SEGGER_RTT_32BIT_WRITE 1
#define TRICE_BUFFER_SIZE_UP 2048

#define TriceStamp16 Flowerbed_TriceUs16()
#define TriceStamp32 Flowerbed_TriceMs()

#define TRICE_ENTER_CRITICAL_SECTION                                                                                   \
    {                                                                                                                  \
        uint32_t primaskstate = __get_PRIMASK();                                                                       \
        __disable_irq();                                                                                               \
        {
#define TRICE_LEAVE_CRITICAL_SECTION                                                                                   \
    }                                                                                                                  \
    __set_PRIMASK(primaskstate);                                                                                       \
    }
