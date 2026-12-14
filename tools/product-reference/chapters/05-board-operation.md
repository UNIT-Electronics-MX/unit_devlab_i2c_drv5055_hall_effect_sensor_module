## **5 Board Operation** {#board-operation}

### **5.1 Magnetic Field Measurement**

The DevLab Device Protocol (DDP) profile uses the 7-bit factory address `0x29` and Device ID `0x0109`. The host checks the analog input capability and requests a sample with selector `0x60` or `0x80`. The two-byte little-endian reply requires validation before conversion. The full value `0xFFFF` indicates an ADC failure. Masking the reply first would convert this error to 4095.

| Condition or data | Interpretation |
| --- | --- |
| Zero field | The voltage approaches half the supply and the ADC code lies near midscale. |
| Magnet approaches | The change from the baseline depends on polarity, orientation and distance. |
| Pole reversed | The change reverses direction for the same geometry. |

### **5.2 Application Behavior**

The host averages several valid readings at the reference position. Subtracting this baseline from each new sample produces a signed displacement in ADC counts. A calibrated field estimate also requires the sensitivity at the operating supply and temperature.
