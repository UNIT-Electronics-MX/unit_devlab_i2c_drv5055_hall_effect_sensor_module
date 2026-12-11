## **4 Connectors and Pinouts** {#connectors-and-pinouts}

![UE0139 topology with connector and jumper positions.](../assets/board-topology.png){width=5.40in}

### **4.1 I2C Connectors J1, J3, and J4**

The top view shows J1 fitted. J3 and J4 are positions on the bottom side.
The three 1.0 mm, four-pin positions share the same power and I2C signals.
Use the silkscreen to confirm each orientation. J4 faces the opposite
direction from J3 in the bottom topology.

| Pin | Silkscreen | Schematic net | Connect to |
|---:|---|---|---|
| 1 | GND | GND | Host ground |
| 2 | VCC | VSYS | Compatible regulated supply |
| 3 | SDA | SDA | Host SDA |
| 4 | SCL | SCL | Host SCL |

The board includes pull-ups to VSYS. If additional devices also have pull-ups,
the effective bus resistance falls. Check rise time and logic-low levels on
the finished harness, especially at 400 kHz or if using a level translator.
The PA13/PA14 SWD route shares the SDA/SCL nets with the I2C pin route on the
schematic. Disconnect or isolate the I2C host for SWD service.

### **4.2 J2 Raw Sensor Header**

| Pin | Silkscreen | Schematic net | Function |
|---:|---|---|---|
| 1 | SIG | SIGNAL | DRV5055 output. Connect to a high-impedance analog input. |
| 2 | GND | GND | Ground reference for the measurement. |
| 3 | VCC | VSYS | Same board rail as the I2C connector. |

In the top view with J2 at the top and J1 at the bottom, the raw markings read
`VCC / GND / SIG` from left to right. That visual ordering is pin 3, pin 2,
pin 1. The raw contacts are spaced at 2.54 mm.

### **4.3 ADC Bridge and Test Points**

JP1 is the solder bridge printed `I2C` near IC1. For DDP measurements, verify
continuity of the bridge with power disconnected. J2 connects directly to the
sensor side of JP1. Opening JP1 leaves the J2 path intact and disconnects the
sensor from PA2. The connector I2C lines remain wired.

| Reference | Signal or purpose |
|---|---|
| TP1 | Reset |
| TP2, TP3 | SDA and SCL |
| TP4, TP5, TP6, TP7 | Serial debug connections labeled TX/RX in the schematic |
| TP8, TP9 | VSYS and GND |

### **4.4 Host Wiring**

![UE0139 wiring to a 3.3 V I2C host.](../assets/board-connection.png){width=5.8in}

Use pin 1 of J2 for a voltmeter or ADC input and pin 2 for its common
ground. The cable wire colors in an assembly depend on the chosen harness.
Determine connector pinout from the schematic and board labels.

When the board is powered at J1 and J2 is used for measurement, leave J2 VCC
disconnected unless you also need to monitor that supply. If you power the
board through J2 instead, avoid tying together independent supplies on the
shared VSYS rail.

### **4.5 Harness and Shared Supply**

For a single host and one module, run the supply and ground in the same
harness as SDA and SCL. If chaining through an additional board position,
verify that each connector uses its own physical orientation while
retaining the same logical signals. The rail supplies each attached device
that connects VCC. For modules with separate feeds, verify the rails and
ground paths from their schematics before joining harnesses.

| Connection case | Verify |
|---|---|
| 3.3 V host and module | Match VCC and logic levels, and confirm the measured voltage at the farthest module. |
| Host and module at different logic levels | Use a suitable bidirectional I2C translator and verify the pull-ups on both sides. |
| Analog ADC and DDP together | Keep the same ground. Check the raw pin voltage range at the external ADC and keep the analog input high impedance. |
| Two UE0139 targets | Assign separate I2C addresses in isolation before joining them to the harness. |
| Several buses through a multiplexer | Confirm the selected channel before attributing a reading to a board. Log the channel alongside its address. |

With one 10 kΩ pull-up per line on each module, two such modules in
parallel give 5 kΩ per line before including the host pull-ups. Three
give approximately 3.3 kΩ. This affects the rise time and the current
the devices must sink when pulling a line low. Check both SCL and SDA at
the farthest device. If data becomes unreliable after expanding the harness,
return to 100 kHz with one device, then add one branch at a time and
compare the waveforms with the component and host limits.
