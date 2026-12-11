## **5 Board Operation** {#board-operation}

### **5.1 First Measurements**

1. With the system unpowered, confirm J1 polarity and connect ground, 3.3 V,
   SDA and SCL. For DDP acquisition, confirm JP1 continuity.
2. Set the host bus to 100 kHz for initial bring-up. Power on and look for the
   red power LED. Scan the bus for the factory address `0x29`, or the stored
   address if the module has been configured before.
3. Read protocol, ID and capabilities using DDP. Expect protocol 1.0, ID
   `0x0109` and the `ANALOG_INPUT` bit for the DRV5055 profile.
4. Read `HALL_READ` periodically. Observe the valid baseline before bringing
   a magnet near the active end of the board. Reverse its pole and verify that
   the code moves in the opposite direction.
5. If the application uses J2, verify the analog voltage against GND with a
   high-impedance meter. With no applied field, the voltage should be near
   half of the measured supply. Verify that the chosen ADC range can capture
   the expected output swing.

Use the first samples to check wiring and sign. Measure baseline variability
and the required timing in the actual assembly before selecting a host polling
rate, threshold or filter.

### **5.2 Arduino Integration**

Install the DevLab Hall Effect library and its `DevLabDDP` and
`DevLab_Interface` dependencies. The included sketch selects the connector
on the Pulsar targets and uses default `Wire` wiring on other hosts.
Match the chosen instance and pins to the assembly.

| Call | Use |
|---|---|
| `begin()` | Initialize the host and identify a compatible Hall firmware device. |
| `deviceInfo().capabilities` | Check `DDP_CAP_ANALOG_INPUT` before starting acquisition. |
| `protocol().readCommand(...)` | Read `READ_ADC0` and validate the full two-byte payload before applying the 12-bit range check. |
| `readMilliTesla(field)` | Obtain a nominal field estimate for the analog profile. |
| `printInfo(Serial)` | Report address and firmware information for diagnostics. |

The current DDP driver's `readHallRaw()` masks the reply to 12 bits. On that
path an ADC failure of `0xFFFF` becomes 4095 before the caller sees it. The
example reads the complete `READ_ADC0` response through the shared DDP master
to preserve the failure sentinel.

The example starts with 100 kHz, the factory address and 115200 baud for serial
output. Adapt the address in its constructor when connecting a configured board.
The acquisition sketch and installation steps are available in the repository.
[Arduino DDP example and software guide](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/tree/main/software).

### **5.3 MicroPython Integration**

Copy the repository's `devlab_ddp.py` to the host's `/lib/` directory, set the
I2C bus and pins in `ddp_drv5055.py`, then run the script. It checks the device
profile and prints valid 12-bit samples. The pin constants belong to the host
board. Change the address in the script to match the target, especially when
several Hall modules are attached.
[MicroPython examples](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_drv5055_hall_effect_sensor_module/tree/main/software/examples/i2c/micropython).

### **5.4 Multiple Targets and Recovery**

With several modules of the same factory address, connect one at a time and use
the verified DDP address setter to configure a free address. After configuration,
allow the target to restart, verify `GET_I2C_ADDR` and DDP identity at the new
address, and update the host application. Record the address on the wiring
plan and check it again after cycling power.

| Symptom | Check in this order |
|---|---|
| No power indicator | Supply voltage at J1/J2, connector orientation and ground. |
| Power indicator, no scan result | SDA/SCL pin assignments, bus voltage, address already configured, cable continuity, and other devices holding the lines low. |
| Scan sees the address but metadata fails | Shared address, incorrect bus speed or I2C transaction format. Verify with one target at 100 kHz. |
| Identity correct but no magnetic response | Analog capability, JP1 continuity and a comparison with J2. |
| Repeated invalid samples | Separate transport failures from the ADC sentinel. Check power and firmware, then rerun the profile check. |
| Values drift after mounting | Check the baseline in the installed sensor, nearby steel, magnet alignment and supply/reference conditions. |

After initialization, poll at a chosen interval with a finite retry delay.
Report a failed sample separately in the host, retain its timestamp, and use a
fresh reading when the bus recovers. The host can repeat identification if a
module was reset or replaced.

### **5.5 Commissioning Workflow**

Run these checks on the intended supply and host, then repeat them with
the mechanical fixture and final harness installed.

| Step | Action | Expected observation |
|---|---|---|
| Visual identification | Match the board markings, record U1 orientation and confirm the intended connector. | DRV5055 board marking and a cable whose signals match the connector. |
| Power | Measure VSYS at the module while it is connected. | Voltage within the chosen integration condition with a stable ground reference. |
| Digital discovery | Scan and query DDP while one target is connected. | The configured address, ID `0x0109`, protocol 1.0 and the analog capability bit. |
| Analog baseline | Measure J2 SIG and read ADC codes with the magnet away. | Similar normalized voltage and ADC codes after allowing for transfer and measurement error. |
| Polarity test | Apply and then reverse the same magnet without changing the gap. | Voltage and valid ADC codes move in opposite directions with respect to baseline. |
| Travel and repeatability | Traverse the mechanical range and return to the start. | The code falls within the fixture's measured envelope at each repeatable position. |
| Final harness | Connect the other targets and run concurrent application traffic. | Every target remains identifiable and the Hall sample cadence meets application needs. |

For the polarity check, use the sensor end near J2. Move the magnet slowly
at first so the host can show stable samples at each endpoint. If either
pole produces a flat response over part of the travel, start again at a
larger gap to isolate saturation from a firmware or wiring problem.

### **5.6 Address Management and Trace Checks**

Use the stored address as part of the host's board configuration. A
replacement board can arrive at the factory address even when the prior
board used a different one. Identify the new board by installing it alone,
confirm the actual address, and assign the position's expected address
before connecting the other targets. Record both address and physical
position to avoid confusing boards that share the same ID.

The DDP setter issues the configuration command and reads an
acknowledgement from the old address, then sends the new 7-bit address as
a separate byte and reads a second acknowledgement from the old address.
After the module persists the address and restarts, the library verifies
it at the new address. Use this operation only during configuration.
Ordinary reads and polls leave the stored address alone.

| Checkpoint | How to isolate an unexpected result |
|---|---|
| New address already acknowledges before configuration | Disconnect the original target and identify which other device owns the requested address. |
| Command is acknowledged but verification fails | Pause measurement and scan a one-target bus at the old and requested addresses. Read identity at any responding address. |
| New address works until power is cycled | Verify the target being queried and whether its address source is Flash. Check supply stability during configuration. |
| Another board responds after reconnecting the harness | Record the scan with each branch independently, then assemble a unique address list. |
| Scan consistently succeeds but replies read all ones | Capture command writes and separate reads with a logic analyzer. Inspect ACK markers, pull-ups and processing interval. |

For a capture at the factory address, an analyzer can show 7-bit address
`0x29`, or it can display `0x52` and `0x53` with the write/read bit included.
Use `0x29` in the Arduino or MicroPython API. Annotate the style of address
display when sharing a trace.

### **5.7 Raw-Only and Simultaneous Acquisition**

For raw-only bring-up, connect the regulator or the I2C harness supply to the
module, then reference the host ADC to the same ground. On a host ADC set
to an input range below the expected output swing, use a suitable external
front end or a host configuration with adequate range. Measure VSYS and
SIG at J2 to compare the external ADC output to a voltmeter before connecting
the magnet fixture.

When sampling both paths, capture a stationary field first. Read the raw
voltage and the module pickup without moving the magnet and normalize
using the measured supply. Next capture motion, recording the timestamps
for both routes. Compare the aligned waveforms in a region that stays
within both ADC ranges. Differences during fast motion may be explained
by the acquisition windows and trigger times.

| Logged field | Example value | Purpose |
|---|---|---|
| Transport and sample time | DDP OK, 2450 ms | Identify missing or delayed data. |
| DDP code and target | 2234, `0x29` | Compare with the raw path and distinguish module positions. |
| Analog voltage and rail | 1.80 V SIG, 3.30 V VSYS | Normalize the external reading and detect supply shifts. |
| Fixture | Pole A, nominal gap | Reproduce the measurement. |
| Host decision | Valid, field estimate enabled | Trace downstream results back to accepted samples. |

These values illustrate the log fields. Set rates and acceptance limits
from characterization of the specific host, fixture and module assembly.

### **5.8 Reading a Sample in an Arduino Application**

Once the Hall driver has verified the DDP identity and the application
has checked the analog capability, the following read preserves the
whole response. The library handles the DDP write, processing wait and
read through its configured Wire interface.

```cpp
uint8_t sample[2];
if (!hall.protocol().readCommand(hall.address(), CMD_READ_ADC0,
                                 sample, sizeof(sample), 5U)) {
  // Record an I2C transaction failure.
  return;
}

const uint16_t raw = uint16_t(sample[0]) | (uint16_t(sample[1]) << 8);
if (raw > 4095U) {
  // Record an invalid ADC response and defer the application decision.
  return;
}

// Use the same calibration and timing for all valid values in this path.
const int32_t delta = int32_t(raw) - int32_t(baseline);
```

Declare `baseline` from a measured valid sample average. Use signed
arithmetic for the difference so readings below baseline produce
negative values. The `hall` object's bus, address and clock should match
the assembly under test. Consult the host board's Arduino configuration
to locate its default `Wire` pins. Use `begin(sda, scl, clock)` with the
appropriate Wire instance when the core supports configuring them.

### **5.9 Recovering the Host Measurement State**

After a bus problem, wait for the bus to become available and query the
target again at its configured address. Verify protocol, device and
capabilities before restoring sampling. Reset any filter history that
assumes samples arrive at a steady cadence. Reuse a stored baseline only
when the same sensor, supply condition and fixture are verified.

| State | Entry evidence | Action in the application |
|---|---|---|
| Initializing | New session or device configuration changed | Verify target profile, initialize counters and select the calibration. |
| Acquiring | Valid reply in range | Timestamp the value, then update the filter or decision. |
| Sample unavailable | Failed transaction or invalid code | Log the reason and keep the failed value out of the filter. |
| Rechecking | Repeated failures, or a reset or replacement detected | Verify I2C address, DDP identity and analog capability again. |
| Back in service | Verified profile and a fresh valid sample | Resume processing with a valid baseline and recorded timing. |

A time-based debounce that saw its first crossing before a long
communication gap should restart or explicitly account for the gap.
A state based on stale data should retain its last successful timestamp
so callers can apply an application-specific timeout.

### **5.10 Host Board Wiring and Integration Checks**

| Host or core | Bus used by the example | Pin selection |
|---|---|---|
| UNIT Pulsar ESP32-C6, Arduino | `Wire` | Explicit GPIO6 for SDA and GPIO7 for SCL. |
| UNIT Pulsar RP2350, Arduino | `Wire1` | GPIO24 and GPIO25 from the variant's default `Wire1` mapping. |
| Other Arduino variants | `Wire` | Use the selected variant's default SDA and SCL, or adapt the bus instance and pins to your wiring. |
| MicroPython | `machine.I2C` | Set bus instance, SDA and SCL to a combination supported by the host. |

A board's built-in connector can be attached to a different I2C peripheral
from the one named `Wire` in the board package. The C++ scanner and the Hall
sketch use the same pin selection, so compare their outputs with the same
cable. If using a different core or a breakout wired to GPIO pins, check
the variant definition and the host pinout before editing both sketches.

Start with the serial monitor connected and the module on a compatible
rail. Record the scanner's responding address and the Hall sketch's
reported identity. If the scanner finds a device only when probing a
different bus, change the Hall object to that I2C instance. If the address
is correct and the sketch rejects the capability, inspect which Hall
firmware build has been flashed and read the module info independently.

A successful sketch build verifies the API and target pin selection
during compilation. On a powered assembly test idle, field approach, pole
reversal and return to baseline. Compare the baseline with J2 if there is
any disagreement between the expected polarity and the code. For multi-host
setups, test each host separately on the same module and record bus
frequency, rail voltage and sample availability before changing settings.

When placing the module behind an I2C multiplexer, select the desired
channel before initialization and before every group of DDP operations
on that target. Keep channel changes outside the interval from the DDP
command write through the reply read. On a shared host using several
tasks, protect that entire exchange so writes from other tasks do not
replace the response pending for this target.
