#include "status_parse.hpp"

namespace
{
int32_t read_i32_be(const uint8_t *bytes)
{
    const uint32_t value = (static_cast<uint32_t>(bytes[0]) << 24) |
                           (static_cast<uint32_t>(bytes[1]) << 16) |
                           (static_cast<uint32_t>(bytes[2]) << 8) |
                           static_cast<uint32_t>(bytes[3]);
    const int64_t signed_value = (value & 0x80000000U)
                                     ? static_cast<int64_t>(value) - 0x100000000LL
                                     : static_cast<int64_t>(value);
    return static_cast<int32_t>(signed_value);
}

int16_t read_i16_be(const uint8_t *bytes)
{
    const uint16_t value = static_cast<uint16_t>(
        (static_cast<uint16_t>(bytes[0]) << 8) | static_cast<uint16_t>(bytes[1]));
    const int32_t signed_value = (value & 0x8000U)
                                     ? static_cast<int32_t>(value) - 0x10000
                                     : static_cast<int32_t>(value);
    return static_cast<int16_t>(signed_value);
}
}

bool status_parse(const can_message &packet)
{
    if (packet.dlc < 8)
    {
        return false;
    }

    switch (packet.id >> 8)
    {
    case 9: // VESC Status 1 (0x9)
        d.erpm = read_i32_be(packet.data);
        d.motor_current = read_i16_be(&packet.data[4]) / 10.0f;
        d.duty_cycle = read_i16_be(&packet.data[6]) / 1000.0f;
        return true;
    case 14: // VESC Status 2 (0xe)
        d.amp_hours_drawn = read_i32_be(packet.data) / 10000.0f;
        d.amp_hours_charged = read_i32_be(&packet.data[4]) / 10000.0f;
        return true;
    case 15: // VESC Status 3 (0xf)
        d.watt_hours_drawn = read_i32_be(packet.data) / 10000.0f;
        d.watt_hours_charged = read_i32_be(&packet.data[4]) / 10000.0f;
        return true;
    case 16: // VESC Status 4 (0x10)
        d.vesc_temp = read_i16_be(packet.data) / 10.0f;
        d.motor_temp = read_i16_be(&packet.data[2]) / 10.0f;
        d.input_current = read_i16_be(&packet.data[4]) / 10.0f;
        d.pid_pos = read_i16_be(&packet.data[6]) / 50.0f;
        return true;
    case 27: // VESC Status 5 (0x1b)
        d.tachometer = read_i32_be(packet.data) / 6;
        d.input_voltage = read_i16_be(&packet.data[4]) / 10.0f;
        return true;
    case 58: // VESC Status 6 (0x3a)
        d.adc1 = read_i16_be(packet.data) / 1000.0f;
        d.adc2 = read_i16_be(&packet.data[2]) / 1000.0f;
        d.adc3 = read_i16_be(&packet.data[4]) / 1000.0f;
        d.ppm = read_i16_be(&packet.data[6]) / 1000.0f;
        return true;
    default:
        return false;
    }
    return false;
}
