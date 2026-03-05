#include <TFT_eSPI.h> 
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();       

size_t size = 128 * 160 * 2; //2 bytes per pixel
char buffer[128 * 160 * 2]; 

void handshake();
void setup() {
  Serial.begin(1500000);    
  tft.init();     //could be rx pin conflict  //git status other project
  //handshake();
}

void loop() {    
  if (Serial.available() && Serial.read() == 0xAA) {   //0xAA frame start marker
    if(Serial.readBytes(buffer, size) == size) {
      tft.pushImage(0, 0, 128, 160, (uint16_t *)buffer);  
      Serial.write(0xB0);  //request next frame
    }
 }
}

void handshake() {
  for(;;) {
    size_t handshake_size = 5;
    if (Serial.available() >= handshake_size) {
   
      char handshake_buffer[handshake_size + 1] ; 
      size_t result = Serial.readBytes(handshake_buffer, handshake_size);  //result = "hello"
      
      if (result == handshake_size) {
        handshake_buffer[handshake_size] = '\0';  //handshake_buffer = "hello\0"
        tft.print(handshake_buffer); 
        Serial.println("world");
        Serial.flush(); //wait for outgoing data to finish
        return;
      }
    }
    yield();  //allows other internal processes to execute properly
  }
}


