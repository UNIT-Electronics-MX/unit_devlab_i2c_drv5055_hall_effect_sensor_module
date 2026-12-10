# DevLab: I2C DRV5055 Hall Effect Sensor

The **DevLab I2C DRV5055 Hall Effect Sensor** is a compact magnetic field sensor module that combines the **TI DRV5055A3 ratiometric linear Hall effect sensor** with a **microcontroller**. This version has an **I2C interface** that allows the sensor signal to be captured, processed and accessed digitally from an I2C host, unlike a typical DRV5055 module which only offers an analog output.

The module also includes a dedicated header for direct access to the **raw sensor signal**, allowing the DRV5055 output to be used directly for analog measurements, testing, characterization or custom signal processing. The board has three I2C connections, which makes it easy to integrate with other DevLab modules and I2C based systems.


<div align="center">

  <img src="hardware/resources/unit_top_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.png" width="300px" alt="DevLab I2C DRV5055 Hall Effect Sensor">

</div>


<div align="center">

### Quick Setup

[<img src="https://img.shields.io/badge/Product%20Wiki-blue?style=for-the-badge" alt="Product Wiki">](https://wiki.uelectronics.com/wiki/devlab-drv5055-hall-effect-sensor)
[<img src="https://img.shields.io/badge/Datasheet-green?style=for-the-badge" alt="Datasheet">](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/blob/main/docs/hardware/unit_product_reference_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.pdf)
[<img src="https://img.shields.io/badge/Buy%20Now-orange?style=for-the-badge" alt="Buy Now">](https://uelectronics.com/)
[<img src="https://img.shields.io/badge/Getting%20Started-purple?style=for-the-badge" alt="Getting Started">](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/tree/main/software)

</div>


## Overview

| Feature | Description |
|---|---|
| Sensor | TI DRV5055A3QDBZR |
| Sensor Type | Ratiometric linear Hall effect sensor (bipolar) |
| Sensitivity | 15 mV/mT at 3.3 V · 25 mV/mT at 5 V |
| Magnetic Range | ±88 mT at 3.3 V · ±85 mT at 5 V |
| Onboard MCU | PY32F003L24D6TR (32-bit Arm Cortex-M0+) |
| Main Interface | I2C |
| Raw Signal Access | Direct sensor signal available through dedicated header |
| I2C Connectivity | 3 I2C connectors |
| Status Indicators | Power and user/status LEDs |
| Debug / Test | Dedicated test points |
| Module Function | Magnetic field acquisition and I2C sensor interface |


## How It Works

The **DRV5055** generates an analog voltage proportional to the magnetic flux density perpendicular to the package. With no magnetic field the output rests at **VCC / 2**; it rises with one magnetic pole (south) and falls with the other (north).

This signal is connected directly to the onboard **microcontroller**, which acquires and processes the sensor output and makes the resulting information available through the **I2C interface**.

The board also exposes the sensor signal through the **RAW Signal Header**, allowing direct access to the unprocessed DRV5055 output independently of the I2C interface.

This architecture provides two ways to work with the sensor:

- **I2C interface:** Easy digital integration with microcontrollers and other I2C systems.
- **RAW signal:** Direct access to the sensor output for analog measurements, testing, or custom processing.


## Use Cases

- Magnet position and proximity sensing.
- Linear and rotary position measurement.
- Current sensing with a magnetic concentrator.
- Joystick, lever and throttle position sensing.
- Open/close and tamper detection.
- Magnetic field strength measurement.
- Educational and prototyping applications.
- Sensor characterization using the RAW signal output.
- Integration into I2C sensor networks.


## Resources

- [Schematic Diagram](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/blob/main/hardware/unit_sch_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.pdf)

- Pinout Diagram *(coming soon)*

- [Datasheet](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/blob/main/docs/hardware/unit_product_reference_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.pdf)

- [3D Model (STEP)](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/blob/main/hardware/mechanics/unit_3d_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.step)

- [DRV5055 Datasheet (TI)](https://www.ti.com/lit/ds/symlink/drv5055.pdf)


## License

All hardware and documentation in this project are licensed under the **MIT License**.

Please refer to [`LICENSE`](LICENSE) for full terms.


<div align="center">

  <sub>Developed by UNIT Electronics</sub>

</div>
