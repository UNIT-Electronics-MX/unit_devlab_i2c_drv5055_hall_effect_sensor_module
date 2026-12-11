## **2 Ratings** {#ratings-and-specifications}

### **2.1 Board Integration Conditions**

| Parameter | UE0139 integration detail |
|---|---|
| Power rail | The connectors label it `VCC`. The schematic calls it `VSYS` and uses it for the DRV5055, MCU and I2C pull-ups. |
| Initial bench supply | 3.3 V regulated with a compatible host and shared ground. Bring up one module first at 100 kHz. |
| Bus levels | SDA and SCL pull up to the board rail through 10 kΩ resistors. Check the host's I/O levels before wiring, especially with a 5 V supply or other parallel pull-ups. |
| Raw output | Single-ended, ground-referenced sensor voltage at J2. Use a high-impedance input with a range suitable for the sensor supply. |
| Board electrical qualification | Complete-module supply range, current consumption, current available at the connectors, and temperature limits are unspecified. |

The DRV5055 and PY32F003 have different supply limits. Choose the integration
voltage from the whole setup, including the sensor, I2C host, any translator,
and the voltage that reaches the external ADC at J2. The board's power and user
indicators also contribute to module supply current.

### **2.2 DRV5055A3 Component Characteristics**

| Characteristic | At 3.3 V | At 5 V |
|---|---:|---:|
| Recommended sensor supply range | 3.0–3.63 V | 4.5–5.5 V |
| Quiescent output at zero field, typical | 1.65 V | 2.5 V |
| A3 sensitivity at 25 °C, typical | 15 mV/mT | 25 mV/mT |
| A3 linear field range at 25 °C, minimum | ±88 mT | ±85 mT |
| Sensor supply current at zero field, typical / maximum | 2 / 4 mA | 3 / 5 mA |

The component has a typical sensing bandwidth of 20 kHz. The board-level
acquisition rate depends on the ADC, firmware transaction handling and host
polling. The datasheet defines its sensitivity and linear range with specified
test conditions. Use those conditions when evaluating an assembly across
temperature or near saturation. The raw header shares the driven sensor output
with the ADC when the bridge is closed. Keep external loading small.

### **2.3 PY32F003L24D6TR Controller Characteristics**

| Characteristic | MCU component specification |
|---|---|
| Core and memory | 32-bit Arm Cortex-M0+, 16 KB Flash, 2 KB SRAM for the x6 part |
| Operating supply | 1.7–5.5 V within Puya conditions |
| Operating ambient temperature | −40 to +85 °C for the specified MCU |
| Analog input | 12-bit ADC. UE0139 uses PA2 / ADC channel 2. |
| I2C peripheral | Standard-mode and Fast-mode. The firmware reference configures 400 kHz. |

### **2.4 Digital Interface and Firmware Characteristics**

| Parameter | Analog firmware profile |
|---|---|
| Protocol | DevLab Device Protocol 1.0 |
| Device ID | `0x0109`, shared by the Hall firmware variants |
| Reported firmware / hardware | 1.1 / 1.0 |
| Factory I2C address | `0x29` (7-bit) |
| Configurable address range | `0x08`–`0x77`, with configuration stored in MCU Flash |
| Acquisition | On demand. Four 12-bit conversions averaged after a discarded settling conversion. |
| Result encoding | Unsigned 16-bit little-endian. `0`–`4095` is the ADC code domain. `0xFFFF` indicates acquisition failure. |
| Analog capabilities | `I2C_CONFIG`, `ANALOG_INPUT`, `SENSOR_DATA`, `WATCHDOG`, `PERSISTENT_CONFIG` (`0x00000199`) |

The Arduino host stack uses the Hall-effect driver with `DevLabDDP` and
`DevLab_Interface`. MicroPython and other I2C hosts can implement the same wire
transactions if their hardware and runtime expose a compatible I2C controller.

### **2.5 Resolution and Uncertainty**

Resolution is the change represented by one nominal ADC code. Accuracy depends
on how closely the inferred field matches a known applied field. With the ADC
reference tied to the sensor rail, one code represents about 0.81 mV at
3.3 V and 1.22 mV at 5 V. Using the typical sensitivity at each supply, this
corresponds to approximately 0.054 mT and 0.049 mT respectively.

| Contribution | What can be observed | What to record |
|---|---|---|
| Sensor zero-field offset | TI specifies a 1.59–1.71 V output at 3.3 V and 25 °C for zero applied field. That span alone corresponds approximately to codes 1973–2122. | Baseline at the installed operating point after supply settles. |
| Sensitivity variation | Boards can report different changes in code for the same known field step. | Raw codes and applied field at two or more reference points. |
| Supply and reference | Raw voltage changes with the rail even when the normalized ratio is similar. | Measure VSYS and record which ADC uses it as a reference. |
| Temperature | Offset, sensitivity and magnet flux can shift with temperature. | Baseline and span through the intended operating range. |
| Quantization and noise | Stationary samples can move by several codes around the same level. | Range or standard deviation of valid samples at each test point. |
| Fixture tolerance | Gap, package alignment and ferromagnetic parts alter the field seen by the sensor. | Mechanical dimensions and assembly state for each dataset. |

The A3 component includes temperature compensation intended for magnets with
the temperature behavior described by Texas Instruments. Verify the assembled
response with the chosen magnet material and fixture. When comparing samples,
keep the number and spacing of conversions consistent.

### **2.6 Bus and Acquisition Limits**

The 20 kHz sensor bandwidth describes changes at the sensor output. A DDP read
includes a command transfer, analog acquisition, a processing interval, a
reply transfer and host processing. A host that waits 5 ms for processing
and 100 ms between prints therefore delivers roughly nine or ten samples
per second under otherwise light load. A faster bus shortens the transfers
while leaving the example delay and ADC operation in place.

| Quantity | Source of the value |
|---|---|
| ADC resolution and averaging policy | Firmware configuration and Hall conversion routine |
| Bus clock | Host's actual SCL rate, target configuration, wiring and pull-ups |
| Nominal interval in the example | DDP processing delay plus 100 ms after each report |
| End-to-end rate and jitter | Timestamps from completed valid samples on the intended host |
| Shortest event captured | Fixture input, acquisition interval, filtering and decision policy |

For timed measurements, use a hardware ADC clock at J2 or measure sustained
DDP throughput with timestamps on the target application. Derive a minimum
event width from repeated trials at different phases relative to the host
polling interval. Include errors and retries when calculating usable throughput.
