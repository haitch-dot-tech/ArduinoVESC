#pragma once

#include <Arduino.h>

#if defined(STM32F1)
    #include "stm32f1xx_hal.h"
    #include "stm32f1xx_hal_can.h"
#elif defined(STM32F2)
    #include "stm32f2xx_hal.h"
    #include "stm32f2xx_hal_can.h"
#elif defined(STM32F3)
    #include "stm32f3xx_hal.h"
    #include "stm32f3xx_hal_can.h"
#elif defined(STM32F4)
    #include "stm32f4xx_hal.h"
    #include "stm32f4xx_hal_can.h"
#endif

inline bool can_control_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud);
