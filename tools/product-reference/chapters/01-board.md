## 1 Board Description {#board-description}

UE0139 measures the signed magnetic flux density along the sensitive axis of the
DRV5055A3. The PY32F003 converts the sensor voltage to a 12-bit sample for I2C.
A separate header exposes the same sensor voltage to an external instrument
or ADC.

![UE0139 top view.](../assets/board-top.png){width=1.80in}

![UE0139 bottom view.](../assets/board-bottom.png){width=1.80in}

| Board item | Function |
|---|---|
| DRV5055A3QDBZR | Linear ratiometric Hall sensor. Its output rises or falls from mid-supply with the field component along the sensitive axis. |
| IC1 | PY32F003L24D6TR integrates the ADC and runs the I2C target firmware. |
| J1 / J3 / J4 | Three positions wired in parallel to the same I2C bus and supply. Check the board for installed connectors. |
| J2 | Direct analog output, ground and supply rail. |
| I2C solder bridge | Connects the sensor output to the MCU PA2 ADC input when closed. |
| PWR1 / USR_LED | Red power indicator and orange indicator wired to PB5. |
| R2 / R3 | 10 kΩ pull-ups on SCL and SDA to the board supply. |
| TP1 to TP9 | Reset, I2C, serial and power access for board debug. |

Use the top markings to identify the raw header before connecting a cable. The
solder bridge marked `I2C` is in the analog route to PA2. Chapter 4 gives its
relationship to the raw output and bus, as well as the connector numbering.

### 1.1 Trace the board from input to output

Start at the J2 end when examining a physical board. U1 is the
three-terminal sensor next to that connector. The sensor output and ground
are accessible at J2, so both rail and sensing voltage can be checked at
that end while the controller communicates through J1. IC1 and JP1 are in
the middle of the PCB. J1 and the power indicator are at the other end.

| Signal | Follow on the board or schematic | Test point in a powered setup |
|---|---|---|
| Power | From J1 VCC or J2 VCC through the shared VSYS net | Measure VCC relative to GND at the module while it is connected. |
| Sensor output | From U1 OUT to J2 SIG and the input side of JP1 | Probe J2 SIG while applying a stationary magnetic field. |
| ADC input | From the other side of JP1 to PA2 at IC1 | Use the DDP ADC code to verify the route. Check continuity with power off if needed. |
| I2C data | From J1/J3/J4 SDA to IC1 with a pull-up to VSYS | Observe SDA at the connector or TP2 during an I2C transaction. |
| I2C clock | From J1/J3/J4 SCL to IC1 with a pull-up to VSYS | Observe SCL at the connector or TP3 and verify clock rate. |

Record the raw signal and DDP responsiveness independently during
troubleshooting. Power reaches the sensor and MCU through the same rail,
while JP1 controls whether the sensor signal reaches the MCU. It is
possible to have a powered sensor and a responsive bus with an interrupted
signal path between them. The J2 measurement identifies which side of JP1
to inspect.

### 1.2 Board identification at service time

Use the MPN and the DRV5055 marking to match the manual to the assembled
product. During firmware replacement, also record the advertised DDP
hardware and firmware versions, analog capability and active address.
The same address and ID can identify a different Hall firmware profile,
so verify the completed analog transaction against a known test field
after reprogramming. Use the schematic package and routing to verify
the actual board if its markings differ from the illustrations.
