#include <TFT_eSPI.h> 
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();       

const size_t size = 128 * 160 * 2; //2 bytes per pixel
char buffer[size]; 

void setup() {
  Serial.begin(1500000);    
  tft.init();    
}

void loop() {    
  if (Serial.available() && Serial.read() == 0xAA) {   //0xAA frame start marker
    if(Serial.readBytes(buffer, size) == size) {
      tft.pushImage(0, 0, 128, 160, (uint16_t *)buffer);  
      Serial.write(0xB0);  //request next frame
    }
  }
}