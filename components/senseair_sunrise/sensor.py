import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor, i2c
from esphome.const import (
    CONF_ID,
    UNIT_PARTS_PER_MILLION,
    UNIT_CELSIUS,
    ICON_MOLECULE_CO2,
    DEVICE_CLASS_CARBON_DIOXIDE,
    DEVICE_CLASS_TEMPERATURE,
    STATE_CLASS_MEASUREMENT,
)

DEPENDENCIES = ["i2c"]
CODEOWNERS = ["@andy-atlas"]

senseair_sunrise_ns = cg.esphome_ns.namespace("senseair_sunrise")
SenseairSunrise = senseair_sunrise_ns.class_(
    "SenseairSunrise", cg.PollingComponent, i2c.I2CDevice
)

CONF_CO2 = "co2"
CONF_TEMPERATURE = "temperature"

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(SenseairSunrise),
            cv.Optional(CONF_CO2): sensor.sensor_schema(
                unit_of_measurement=UNIT_PARTS_PER_MILLION,
                icon=ICON_MOLECULE_CO2,
                accuracy_decimals=0,
                device_class=DEVICE_CLASS_CARBON_DIOXIDE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_TEMPERATURE): sensor.sensor_schema(
                unit_of_measurement=UNIT_CELSIUS,
                accuracy_decimals=2,
                device_class=DEVICE_CLASS_TEMPERATURE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
        }
    )
    .extend(cv.polling_component_schema("16s"))  # default update interval
    .extend(i2c.i2c_device_schema(0x68))        # default I2C address
)


def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    yield cg.register_component(var, config)
    yield i2c.register_i2c_device(var, config)

    if co2_cfg := config.get(CONF_CO2):
        co2_sens = yield sensor.new_sensor(co2_cfg)
        cg.add(var.set_co2_sensor(co2_sens))

    if temp_cfg := config.get(CONF_TEMPERATURE):
        temp_sens = yield sensor.new_sensor(temp_cfg)
        cg.add(var.set_temperature_sensor(temp_sens))
