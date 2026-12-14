# DevLab I2C DRV5055 Hall Effect Sensor Examples

## Available Examples

| Example | Host | Output |
|---|---|---|
| [Hall DDP sample](i2c/cpp_examples/ddp_drv5055/ddp_drv5055.ino) | Arduino | 12-bit samples from the module over I2C |
| [Hall DDP sample](i2c/micropython/ddp_drv5055.py) | MicroPython | 12-bit samples from the module over I2C |
| [I2C scanner](i2c/cpp_examples/i2c_scanner/i2c_scanner.ino), [MicroPython scanner](i2c/micropython/i2c_scan.py) | Arduino or MicroPython | Addresses that acknowledge |
| [Raw voltage](adc/cpp_examples/hall_sensor/hall_sensor.ino), [MicroPython raw voltage](adc/micropython/hall_sensor.py) | Arduino or MicroPython | Host ADC counts from J2 SIG |

## Running the Examples

For DDP, wire the host to J1, verify JP1 continuity and start at 100 kHz with
the factory address `0x29`. For direct analog acquisition, power the module
and connect J2 SIG and GND to the host's ADC input and ground. Check the ADC
voltage range and configure a suitable analog pin. ADC resolution and scaling
come from the host in the direct examples.

See the [software guide](../README.md) for the Arduino dependencies and the
[MicroPython setup](i2c/micropython/README.md) for copying the DDP helper.
