# UE0139 Hardware Guide

UE0139 combines the TI DRV5055A3QDBZR linear Hall sensor and a
PY32F003L24D6TR microcontroller. The DRV5055 output is exposed directly at J2
and connects to the MCU's PA2 ADC input through JP1. The MCU supplies raw
12-bit codes over DDP on the I2C bus.

<div align="center">
  <img src="resources/unit_top_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.png" width="300" alt="UE0139 top view">
  <img src="resources/unit_btm_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.png" width="300" alt="UE0139 bottom view">
</div>

## Connections

| Position | Schematic pin order | Interface |
|---|---|---|
| J1, J3, J4 | 1 GND, 2 VSYS, 3 SDA, 4 SCL | Shared 1.0 mm, four-pin I2C. J1 appears populated in the top rendering and J3/J4 are bottom positions. |
| J2 | 1 SIGNAL, 2 GND, 3 VSYS | Raw sensor voltage, 2.54 mm contacts. Top markings read VCC/GND/SIG from left to right. |
| JP1 | Pads marked I2C | Closes the analog path from the sensor output to PA2. J2 remains connected if JP1 is open. |
| TP1 to TP9 | Reset, SDA/SCL, serial and power | Board debug and measurement points. |

The board marks the VSYS rail as VCC. R2 and R3 pull up the I2C lines to
that rail with 10 kΩ each. For initial testing, use a regulated 3.3 V supply
and a compatible host. Start with one board and 100 kHz. At J2, measure SIG
relative to GND using a high-impedance input. The red LED indicates power and
the orange indicator is wired to PB5.

See [connector orientation and the wiring example](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/blob/main/tools/product-reference/chapters/04-connectors-pinouts.md).
The [ratings chapter](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/blob/main/tools/product-reference/chapters/02-ratings.md)
lists sensor and MCU limits along with the board conditions available for integration.

## Drawings and models

| File | Details |
|---|---|
| [Schematic PDF](unit_sch_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.pdf) | Signal, supply and test point nets |
| [Board topology](resources/unit_topology_v_0_0_x_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.png) | Top and bottom reference designators |
| [Dimensions](resources/unit_dimension_v_0_0_x_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.png) | 27 × 10 mm PCB with Ø3.1 mm mounting hole |
| [Mechanical models](mechanics/) | STEP, IGES and Fusion 360 |

The schematic file name says V1.0.0 and the title block says DRV5013 Rev 2.0.
The circuit identifies the sensor as DRV5055A3QDBZR. This guide follows the
part specified in the circuit and the UE0139 board markings.
