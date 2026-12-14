## **3 Functional Overview** {#functional-overview}

### **3.1 Functional Block Diagram**

```text
Field along sensor axis
         |
         v
   DRV5055A3 OUT -----+--------------------> J2 SIG (analog voltage)
                     |
                     +-- I2C bridge closed --> PY32 PA2 / ADC
                                                 |
                                       12-bit code via DDP
                                                 |
                                      J1 / J3 / J4 --> Host
```

| Block | Input | Output or observable behavior |
|---|---|---|
| DRV5055A3 | Signed field component along its sensitive axis | An analog voltage centered near half of the supply. A north or south pole facing the package drives the voltage in opposite directions. |
| J2 raw header | Sensor output net | Direct analog voltage. An external ADC samples at its own rate and uses its own reference. |
| I2C solder bridge | The same sensor output net | With the link closed, PA2 receives the voltage. Open, J2 still exposes the sensor and the MCU can still respond on I2C. ADC measurements then lose their connection to the sensor. |
| PY32F003 | PA2, VDDA reference, DDP command | One 12-bit sample returned as two little-endian bytes following a command. |
| Host | Raw ADC result and the application's calibration | Delta from baseline, field estimate, threshold state or position. |

The sensor responds to the field component perpendicular to the package. With
a fixed magnet, the signal depends on pole orientation, distance, angle and
nearby magnetic material. Record which magnet face and direction correspond to
positive motion in the assembled product. With an identical magnet moving across
the sensor face, a change in the angle of the field can change both the
magnitude and the sign.

### **3.2 Operating Modes and Acquisition Paths**

| Requirement | Board ADC over DDP | External ADC at J2 |
|---|---|---|
| Value delivered | 12-bit ratio to the board supply, encoded in two bytes | Voltage relative to J2 GND, sampled by the host |
| When conversion occurs | The firmware samples PA2 when the host sends a read command | The host ADC or instrument controls acquisition |
| Reference | MCU analog supply tied to the board rail | Host ADC reference. Capture rail voltage too if you need a normalized ratio. |
| Wiring | Supply, ground, SDA and SCL | Ground and SIG. If also supplying the module at J2, coordinate the source with any connected bus supply. |
| Error handling | Check I2C status, DDP identity, payload length and 12-bit range | Check wiring, input range, common ground, ADC calibration and voltage clipping |

A DDP read starts one settling conversion and discards it, then averages four
conversions and returns the integer result. Use one read per application
sample. The averaging is fixed in the analog firmware profile. A moving
average, median filter or additional settling policy belongs in the host and
should be logged with the measurement when it affects latency.

When comparing J2 and DDP, keep the magnet stationary. Use the measured rail
voltage and approximate `code = 4095 × V_SIG / V_SYS`. Sample timing, offset,
reference variation and quantization can produce a small difference even when
both paths are working.

#### **3.2.1 Indicators**

| Indicator | Interpretation |
|---|---|
| Red PWR1 | Check for power before scanning the bus. |
| Orange USR_LED | Connected to PB5. The documented analog profile provides no LED control command. |

Use the ADC result to check the magnetic response. Neither indicator establishes the field strength.

### **3.3 DDP Identity and Transaction**

Start at 100 kHz and check the factory address `0x29` (7-bit) unless a different address was saved. Confirm both ID `0x0109` and the analog input capability before decoding Hall data.

#### **3.3.1 DDP Functions**

| Command | Code | Response | Use |
|---|---:|---|---|
| GET_DEVICE_ID | `0x00` | 2 bytes, LE | Identify Hall firmware as `0x0109`. |
| GET_FW_VERSION / GET_HW_VERSION | `0x01` / `0x02` | Major and minor bytes | Record the device-reported versions. |
| GET_CAPABILITIES | `0x03` | 4 bytes, LE | Check `ANALOG_INPUT` before using the analog commands. |
| GET_PROTOCOL | `0x04` | Major and minor bytes | Confirm DDP compatibility. |
| GET_I2C_ADDR | `0x20` | 1 byte | Read the active 7-bit address. |
| SET_I2C_ADDR | `0x21` | Staged acknowledgements | Request an address change using the sequence in Board Operation. |
| SAVE_CONFIG | `0x22` | 1 status byte | Save configuration. Success returns `0x00`. |
| GET_I2C_STATUS | `0x24` | 1 byte | Distinguish the default address (`0`) from a stored address (`1`). |
| READ_ADC0 | `0x60` | 2 bytes, LE | Read PA2 as a raw ADC code. |
| HALL_READ | `0x80` | 2 bytes, LE | Read the same PA2 conversion through the Hall-specific command. |

The host writes the command byte with STOP, gives the module time to process
it, and starts a two-byte read with STOP. The MicroPython driver allows 5 ms
between transactions for the Hall command. For commands `0x60` and `0x80`,
`00 08` decodes to 2048, a nominal midpoint reading. `FF FF` is the firmware
ADC error sentinel. Treat either a failed transport or an invalid ADC code as
a missing sample. A valid code of zero is distinct from both failures.

The firmware repository also defines DRV5013 and DRV5032 profiles. Those
profiles report digital input capability and return one byte for `0x80`.
Check the identity together with the announced analog capability to distinguish
the UE0139 firmware profile expected by this guide.

Select the response length from the installed firmware profile. The DRV5055 analog build returns two little-endian bytes from `0x80` and `0x60`. Reject `0xFFFF` as an ADC failure before converting the sample to voltage. The documented DRV5013 and DRV5032 digital builds use `0x80` or `0x40` for one byte, with bit 0 set when a magnet is detected. The analog selector `0x60` is unavailable in those digital builds.

### **3.4 Interpreting Voltage and Codes**

For the sensor component in its linear region, the model is
`V_SIG ≈ V_Q + S × B`, where `V_Q` is the zero-field output, `S` is the
sensitivity at the operating voltage and `B` is signed flux density in mT.
With the ADC reference tied to the same supply that powers the sensor, use
the corresponding ratio:

```text
ratio   ≈ raw / 4095
B (mT) ≈ (raw - raw_zero) / (4095 × (S / V_SYS))
```

Here `raw_zero` is the average baseline measured for the installed module with
the intended zero-field condition. With typical A3 sensitivity at 3.3 V, this
gives about 18.6 counts/mT. If the baseline is 2048 and the valid reading is
2234, the difference of 186 counts represents about +10 mT. A reading of 1862
corresponds to about −10 mT under the same assumptions. At 5 V the typical
slope is about 20.5 counts/mT. Measure zero and slope for the operating supply
and fixture if field accuracy matters.

The Arduino driver's `readMilliTesla()` uses the nominal midpoint and
normalized slope of 0.005 per mT. Log validated raw codes for applications that use a
measured baseline or a slope calibrated for the actual supply. Delay or reject
the field conversion when the code is invalid or the sensor output has entered
its limiting region.

### **3.5 Calibration and Application Behavior**

1. Wire one module with a common ground and verify valid codes with the magnet
   away. Log several readings at rest to establish offset and noise.
2. Fix the board in its final orientation. Move the same magnet through the
   intended path and record the code and J2 voltage at repeatable positions.
   Include both end positions and any point where the field changes sign.
3. For field measurement, apply two known field levels within the linear range
   and calculate counts/mT from their differences. For position measurement,
   use measured position and code pairs in a monotonic part of the travel.
4. For proximity detection, choose separate enter and exit thresholds outside
   the measured baseline noise. Use a hold time or a count of consecutive valid
   samples if the mechanism vibrates near the boundary.
5. Check the endpoints and thresholds across mounting tolerance, supply and the
   application's operating temperature. Save the baseline, slope, orientation
   and raw invalid-sample count with validation results.

Calibrating with the magnet installed removes the field already present in the
selected baseline. It is suitable for detecting changes from that position.
A field measurement relative to zero flux requires a zero-field reference or
an independently known offset. In rotating assemblies, the output follows the
projected field component. Measure the response across the full rotation
before mapping a code to a unique angle.

### **3.6 Diagnostic Patterns**

| Observation | Likely boundary to isolate | Check |
|---|---|---|
| J2 changes with the magnet and ADC codes float or stay fixed | Sensor-to-MCU connection | Verify continuity across the I2C bridge and fit of the expected analog profile. |
| J2 and ADC both flatten at the extremes of travel | Sensor output range or magnet geometry | Move the magnet farther away or check its orientation and supply. |
| J2 reacts opposite to the application's sign convention | Magnet and package orientation | Log both polarities and set the application's positive direction from the final fixture. |
| ADC returns `0xFFFF` and identity remains readable | ADC initialization or conversion failure | Check the MCU supply and firmware build. Log the sentinel separately from I2C errors. |
| Address responds but DDP identity or data is inconsistent | Address collision or wrong device profile | Disconnect other targets, rediscover the module, and verify ID and analog capability. |
| J2 and ADC disagree only during motion | Acquisition timing | Compare a fixed field first, then compare timestamps or trigger sampling consistently. |

### **3.7 Field, Distance, and the Sensing Axis**

The sensitive part of the Hall package samples the local field component
normal to the PCB. Think of that component as `B_axis = B × cos(theta)`
when the field magnitude and angle at the package are known. The field also
changes in space, so the change from moving a magnet is usually a combination
of magnitude and direction. Verify the response over the intended motion.

| Magnet motion | Typical consequence | Integration check |
|---|---|---|
| Approach with one pole centered over U1 | A change predominantly in one direction from baseline | Sweep the full gap at fixed orientation and avoid the clipped portion of the response. |
| Reverse the magnet in the same fixture | Opposite sign relative to the same baseline | Compare with the first orientation without shifting the board or the gap. |
| Slide parallel to the PCB | Both distance from U1 and field direction change | Sample fixed lateral locations. Use only a region that gives a unique code for the required travel. |
| Rotate around a nearby axis | The projected component can peak twice in magnitude during one turn | For angles with the same code, use a constrained arc or a second independent measurement. |
| Move ferromagnetic hardware near the gap | The local field changes even if the magnet and board stay fixed | Repeat the endpoint and baseline measurements after final assembly. |

Use a nonmagnetic support when first establishing the response. For a
repeatable test, define the distance reference at the package face, mark
one magnet pole, and define its travel direction relative to the top view.
The same magnet at a different distance can produce a similar reading to a
different magnet in another orientation. A raw result therefore becomes a
distance measurement only within a characterized fixture.

### **3.8 Calibrated Linear Range**

With two reference fields `B1` and `B2`, measure average valid codes
`N1` and `N2` at the operating supply. Calculate the slope
`k = (N2 - N1) / (B2 - B1)` in counts/mT, then estimate
`B = B1 + (N - N1) / k` inside that interval. Either sign of `k` can
describe the direction chosen for the reference fixture. Record the sign
with the calibration.

| Reference field | Illustrative code | Use |
|---|---:|---|
| −20 mT | 1676 | Lower calibration point |
| 0 mT | 2048 | Independent midpoint check |
| +20 mT | 2420 | Upper calibration point |
| +10 mT | 2234 | Check interpolation within the calibrated range |

These example codes yield a slope of 18.6 counts/mT. The zero code should
be predicted from the two calibration points, then checked with a separate
sample. For a nonlinearity check, compare additional known field steps to the
estimated values and retain the largest error over the range. A fitted
slope is meaningful only for the same supply condition, axis convention and
test fixture unless those effects have been characterized independently.

Inspect the difference between adjacent readings as the magnet moves
toward the maximum and minimum field positions. The sensor output can
flatten before a code reaches 0 or 4095, because the sensor has output swing
limits. Use a change-of-slope check and compare J2 when setting an upper
limit. Keep codes outside the characterized interval flagged as outside the
calibrated range.

### **3.9 Position Lookup Within a Defined Stroke**

A position calibration can be performed without a known reference field.
Place the mechanism at fixed distances measured independently of the sensor,
wait for mechanical settling, and log the median raw code at each stop.
Walk through the stops in both directions to expose backlash in the fixture.

| Position in travel | Illustrative median code | Use in lookup |
|---|---:|---|
| 0.0 mm | 1900 | Lower endpoint |
| 2.0 mm | 1990 | First interval boundary |
| 4.0 mm | 2145 | Second interval boundary |
| 6.0 mm | 2390 | Upper endpoint |

For code 2067 between 1990 and 2145, interpolate between 2.0 and 4.0 mm:
`2.0 + (2067 - 1990) × (4.0 - 2.0) / (2145 - 1990) ≈ 3.0 mm`.
Additional stops help when the slope changes rapidly. If valid codes overlap
between distant stops, shorten the working region or adjust magnet placement
before using a one-dimensional lookup.

To estimate repeatability, return to one stop after traversing the full
range. Convert the change in code to position using the local slope, since
a ten-code change represents different travel on different intervals.
For each calibration run, store the board and magnet identifiers, supply,
axis convention and fixture version with the table.

### **3.10 Magnetic Threshold and Hysteresis**

To detect a nearby magnet in one direction, compare the valid code to
an enter threshold above the baseline. Once detected, keep the state
until the reading crosses a lower exit threshold. If either pole should
trigger detection, use the absolute difference from the calibrated baseline
and evaluate both magnet orientations. The threshold for a fixed distance
can differ by orientation if the mechanical geometry is asymmetric.

| Sample | Example raw code | State from the prior row |
|---|---:|---|
| Baseline | 2048 | Released |
| Magnet approaches | 2190 | Released |
| Above enter threshold of 2228 | 2235 | Detected |
| Between enter and exit thresholds | 2190 | Detected |
| Below exit threshold of 2168 | 2150 | Released |
| ADC error sentinel | 65535 | Invalid sample, apply application fallback |

With a normal baseline near 2048 this example requires about 180 counts to
enter and releases below a 120-count delta. Capture the actual code spread
at the intended transition locations, then set thresholds so the noise
around a stable position does not repeatedly change the state. For
mechanisms with mechanical rebound, record the elapsed time from the first
crossing to the last crossing before choosing a hold interval.

Use timestamps for time-qualified detection. Requiring three consecutive
valid samples in a 100 ms polling loop introduces an additional delay of
roughly two sample intervals after the first crossing. Establish expected
behavior for missing samples separately, such as holding the previous
state for a defined timeout before signaling a sensor fault.

### **3.11 Sample Pacing and Host Filtering**

The firmware's average covers four closely spaced conversions associated
with a single request. A host filter works across requests and therefore
addresses variability on a different time scale. Log the unfiltered
timestamped values whenever commissioning a filter, so acquisition errors
can still be distinguished from rapid motion.

| Host technique | Fit for this module | Check |
|---|---|---|
| No additional filter | Locate the first visible response and compare raw routes. | Record baseline variation and confirm timing under real bus load. |
| Three-sample median | Reject an occasional isolated code spike within a slowly moving signal. | Confirm that events shorter than two samples remain detectable if required. |
| Moving average | Reduce steady variation over a chosen observation window. | Compare delay during approach and release against the application response requirement. |
| Hysteresis on delta | Produce a stable state from a noisy analog threshold. | Check both directions and both poles when supported by the application. |

Begin with a single I2C target and establish the rate that gives repeatable
results. Then add the other devices and record the minimum, median and
maximum interval between successful sensor replies. Assign each sample a
timestamp after completion and keep the invalid-sample count separate.
A longer interval may represent host scheduling or a recovered transaction
even when the successful sample itself is in range.

### **3.12 Separating Acquisition Behavior From Motion**

Use a fixture with two repeatable stops to characterize the response time.
First hold the magnet at each stop and capture the baseline and final
values. Then move it between the stops at a repeatable speed while
capturing an independent position or trigger signal. A contact switch,
optical marker or position encoder can provide the trigger when mounted
outside the sensitive magnetic gap.

1. Sample J2 with a timestamped ADC or capture scope using a shared ground
   and an appropriate input range. Trigger from the motion reference and
   collect the entire voltage transition.
2. Repeat with timestamped DDP reads. Use the same magnet, movement and
   trigger geometry. Record when each returned sample becomes available to
   the application.
3. Derive a common threshold from the stable start and end levels in each
   recording. Measure elapsed time from trigger to threshold crossing.
4. Repeat at different phases relative to polling. Compare the spread in
   DDP arrival and threshold times to the analog trace. Record failures
   and filtered results separately.

For example, a stable start code of 1980 and stop code of 2240 define
a halfway threshold at 2110. If the last DDP sample below 2110 is at 120 ms
and the first above it at 223 ms, the DDP output brackets the crossing
within a 103 ms observation interval. The exact crossing cannot be located
inside that interval from those two samples alone. A faster analog capture
can show the transition within that window and help determine whether
timing is limited by the physical motion, the sensor output or host polling.

### **3.13 Comparing Normalized and Voltage Measurements**

For supply-variation tests, leave the magnet and fixture fixed. At each
allowed operating point, measure VSYS and J2 voltage with the same
instrument settings and record the median raw ADC code. Compare both the
absolute voltages and the ratio `V_SIG / V_SYS`. A 1.80 V reading from a
3.30 V rail gives a ratio of about 0.545 and predicts about 2234 counts
within rounding. An external ADC referenced to a fixed 2.50 V or 3.30 V
would deliver its own voltage-scaled code instead of the board's supply
ratio.

| Outcome | Interpretation to check |
|---|---|
| Absolute voltage scales and normalized DDP readings agree | Expected behavior with a common supply reference. |
| Both normalized readings shift under sustained supply change | Check the A3 sensitivity at that voltage and the zero-field offset. |
| Only external ADC disagrees | Check channel scaling, gain or input loading, and whether the ADC uses the measured VSYS as its reference. |
| Only module DDP code disagrees | Check PA2 continuity and the ADC range, and repeat with a static magnet and reduced bus traffic. |

Use the ratio when comparing against the board ADC. Use the measured
voltage and the external ADC reference when translating raw header
measurements. Keep one unit convention throughout each calibration record.

### **3.14 Translating Measurement Variation Into a Usable Margin**

For a decision based on field or position, evaluate how far the stable
states lie from the decision boundary after accounting for observed
variation. Use test data from each state at the mechanical extremes.
Keep fixture variation separate from short-term noise because changes
in magnet gap or supply can move the entire cluster of readings.

For example, consider a fixture on a 3.3 V supply with an estimated slope of
18.6 counts/mT in its working interval. Repeated stationary tests show
baseline variability of ±8 counts, and an assembly change can shift the
baseline by up to ±22 counts. A conservative starting allowance for those
two contributions combined is 30 counts, or about 1.6 mT at that slope.
The allowance applies to this illustrative dataset. Include other measured
contributions, such as gain variation over temperature, if they affect the
decision.

| Source | Illustrative observation | How to use it |
|---|---|---|
| Noise at fixed position | Stationary values within ±8 counts | Leave room around the threshold or choose a filter and measure its latency. |
| Assembly-related change | Zero can shift ±22 counts | Measure zero in the installed fixture or leave room for the worst observed shift. |
| Sensitivity | Nominal 18.6 counts/mT at 3.3 V | Check the result at known field steps. Uncertainty in slope grows with the distance from baseline. |
| ADC clipping or invalid code | Flattened response or `0xFFFF` | Exclude that sample from the linear estimate and report the relevant error state. |
| Timing during motion | A sample can arrive up to one polling interval later | Check time-based decisions with the trigger method above. |

For a one-sided presence threshold, determine the highest code while
the magnet is absent and the lowest while it is present. Record both
values across all intended conditions before setting thresholds. The
following example reserves the same 30-count allowance on either side.

| State | Observed boundary | Boundary with allowance |
|---|---:|---:|
| Magnet absent | Highest code 2080 | Upper limit 2110 |
| Magnet present | Lowest code 2250 | Lower limit 2220 |

The resulting interval from 2110 to 2220 can contain both an exit
threshold of 2140 and an enter threshold of 2190 in this example. Verify
those thresholds in both motion directions and reproduce the observations
after applying the final filter. If the expanded state ranges overlap,
increase the useful signal swing through fixture changes, revisit the
decision requirement or constrain the supported operating conditions.

For absolute field measurements, report the measured offset error and
the transfer slope separately. Offset shifts all inferred fields in one
direction, while gain error changes the result in proportion to the
field magnitude. When recording a measured value, include the supply,
calibration used, calibrated interval and the reference field in the
test procedure. That record makes it possible to compare a later board
or firmware revision against the same input.

### **3.15 Bench Verification**

#### **3.15.1 Field Response Acceptance Check**

Compare the paths in a controlled sequence with the I2C bridge closed. Use a fixture that holds the magnet at repeatable positions and keep the magnet stationary while sampling.

| Step | Stimulus | Expected result |
| --- | --- | --- |
| 1 | Power the verified setup with no magnet nearby. | Device ID `0x0109` at `0x29` with the analog capability announced. |
| 2 | Read the baseline. | J2 voltage near half the rail and a code near 2048. |
| 3 | Bring one pole toward the sensor face. | J2 and the code move in the same direction from baseline. |
| 4 | Reverse the pole at the same distance. | Both readings move to the opposite side of baseline. |
| 5 | Step through the defined positions in both directions. | The response is monotonic in the calibrated region and does not clip. |
| 6 | Power-cycle the module. | Address and baseline are preserved and the first valid sample is recovered. |

If a check fails, make one change at a time. Use the fault isolation checks in Appendix 9.5 and keep the results in the acceptance record of Appendix 9.4.

#### **3.15.2 Support Capture and Handoff**

Report the magnetic condition and the actual I2C result for the same sample. Include timing information when the issue concerns missed thresholds or delayed detection.

| Record | What to include |
| --- | --- |
| Module and host | UE0139 revision, host board, bus pins, and clock. |
| Electrical path | Supply level, common ground, I2C bridge state, and J2 voltage. |
| DDP path | Configured address, Device ID, capabilities, firmware version, raw code, and success status. |
| Magnetic setup | Magnet type, pole facing the sensor, distance, angle, and fixture revision. |
| Host policy | Poll interval, filtering, calibration, and threshold values. |

Compare against Chapter 5 before changing the board or driver. Bus wiring, identity, and the analog field path can be verified independently.

### **3.16 Position Repeatability Across Travel Directions**

For position sensing, measure the same mechanical stops while approaching from both directions. Keep the supply, magnet orientation, and sample settings fixed. Log both settled readings and moving readings so a direction-dependent offset can be distinguished from acquisition delay.

| Observation | Follow-Up Measurement |
| --- | --- |
| Opposite approaches settle at different readings | Inspect fixture play and check the actual magnet-to-sensor gap at the stop. |
| Moving traces differ but settled readings agree | Repeat at a lower travel speed and compare sample timestamps with the position reference. |
| Direct voltage agrees across runs but DDP codes shift | Repeat at each stop and compare the ADC path and the host's code conversion. |
| Several end positions produce nearly the same reading | Limit the position lookup to the portion of the stroke that the fixture can resolve. |

Use the largest observed difference between approaches when setting a position tolerance. If the tolerance is exceeded, capture the approach direction, physical stop position, direct voltage, and raw DDP code before changing the lookup table.
