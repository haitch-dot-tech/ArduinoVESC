#include "ArduinoVESC.hpp"

volatile unsigned int can_rx_count = 0;
volatile unsigned int can_rx_callback_count = 0;
volatile unsigned int can_rx_error_count = 0;
volatile unsigned int can_status_count = 0;
vesc_status_data d = {0};

bool ArduinoVESC_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud)
{
    if (can_control_init(tx_pin, rx_pin, baud) != true) 
    {
        return false;
    }
    return true;
}

bool ArduinoVESC_status(struct vesc_status_data *data)
{
    if (data == nullptr)
    {
        return false;
    }

    const bool parsed_status = can_control_process_rx();
    *data = d;
    return parsed_status;
}

bool ArduinoVESC_deinit(void)
{
    can_control_deinit();
    return true;
}
