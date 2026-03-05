import serial
import time

#Serial communication
ser = serial.Serial(port = 'COM6', baudrate=115200)
print("started")

def handshake():
    while True:
        ser.write(b'hello')
        value = ser.readline()
        valueInString = str(value, 'UTF-8').strip().lower()
        if valueInString:
            print(valueInString)
            break

handshake()
print("completed")




