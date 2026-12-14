## **6 Mechanical Information** {#mechanical-information}

![UE0139 board dimensions.](../assets/board-dimensions.png){width=4.50in}

| Feature | Drawing value |
|---|---|
| PCB length × width | 27 mm × 10 mm |
| Mounting hole H2 | Ø3.1 mm |
| H2 center | 5 mm from a long edge, 10.8 mm from the I2C connector end |
| Raw header contact pitch | 2.54 mm |

Route the cable away from the active end near U1. Allow clearance for the
populated I2C connector, the wire or probe used at J2, and the mounting hardware
on both sides. Use the CAD model and a sample board to check the assembled
stack, cable exit and tolerance around the sensor. The dimensions drawing shows
nominal dimensions.

For fixture design, position the magnet relative to U1. The mounting
hole sets the fastener position. Verify the response at the closest, nominal and farthest specified
positions. Ferromagnetic fasteners or covers can alter the flux at U1. Test the
board in its final enclosure with those parts installed.

### **6.1 Mounting and Repeatable Alignment**

The package center and sensor-facing PCB surface provide repeatable alignment references. A screw
passing through H2 should hold the PCB without twisting the active end.
The screw head and washer require clearance from copper and nearby components. The closest travel endpoint determines the minimum gap between the magnet and the package.

| Mechanical variable | Minimum validation |
|---|---|
| Axial gap | Verify the closest possible assembly cannot contact the package, and the furthest yields sufficient signal. |
| Lateral alignment | Check both extremes of mounting play relative to U1. Record the actual offset during calibration. |
| Board flex | Observe the reading at rest before and after tightening the mount. |
| Connector clearance | Check cable bend and service access with the final enclosure and installed connector positions. |
| Surrounding metal | Re-run zero and endpoint checks after fitting screws, covers or brackets. |
| Removable magnet | Mark polarity and mounting orientation so replacement preserves the calibrated sign. |

When a cable moves alongside the sensor, secure it to the fixture to avoid
repeatedly loading the small connector or shifting the PCB. For an external
ADC route, keep the analog path away from switched loads and compare
stationary noise with and without those loads active.
