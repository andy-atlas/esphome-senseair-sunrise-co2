#pragma once

#include "esphome/core/component.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/i2c/i2c.h"

namespace esphome {
namespace senseair_sunrise {

class SenseairSunrise : public PollingComponent, public i2c::I2CDevice {
 public:
  void set_co2_sensor(sensor::Sensor *sensor) { co2_sensor_ = sensor; }
  void set_temperature_sensor(sensor::Sensor *sensor) { temperature_sensor_ = sensor; }

  void setup() override;
  void update() override;

  float get_setup_priority() const override { return setup_priority::DATA; }

 protected:
  sensor::Sensor *co2_sensor_{nullptr};
  sensor::Sensor *temperature_sensor_{nullptr};

  bool read_u8(uint8_t reg, uint8_t &val);
  bool write_u8(uint8_t reg, uint8_t val);
  bool read_measurement(int16_t &co2_ppm, float &temp_c);
};

}  // namespace senseair_sunrise
}  // namespace esphome
