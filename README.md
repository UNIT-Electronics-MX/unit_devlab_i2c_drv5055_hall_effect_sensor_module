# DevLab I2C DRV5055 Hall Effect Sensor

The DevLab I2C DRV5055 Hall Effect Sensor (UE0139) measures magnetic flux
density with a TI DRV5055A3. The PY32F003 samples its output for DevLab Device
Protocol (DDP) over I2C, and J2 exposes the direct analog voltage.

<div align="center">
  <img src="tools/product-reference/assets/board-top.png" width="170" alt="UE0139 DRV5055 Hall effect sensor top view">
</div>

<div align="center">

### Quick Setup

[<img src="https://img.shields.io/badge/Hardware-blue?style=for-the-badge" alt="Hardware guide">](hardware/README.md)
[<img src="https://img.shields.io/badge/Product%20Reference-green?style=for-the-badge" alt="Product Reference PDF">](docs/hardware/unit_product_reference_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.pdf)
[<img src="https://img.shields.io/badge/Buy%20Now-orange?style=for-the-badge" alt="Buy Now">](https://uelectronics.com/)
[<img src="https://img.shields.io/badge/Getting%20Started-purple?style=for-the-badge" alt="Getting Started">](software/)

</div>

## Overview

| Feature | Description |
|---|---|
| MPN | UE0139 |
| Sensor | TI DRV5055A3QDBZR, bipolar ratiometric analog output |
| Controller | Puya PY32F003L24D6TR |
| Interfaces | Shared I2C bus at J1/J3/J4 and direct analog output at J2 |
| Factory I2C address | `0x29` (7-bit) |
| DDP device ID | `0x0109` with `ANALOG_INPUT` |
| DDP sample | 12-bit ADC code, transported as two little-endian bytes |

The analog output rests near half of the supply with no applied field. It
moves up or down with the field component perpendicular to the package. Use
DDP for digital integration or J2 for direct characterization and external
ADC acquisition. The [functional overview](tools/product-reference/chapters/03-functional-overview.md)
covers the two acquisition paths, calibration and fault handling.

## Applications

- Magnet position and proximity measurement.
- Linear or rotary motion characterization.
- Lever, joystick and open/close sensing.

## License

All hardware and documentation in this project are licensed under the
[MIT License](LICENSE).
