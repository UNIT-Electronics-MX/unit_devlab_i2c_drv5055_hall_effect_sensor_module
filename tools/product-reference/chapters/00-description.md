## **Description**

The DevLab I2C DRV5055 Hall Effect Sensor Module (MPN **UE0139**) measures magnetic flux density with a TI DRV5055A3. The onboard PY32F003 samples the sensor output and returns it through the DevLab Device Protocol (DDP) over I2C, while J2 exposes the direct analog voltage. This manual describes the DRV5055A3 component, the signal and power paths on the PCB, and the analog profile of the DDP firmware.

### **Applications**

- Magnet position and proximity measurement.
- Linear or rotary motion characterization.
- Lever, joystick, and open/close sensing.

### **Hardware Features**

- TI DRV5055A3 bipolar ratiometric Hall sensor with an analog output near half of the supply at zero field.
- Puya PY32F003 controller returning a 12-bit ADC code as two little-endian bytes, DDP device ID `0x0109`.
- Shared I2C bus at J1, J3, and J4 with factory address `0x29`, and a direct analog output at J2.

### **Using This Manual**

| Integration task | Section |
|---|---|
| Identify the board and its controls | [The Board](#board-description) |
| Select supply and interface conditions | [Ratings](#ratings-and-specifications) |
| Interpret voltage, ADC counts, and magnetic polarity | [Functional Overview](#functional-overview) |
| Connect an I2C host or external ADC | [Connectors and Pinouts](#connectors-and-pinouts) |
| Bring up the module and diagnose failures | [Board Operation](#board-operation) |
| Place the board and magnet in an assembly | [Mechanical Information](#mechanical-information) |

Part ratings come from the manufacturers. Board routing comes from the released schematic and drawings. DDP behavior comes from the firmware revision listed in Chapter 8. Chapter 9 records the release metadata and board characterization items that still need confirmation.
