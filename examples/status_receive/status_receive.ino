#include <Arduino.h>
#include <ArduinoVESC.hpp>

namespace
{
constexpr uint8_t can_tx_pin = 9;
constexpr uint8_t can_rx_pin = 8;
constexpr unsigned int can_baud = 500000;
constexpr unsigned long report_interval_ms = 1000;

void print_status(const vesc_status_data &status)
{
	Serial.println("VESC status 1");
	Serial.print("  ERPM: ");
	Serial.println(status.erpm);
	Serial.print("  Motor current (A): ");
	Serial.println(status.motor_current, 2);
	Serial.print("  Duty cycle: ");
	Serial.println(status.duty_cycle, 3);

	Serial.println("VESC status 2");
	Serial.print("  Amp hours drawn: ");
	Serial.println(status.amp_hours_drawn, 4);
	Serial.print("  Amp hours charged: ");
	Serial.println(status.amp_hours_charged, 4);

	Serial.println("VESC status 3");
	Serial.print("  Watt hours drawn: ");
	Serial.println(status.watt_hours_drawn, 4);
	Serial.print("  Watt hours charged: ");
	Serial.println(status.watt_hours_charged, 4);

	Serial.println("VESC status 4");
	Serial.print("  VESC temperature (C): ");
	Serial.println(status.vesc_temp, 1);
	Serial.print("  Motor temperature (C): ");
	Serial.println(status.motor_temp, 1);
	Serial.print("  Input current (A): ");
	Serial.println(status.input_current, 2);
	Serial.print("  PID position: ");
	Serial.println(status.pid_pos, 2);

	Serial.println("VESC status 5");
	Serial.print("  Input voltage (V): ");
	Serial.println(status.input_voltage, 1);
	Serial.print("  Tachometer: ");
	Serial.println(status.tachometer);

	Serial.println("VESC status 6");
	Serial.print("  ADC1: ");
	Serial.println(status.adc1, 3);
	Serial.print("  ADC2: ");
	Serial.println(status.adc2, 3);
	Serial.print("  ADC3: ");
	Serial.println(status.adc3, 3);
	Serial.print("  PPM: ");
	Serial.println(status.ppm, 3);
}
}

void setup()
{
	Serial.begin(115200);

	delay(1000);

	if (!ArduinoVESC_init(can_tx_pin, can_rx_pin, can_baud))
	{
		Serial.println("VESC CAN initialization failed");
		while (true)
		{
			delay(1000);
		}
	}

	Serial.println("VESC CAN initialized");
}

void loop()
{
	static vesc_status_data status = {};
	static unsigned int previous_rx_count = 0;
	static bool has_status = false;
	static unsigned long last_report_ms = 0;

	if (ArduinoVESC_status(&status))
	{
		has_status = true;
	}

	const unsigned long now_ms = millis();
	if (now_ms - last_report_ms >= report_interval_ms)
	{
		last_report_ms = now_ms;
		const unsigned int current_rx_count = can_rx_count;

		Serial.println();
		Serial.print("CAN: ");
		Serial.println(current_rx_count != previous_rx_count ? "receiving" : "no recent traffic");
		if (has_status)
		{
			print_status(status);
		}
		else
		{
			Serial.println("Waiting for VESC status messages");
		}

		previous_rx_count = current_rx_count;
	}
}
