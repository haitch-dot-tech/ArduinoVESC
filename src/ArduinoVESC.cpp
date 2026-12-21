#include <ArduinoVESC.hpp>

bool ArduinoVESC_init()
{
    if (can_control_init(21, 22, 500000) != true) 
    {
        return false;
    }
    return true;
}
