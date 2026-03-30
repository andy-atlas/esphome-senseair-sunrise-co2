# ESPHome Senseair Sunrise CO₂ Sensor

External ESPHome component for Senseair Sunrise / Sunlight style CO₂ modules
(I²C, address 0x68).
I created this as an easy way to add support to Home Assitant

Features:

- CO₂ (filtered, pressure-compensated) in ppm
- Internal temperature (°C)
- ABC **disabled in setup()** (for enclosed grow spaces / greenhouses)

## Usage via ESPHome (Home Assistant)

```yaml
external_components:
  - source: github://andy-atlas/esphome-senseair-sunrise-co2
    components: [senseair_sunrise]

i2c:
  sda: 21
  scl: 22

sensor:
  - platform: senseair_sunrise
    id: co2_node
    co2:
      name: "CO2 Sensor"
    temperature:
      name: "CO2 Temperature"
    update_interval: 16s
