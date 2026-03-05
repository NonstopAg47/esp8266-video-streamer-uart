import serial
import time

#Serial communication
ser = serial.Serial(port = 'COM6', baudrate=1500000, timeout=None)
print("started")

def handshake():
    while True:
        ser.write(b'hello')
        value = ser.readline()
        valueInString = str(value, 'UTF-8').strip().lower()
        if valueInString:
            print(valueInString)
            break

#handshake()
time.sleep(3)
file = "E:/F/file location/xampp/htdocs/testingimage/00001/output.bin"
bytesToRead = 128 * 160 * 2 # 2 bytes per pixel

with open(file, "rb") as video:
    while True:
        chunk = video.read(bytesToRead)
        if not chunk:
            break
        ser.write(b'\xAA')      # frame start marker
        ser.write(chunk)
        ser.read_until(b'\xB0') # accept request next frame


    
print("completed")




