#pragma once

#include <Arduino.h>

#include "status_parse.hpp"

#if defined(ARDUINO_ARCH_ESP32)
    // CAN comms for the ESP32 driver
    #include "processors/esp32/comm_can_esp32.hpp"

#elif defined(STM32F1) || defined(STM32F2) || defined(STM32F3) || defined(STM32F4)
    // CAN comms for the STM32 bxCAN driver
    #include "processors/stm32_bxCAN/comm_can_stm32_bxCAN.hpp"

#elif defined(STM32G0) || defined(STM32G4)
    // CAN comms for the STM32 FDCAN driver
    #include "processors/stm32_FDCAN/comm_can_stm32_FDCAN.hpp"


#else
    #error "Unsupported architecture!"
#endif

struct vesc_status_data
{
    // Status 1
    int32_t erpm;
    float motor_current;
    float duty_cycle;

    // Status 2
    float amp_hours_drawn;
    float amp_hours_charged;

    // Status 3
    float watt_hours_drawn;
    float watt_hours_charged;

    // Status 4
    float vesc_temp;
    float motor_temp;
    float input_current;
    float pid_pos;

    // Status 5
    float input_voltage;
    int32_t tachometer;
    
    // Status 6
    float adc1;
    float adc2;
    float adc3;
    float ppm;
};

extern volatile unsigned int can_rx_count;
extern volatile unsigned int can_rx_callback_count;
extern volatile unsigned int can_rx_error_count;
extern volatile unsigned int can_status_count;
extern vesc_status_data d;

/**
 * @brief Initializes the ArduinoVESC library with the specified TX and RX pins and baud rate.
 * @param tx_pin The TX pin number for CAN communication.
 * @param rx_pin The RX pin number for CAN communication.
 * @param baud The baud rate for CAN communication.
 * @return true if initialization is successful, false otherwise.
 */
bool ArduinoVESC_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud);

/**
 * @brief Receives data from the CAN bus.
 * @return A vesc_status_data structure containing the received data.
 */
bool ArduinoVESC_status(struct vesc_status_data *data);


/**
 * @brief Deinitializes the ArduinoVESC library.
 * @return true if deinitialization is successful, false otherwise.
 */
bool ArduinoVESC_deinit(void);
