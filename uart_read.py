import serial
import time

ser = serial.Serial(port='/dev/ttyUSB0', baudrate=19200)
#print(ser.get_settings())

#ser.open()

val = 0

while True:
    ser.write(bytes([val]))
    print('hihi', bytes([val]))
    time.sleep(0.05)
    val += 1
    val = val & 0xFF

# while True:
#     b = ser.read(1)
#     print(b[0])

#ser.close()
