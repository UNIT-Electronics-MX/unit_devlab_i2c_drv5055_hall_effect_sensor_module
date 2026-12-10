from machine import I2C, Pin
from time import sleep_ms

from devlab_ddp import (
    CMD_HALL_RAW,
    DDP_CAP_ANALOG_INPUT,
    DDPError,
    DEVICE_HALL,
    Master,
    format_device_info,
)

# Select the bus and pins wired on the MicroPython host.
I2C_BUS = 0
SDA_PIN = 6
SCL_PIN = 7
I2C_ADDRESS = 0x29

i2c = I2C(I2C_BUS, sda=Pin(SDA_PIN), scl=Pin(SCL_PIN), freq=100_000)
ddp = Master(i2c, expected_device_id=DEVICE_HALL)
device = ddp.require_expected_device(I2C_ADDRESS)

if not device.has_capability(DDP_CAP_ANALOG_INPUT):
    raise DDPError("Hall target does not announce ANALOG_INPUT")

print(format_device_info(device, DEVICE_HALL))

while True:
    try:
        raw = ddp.read_sensor_u16(device.address, CMD_HALL_RAW, verify=False)
        if raw <= 4095:
            print("Hall raw:", raw)
        else:
            print("Invalid Hall ADC sample: 0x{:04X}".format(raw))
    except (OSError, DDPError) as error:
        print("Hall DDP read failed:", error)
    sleep_ms(100)
