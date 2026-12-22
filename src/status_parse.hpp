#include <Arduino.h>
#include <ArduinoVESC.hpp>
#include <can_helpers.hpp>

/**
 * @brief Parses a CAN message packet and extracts the relevant VESC status data.
 * @param packet The CAN message packet to parse.
 * @param data A reference to a vesc_status_data structure where the parsed data will be stored.
 * @return true if the packet was successfully parsed and VESC data was extracted; false otherwise
 */
bool status_parse(const can_message &packet);
