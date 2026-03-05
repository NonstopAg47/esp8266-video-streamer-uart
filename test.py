import serial
import time

#Serial communication
ser = serial.Serial(port = 'COM6', baudrate=115200)
print("started")

while True:
    ser.write(b'h')
    time.sleep(5)

