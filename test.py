import serial
import time

#Serial communication
ser = serial.Serial(port = 'COM6', baudrate=921600)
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
time.sleep(3)
file = "E:/F/file location/xampp/htdocs/testingimage/00001/output.bin"
bytesToRead = 128 * 160 * 2 # 2 bytes per pixel

while True:
    with open(file, "rb") as video:
        chunk = video.read(bytesToRead)
        if not chunk:
            break
        ser.write(chunk)
        #ser.write(bytes([0x68])) # h
        break


    
print("completed")




