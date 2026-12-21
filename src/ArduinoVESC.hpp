#pragma once

#include <Arduino.h>

#if defined(ARDUINO_ARCH_ESP32)
    #include "processors/esp32/comm_can_esp32.hpp"

#elif defined(STM32F1) || defined(STM32F2) || defined(STM32F3) || defined(STM32F4)
    #include "processors/stm32_bxCAN/comm_can_stm32_bxCAN.hpp"

#elif defined(STM32G0) || defined(STM32G4)
    #include "processors/stm32_FDCAN/comm_can_stm32_FDCAN.hpp"


#else
    #error "Unsupported architecture!"
#endif

bool ArduinoVESC_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud);
