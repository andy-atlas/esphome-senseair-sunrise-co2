#include "senseair_sunrise.h"
#include "esphome/core/log.h"
#include <Wire.h>

namespace esphome {
namespace senseair_sunrise {

static const char *const TAG = "senseair_sunrise";
static const uint8_t SUNRISE_ADDR = 0x68;

void SenseairSunrise::setup() {
  // Disable ABC in Meter Control register (0xA5), set bit1
  uint8_t meter_ctrl;
  if (this->read_u8(0xA5, meter_ctrl)) {
    meter_ctrl |= 0x02;  // bit1 = ABC disabled (manufacturer doc)
    if (!this->write_u8(0xA5, meter_ctrl)) {
      ESP_LOGW(TAG, "Failed to write Meter Control to disable ABC");
    } else {
      ESP_LOGI(TAG, "ABC disabled for grow space use");
    }
  } else {
    ESP_LOGW(TAG, "Failed to read Meter Control (0xA5)");
  }
}

void SenseairSunrise::update() {
  int16_t co2;
  float temp_c;
  if (!this->read_measurement(co2, temp_c)) {
    ESP_LOGW(TAG, "Failed to read measurement");
    return;
  }

  ESP_LOGD(TAG, "CO2=%d ppm, T=%.2f °C", co2, temp_c);

  if (this->co2_sensor_ != nullptr)
    this->co2_sensor_->publish_state(co2);

  if (this->temperature_sensor_ != nullptr)
    this->temperature_sensor_->publish_state(temp_c);
}

bool SenseairSunrise::read_u8(uint8_t reg, uint8_t &val) {
  // Use low-level Wire to avoid depending on i2c helpers
  Wire.beginTransmission(SUNRISE_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  if (Wire.requestFrom((uint8_t)SUNRISE_ADDR, (uint8_t)1) != 1) {
    return false;
  }
  val = Wire.read();
  return true;
}

bool SenseairSunrise::write_u8(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(SUNRISE_ADDR);
  Wire.write(reg);
  Wire.write(val);
  return Wire.endTransmission() == 0;
}

bool SenseairSunrise::read_measurement(int16_t &co2_ppm, float &temp_c) {
  // Wake the sensor
  Wire.beginTransmission(SUNRISE_ADDR);
  Wire.endTransmission();
  delay(2);

  // Point to CO2 filtered, pressure-compensated register (0x06)
  Wire.beginTransmission(SUNRISE_ADDR);
  Wire.write(0x06);
  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  if (Wire.requestFrom((uint8_t)SUNRISE_ADDR, (uint8_t)4) != 4) {
    return false;
  }

  int16_t co2_raw  = (int16_t)((Wire.read() << 8) | Wire.read());
  int16_t temp_raw = (int16_t)((Wire.read() << 8) | Wire.read());

  co2_ppm = co2_raw;
  temp_c  = temp_raw / 100.0f;

  return true;
}

}  // namespace senseair_sunrise
}  // namespace esphome
