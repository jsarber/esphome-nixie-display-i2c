import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import display, i2c
from esphome.const import CONF_I2C_ID, CONF_ADDRESS, CONF_BRIGHTNESS, CONF_ID, CONF_LAMBDA

DEPENDENCIES = ["i2c"]

nixie_ns = cg.esphome_ns.namespace('nixie_display_i2c')
NixieDisplayI2C = nixie_ns.class_('NixieDisplayI2C', cg.PollingComponent, i2c.I2CDevice)

CONFIG_SCHEMA = cv.Schema({
    cv.GenerateID(): cv.declare_id(NixieDisplayI2C),
    cv.Required(CONF_I2C_ID): cv.use_id(i2c.I2CBus),
    cv.Required(CONF_ADDRESS): cv.i2c_address,
    cv.Optional("number", default=0): cv.int_range(min=0, max=9),
    cv.Optional(CONF_BRIGHTNESS, default=255): cv.int_range(min=25, max=255),
    cv.Optional("fade_in", default=False): cv.boolean,
    cv.Optional("fade_out", default=False): cv.boolean,
    cv.Optional("display_on", default=True): cv.boolean,
}).extend(cv.polling_component_schema("500ms"))

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await i2c.register_i2c_device(var, config)

    cg.add(var.set_number(config["number"]))
    cg.add(var.set_brightness(config[CONF_BRIGHTNESS]))
    cg.add(var.set_fade_in(config["fade_in"]))
    cg.add(var.set_fade_out(config["fade_out"]))
    cg.add(var.set_display_on(config["display_on"]))