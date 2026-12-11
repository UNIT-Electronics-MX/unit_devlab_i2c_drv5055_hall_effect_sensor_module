## **9 Appendix**

### **9.1 Schematic and Revision Identifiers**

![Released UE0139 schematic preview.](../assets/board-schematic.png){width=6.20in}

The source file name identifies UE0139 as V1.0.0. Its title block says DRV5013
and revision 2.0. The sensor symbol on the circuit specifies
`DRV5055A3QDBZR`, and the board views are marked DRV5055. This manual uses the
part specified in the circuit and the analog firmware profile. Record the PCB
markings and the DDP hardware and firmware versions when comparing samples.
[Released schematic PDF](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/blob/main/hardware/unit_sch_v_1_0_0_ue0139_i2c_drv5055_ratiometric_linear_hall_effect_sensor.pdf).

### **9.2 Characterization Record**

| Record | Capture for the tested configuration |
|---|---|
| Hardware and software | PCB markings, installed part verification, DDP identity, capabilities and versions. |
| Power and bus | Loaded VSYS, supply current in each test mode, actual bus frequency and wiring. |
| Magnetic fixture | Magnet part and polarity, distance from U1, direction of motion and nearby mounting materials. |
| Raw and digital acquisition | J2 voltage, ADC baseline, slope, minimum/maximum codes, transport errors and ADC failures. |
| Operating limits | Conditions across temperature and supply, worst-case response time, and the field or travel at the onset of saturation. |

The assembled-module supply limits, full temperature range, transfer accuracy,
noise floor and guaranteed acquisition timing require module-level validation.

### **9.3 DDP Frame Examples**

The following table shows separate command and reply transactions, with the
values expected from the referenced firmware profile. Variable sensor data
is illustrative. LE means the least significant byte arrives first.

| Transaction | Command bytes | Reply bytes | Interpretation |
|---|---|---|---|
| Get protocol | `04` | `01 00` | DDP 1.0 |
| Get device ID | `00` | `09 01` | Hall device `0x0109` |
| Get firmware version | `01` | `01 01` | Firmware 1.1 |
| Get hardware version | `02` | `01 00` | Hardware 1.0 as reported by firmware |
| Get capabilities | `03` | `99 01 00 00` | `0x00000199` with bit 3 set for analog input |
| Get active address | `20` | `29` | Factory 7-bit address |
| Read PA2 | `60` | `00 08` | Illustrative ADC code 2048 |
| Read Hall sample | `80` | `BA 08` | Illustrative ADC code 2234 |
| Read Hall sample on ADC failure | `80` | `FF FF` | ADC failure sentinel |

Check the transaction envelope first. On a bus analyzer, each successful
two-byte read is preceded by a successful one-byte command write. The host
supplies the clocks for both reply bytes and ends the read after the second
byte. Decode the payload only after validating the operation status and
length. A scanner uses address acknowledgement alone, which establishes bus
presence without verifying the device or profile.

### **9.4 Acceptance Record for Each Assembly**

| Verification | Data to retain | Acceptance basis |
|---|---|---|
| Electrical power | Rail at idle and during reads, current, supply settings | Validated limits of the chosen customer assembly |
| Profile | Protocol, versions, address, device ID, capabilities | Match for UE0139 analog measurement |
| Raw reference point | J2 and normalized ADC value with a stationary magnet | Measurement agreement within the characterized tolerance |
| Field travel | Code at each defined position in both directions | Monotonic region, endpoints within the calibrated range |
| Threshold transitions | Enter and exit code, actual gap, time to report | Application's detection and response tolerances |
| Bus expansion | Scan list, measured clock, valid sample intervals and any failures | Acceptance with final target count and harness |
| Power cycle | Address, baseline and first valid sample after restart | Preserved configuration and valid sample recovery |

Attach the mechanical fixture revision, firmware revision and data log to
the record. If failure count or response timing is relevant to the design,
include how long the test ran and the total number of attempted readings.
A test with no observed failures is reported together with the test duration
and operating conditions so it can be compared with future runs.

### **9.5 Bench Fault Isolation**

These checks help distinguish the signal path from an I2C or firmware
configuration problem. Start with one board and change one condition
at a time. Restore the initial fixture and verify a known field response
after completing the checks.

| Observation to provoke or reproduce | Monitor | Expected distinction |
|---|---|---|
| Stationary field followed by a pole reversal | J2 voltage, valid ADC code and sign | Both paths agree on the direction of change after subtracting baseline. |
| Module accessible with an open JP1 on a service sample | DDP identity and J2 polarity response | The bus and raw output remain available. The ADC loses its physical connection to U1. |
| Disconnected or unpowered I2C target | Host scanner and DDP command status | A bus error is visible before there is a two-byte ADC result. |
| ADC failure code captured or injected in a host test | Unmasked payload and sample handling | `0xFFFF` is rejected before threshold and calibration arithmetic. |
| Two devices configured to the same address | Individual scans and verification of replies | Each target works alone. Joining them without a unique address makes the reply unreliable. |
| Magnet motion faster than the host poll interval | Timestamped ADC/DDP and position trigger | A waveform transition can fall between DDP samples even while each reported code is valid. |

For a report, record the initial and final configuration, the change that
exposed the failure, the exact observed bytes or voltage and whether
restoring that condition reproduced normal behavior. Use the firmware's
reported version and the physical board label to tie the result to the
correct assembly and build.
