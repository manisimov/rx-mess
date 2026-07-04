import serial
import time
import sys

def lot_of_bytes(ser):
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
        adc_val = int.from_bytes(b, byteorder='little')
        print('val = ', adc_val)
        time.sleep(0.5)
        counter = 0

def modbus_test(ser):
    message = bytes([0x01, 0x04, 0x00, 0x00, 0x00, 0x02, 0x71, 0xCB])
    ser.write(message)
    while True:
        b = ser.read(1)
        print(b)
    
    #while True

def main():
    ser = serial.Serial(port='/dev/ttyUSB0', baudrate=19200)
    print(ser.get_settings())
    #lot_of_bytes(ser)
    modbus_test(ser)
    ser.close()

    return 0

if __name__ == '__main__':
    sys.exit(main())
