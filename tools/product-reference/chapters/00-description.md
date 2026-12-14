## **Description**

The DevLab I2C DRV5055 Hall Effect Sensor Module (MPN **UE0139**) measures the magnetic field component perpendicular to the DRV5055A3 package. The output rests near half the supply voltage at zero field. Opposite magnetic polarities move the voltage in opposite directions.

### **Applications**

- Magnet position and proximity measurement
- Linear and rotary motion sensing
- Lever and enclosure position detection

### **DevLab Format Compatibility**

J1, J3 and J4 share an I2C bus. J2 exposes the ratiometric analog voltage. The onboard controller samples this voltage through JP1, allowing comparison between the external and digital readings.

### **Hardware Features**

- Bipolar linear Hall sensor
- PY32F003 controller with 12-bit acquisition
- Direct analog output
- Two-byte little-endian measurement

The DevLab Device Protocol (DDP) profile uses the 7-bit factory address `0x29` and Device ID `0x0109`.
