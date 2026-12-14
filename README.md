# DevLab I2C DRV5055 Hall Effect Sensor

The **DevLab I2C DRV5055 Hall Effect Sensor** (UE0139) measures magnetic flux density and provides both an analog voltage and a digital reading.

<div align="center">
  <img src="hardware/resources/unit_top_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.png" width="450px" alt="DevLab I2C DRV5055 Hall Effect Sensor top view">
  <p><em>DevLab I2C DRV5055 Hall Effect Sensor</em></p>
</div>

<div align="center">

### Quick Setup

[<img src="https://img.shields.io/badge/Product%20Wiki-blue?style=for-the-badge" alt="Product Wiki">](hardware/README.md)
[<img src="https://img.shields.io/badge/Datasheet-green?style=for-the-badge" alt="Datasheet">](docs/hardware/unit_product_reference_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.pdf)
[<img src="https://img.shields.io/badge/Buy%20Now-orange?style=for-the-badge" alt="Buy Now">](https://uelectronics.com/)
[<img src="https://img.shields.io/badge/Getting%20Started-purple?style=for-the-badge" alt="Getting Started">](software/)

</div>

## Overview

| Feature | Description |
|---|---|
| Product | DevLab I2C DRV5055 Hall Effect Sensor |
| MPN | UE0139 |
| Main component | TI DRV5055A3QDBZR |
| Controller | PY32F003L24D6TR |
| Interface | I2C (J1, J3, J4) |
| Function | Bipolar ratiometric analog output |
| Signals | J2 · `SIGNAL` |
| Factory I2C Address | `0x29` (7-bit) |
| DDP Device ID | `0x0109` with `ANALOG_INPUT` |
| Documentation | Firmware 1.1 · DDP 1.0 |

The analog output rests near half the supply with no applied field. The field component perpendicular to the sensor moves the output above or below that level. The DDP analog profile returns a 12-bit ADC code as two little-endian bytes.

See the [functional overview](tools/product-reference/chapters/03-functional-overview.md) and [Product Reference source](tools/product-reference/README.md).

## Applications

- Magnet position and proximity measurement.
- Linear or rotary motion characterization.
- Lever, joystick and open/close sensing.

## 📝 License

All hardware and documentation in this project are licensed under the **MIT License**.
See the [repository license](LICENSE) for details.
