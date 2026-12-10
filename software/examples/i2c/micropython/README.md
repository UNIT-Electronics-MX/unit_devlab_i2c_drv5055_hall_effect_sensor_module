# UE0139 MicroPython I2C Examples

1. Copy [devlab_ddp.py](lib/devlab_ddp.py) to `/lib/devlab_ddp.py` on the host.
2. Wire the host to the [UE0139 I2C connector](../../../../tools/product-reference/chapters/04-connectors-pinouts.md).
3. Set the I2C instance and pins in [ddp_drv5055.py](ddp_drv5055.py) for your
   host, then run the script with `I2C_ADDRESS = 0x29` for a factory module.

The script checks DDP identity and analog capability, then reports the
12-bit sample. Use [i2c_scan.py](i2c_scan.py) with the same host pin settings
if the target address is unknown. Update the example to the responding
address and verify the target's identity.
