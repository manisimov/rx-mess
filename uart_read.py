import serial
import time

ser = serial.Serial(port='/dev/ttyUSB0', baudrate=19200)
#ser = serial.Serial(port='/dev/ttyUSB0', baudrate=38460)
#print(ser.get_settings())

#ser.open()

val = 0

counter = 0

while True:

    while counter < 256:
        ser.write(bytes([val]))
        #print('hihi', bytes([val]))
        #time.sleep(0.05)
        val += 1
        val = val & 0xFF
        counter += 1

    b = ser.read(2)
    #print('Read one byte: ', b[0])
    #print('Read bytes: ', b)
    adc_val = int.from_bytes(b, byteorder='little')
    print('val = ', adc_val)

    time.sleep(0.5)

    counter = 0

# while True:
#     b = ser.read(1)
#     print(b[0])

ser.close()
