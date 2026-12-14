# UE0139 I2C Interface

## Bus and Identity

The DRV5055 firmware starts at `0x29` (7-bit) with no saved address. It
reports ID `0x0109`, firmware 1.1 and hardware 1.0. Its capability mask is
`0x00000199`: I2C configuration, analog input, sensor data, watchdog and
persistent configuration. DDP Hall profiles share the ID. Verify the
analog input bit before requesting a 12-bit Hall result.

## Transactions

For a read, write one command byte with STOP, allow the configured
processing delay, then read the exact response length with STOP. The
MicroPython host allows 5 ms for `HALL_READ`. Decode the low and high bytes
as `low | (high << 8)`. Valid data is `0`–`4095`, and `0xFFFF` indicates an
ADC initialization or conversion failure. The firmware acquires each
sample on demand and averages four conversions after discarding the first.

To change an address, isolate the target, choose a free address in
`0x08`–`0x77` and use the DDP host library's staged address setter. It
reads an acknowledgement at the old address for the command and again
for the payload. The firmware persists the new address and restarts.
Re-identify the device at the new address and verify it after a power cycle.
See [Functional Overview](../../tools/product-reference/chapters/03-functional-overview.md)
for calibration and error interpretation.

## Common Commands

| Command | Code | Reply |
|---|---:|---|
| GET_DEVICE_ID | `0x00` | 2 bytes, little-endian |
| GET_FW_VERSION | `0x01` | Major, minor |
| GET_HW_VERSION | `0x02` | Major, minor |
| GET_CAPABILITIES | `0x03` | 4 bytes, little-endian |
| GET_PROTOCOL | `0x04` | Major, minor |
| GET_I2C_ADDR | `0x20` | Active 7-bit address |
| SET_I2C_ADDR | `0x21` | Staged single-byte setter with acknowledgements |
| SAVE_CONFIG | `0x22` | Status byte, `0x00` for OK |
| GET_I2C_STATUS | `0x24` | `0` for default, `1` for a Flash-stored address |

## Module Commands

| Command | Code | Reply |
|---|---:|---|
| READ_ADC0 | `0x60` | 2-byte raw ADC result, little-endian |
| HALL_READ | `0x80` | 2-byte raw ADC result, little-endian |
