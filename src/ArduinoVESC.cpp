#include "ArduinoVESC.hpp"

bool ArduinoVESC_init(unsigned int tx_pin, unsigned int rx_pin, unsigned int baud)
{
    if (can_control_init(tx_pin, rx_pin, baud) != true) 
    {
        return false;
    }
    return true;
}
