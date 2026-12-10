# Hardware

<div align="center">

<a href="./unit_sch_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.pdf">
  <img src="resources/Schematics_icon.jpg?raw=false" width="450px" alt="Schematics"/>
  <br/>Schematics
</a>

</div>

---

## Key Technical Specifications

### Connectivity

<div align="center">

| Interface | Details |
|-----------|---------|
| **Primary Interface** | I2C |
| **Sensor Interface** | DRV5055 ratiometric analog signal |
| **Raw Signal Access** | Dedicated RAW Signal Header |
| **I2C Connectors** | 3 × JST 4-pin, 1.0 mm pitch |
| **I2C Lines** | SDA, SCL |
| **Onboard MCU** | PY32F003L24D6TR |
| **I2C Pull-ups** | 10 kΩ |
| **Status Indicators** | Power LED and User LED |
| **Debug / Test** | Dedicated test points |

</div>


## Technical Specifications

The UE0139 integrates a **DRV5055A3 ratiometric linear Hall effect sensor**
with a **microcontroller**, which acts as the interface between the sensor
signal and the I2C bus.

The DRV5055 output is available for signal acquisition and processing. The
same sensor signal is also exposed through a dedicated **RAW Signal Header**,
allowing direct access for measurement, testing, characterization, or
external processing.

### I2C Interface

<div align="center">

| Signal | Type | Description |
|:------:|------|-------------|
| VCC | Power | Module power supply |
| GND | Power | Ground reference |
| SDA | I/O | I2C serial data |
| SCL | Input | I2C serial clock |

</div>

The board provides **three I2C connectors** connected to the same bus,
allowing convenient integration with other compatible I2C modules.

### RAW Signal Header

<div align="center">

| Signal | Type | Description |
|:------:|------|-------------|
| VCC | Power | Module supply voltage |
| GND | Power | Ground reference |
| SIGNAL | Analog | Direct DRV5055 sensor output |

</div>

> **Note:** The RAW Signal Header provides direct access to the DRV5055
> sensor signal independently of the I2C interface. The output is
> ratiometric: it rests at VCC / 2 with no magnetic field applied.


## DRV5055A3 Electrical Characteristics

The following characteristics correspond to the **DRV5055A3 sensor** itself
and should not be interpreted as electrical limits for the complete UE0139
module.

<div align="center">

| Symbol | Description | Min | Typ | Max | Unit |
|--------|-------------|-----|-----|-----|------|
| V_CC | Supply voltage (3.3 V range) | 3.0 | 3.3 | 3.63 | V |
| V_CC | Supply voltage (5 V range) | 4.5 | 5.0 | 5.5 | V |
| I_CC | Supply current | - | 6 | 10 | mA |
| V_Q | Quiescent output (B = 0 mT) | - | V_CC / 2 | - | V |
| S | Sensitivity at V_CC = 3.3 V | - | 15 | - | mV/mT |
| S | Sensitivity at V_CC = 5 V | - | 25 | - | mV/mT |
| B_L | Linear magnetic range at 3.3 V | - | ±88 | - | mT |
| B_L | Linear magnetic range at 5 V | - | ±85 | - | mT |
| BW | Sensing bandwidth | - | 20 | - | kHz |
| S_TC | Sensitivity temperature compensation | - | 0.12 | - | %/°C |
| T_A | Operating ambient temperature | -40 | - | 125 | °C |

</div>

> **Note:** Refer to the Texas Instruments DRV5055 datasheet for complete
> sensor electrical and magnetic characteristics.


## Pinout

> **Pending:** the pinout diagram for this revision is in preparation.

### Pinout Details

#### I2C Connectors

<div align="center">

| Pin Label | Function | Description |
|-----------|----------|-------------|
| VCC | Power Supply | Module power supply |
| GND | Ground | Common ground reference |
| SDA | I2C Data | Serial data line |
| SCL | I2C Clock | Serial clock line |

</div>

#### RAW Signal Header

<div align="center">

| Pin Label | Function | Description |
|-----------|----------|-------------|
| VCC | Power Supply | Module power supply |
| GND | Ground | Common ground reference |
| SIGNAL | Raw Sensor Signal | Direct DRV5055 output signal |

</div>


## Topology

> **Pending:** the topology image for this revision is in preparation.

<div align="center">

| Ref. | Description |
|------|-------------|
| DRV5055 | DRV5055A3QDBZR Ratiometric Linear Hall Effect Sensor |
| IC1 | PY32F003L24D6TR Microcontroller / I2C Interface |
| J1, J3, J4 | I2C JST 4-pin, 1.0 mm pitch connectors |
| J2 | RAW Signal Header |
| PWR | Power status LED (red) |
| USR_LED | User / status LED (orange) |
| TP | Test points |

</div>


## Hardware Architecture

The module uses the following signal architecture:

**DRV5055 → Raw Sensor Signal → microcontroller → I2C**

The DRV5055 generates an analog voltage proportional to the magnetic flux
density. This signal is acquired by the onboard PY32F003, which can process
the sensor information and expose it through the I2C interface.

In parallel, the unprocessed sensor signal remains available through the
**RAW Signal Header**:

**DRV5055 → RAW Signal Header**

This architecture allows the module to be used both as an I2C magnetic field
sensor and as a platform for direct access to the DRV5055 signal.


## Board Views

<div align="center">

<img src="./resources/unit_top_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.png" width="300px" alt="Top view">
<img src="./resources/unit_btm_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.png" width="300px" alt="Bottom view">

</div>


## Dimensions

> **Pending:** the dimensions drawing for this revision is in preparation.


## Reference

- [DRV5055 Datasheet](https://www.ti.com/lit/ds/symlink/drv5055.pdf)
