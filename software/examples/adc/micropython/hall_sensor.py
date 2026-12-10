from machine import ADC, Pin
from time import sleep_ms

# Set an ADC-capable GPIO on the host and check its voltage range.
# GPIO26 is an example for a Pico. Wire J2 SIG to it and share GND.
adc = ADC(Pin(26))

while True:
    print("Host ADC scaled to u16:", adc.read_u16())
    sleep_ms(100)
