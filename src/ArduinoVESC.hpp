#pragma once

#include <Arduino.h>

#if defined(ARDUINO_ARCH_ESP32)
    #include "processors/esp32/comm_can_esp32.hpp"

#elif defined(ARDUINO_ARCH_STM32)
    #include "processors/stm32/comm_can_stm32.hpp"

#else
    #error "Unsupported architecture!"
#endif

bool ArduinoVESC_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud);
