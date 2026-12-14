# DevLab I2C DRV5055 Hall Effect Sensor Software

## I2C Bring-Up

The UE0139 analog firmware reports DDP 1.0, device ID `0x0109` and factory
I2C address `0x29` (7-bit). Check the `ANALOG_INPUT` capability before reading
`HALL_READ` (`0x80`) or `READ_ADC0` (`0x60`). Both return a 12-bit ADC code
in two little-endian bytes.

| Use | Entry point |
|---|---|
| Read from an Arduino I2C host | [ddp_drv5055.ino](examples/i2c/cpp_examples/ddp_drv5055/ddp_drv5055.ino) |
| Read from a MicroPython I2C host | [MicroPython setup and example](examples/i2c/micropython/README.md) |
| Read the raw signal at J2 | [ADC examples](examples/README.md) |
| Implement DDP on another host | [UE0139 command and response summary](protocol/README.md) |
| Verify wiring or interpret readings | [Board Operation](../tools/product-reference/chapters/05-board-operation.md) |

**Arduino dependencies**

Install the Hall driver from its repository and the two libraries that it
depends on. The Arduino sample uses the Hall driver for identification and the shared DDP
master for reading the full ADC payload, including the error sentinel.

- [DevLab Hall Effect 50xx](https://github.com/UNIT-Electronics-MX/unit_devlab_halleffect_50xx_library)
- [DevLab DDP](https://github.com/UNIT-Electronics-MX/unit_devlab_ddp_library)
- [DevLab Interface](https://github.com/UNIT-Electronics-MX/unit_devlab_interface_library)

**Firmware**

The documented analog profile is the DRV5055 selection in the Hall module
firmware. Its source includes digital selections for DRV5013 and DRV5032 with
different commands and payloads despite sharing the Hall device ID.
[Hall firmware revision 24cc968](https://github.com/UNIT-Electronics-Labs/unit_firmware_i2c_halleffect_module/tree/24cc9688059ec7e0fc756de88161c5d1add01e0a).

## Module Operation

For direct acquisition, read J2 with the [host ADC examples](examples/README.md). Compare the J2 voltage with the DDP code while the magnet is stationary.

## Troubleshooting

| Symptom | Check |
|---|---|
| No address responds | Confirm the bus and pin assignment. Scan for a previously saved address. |
| Identity matches but the sample is invalid | Check the analog capability and JP1. Treat `0xFFFF` as an ADC error. |
