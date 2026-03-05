#include <TFT_eSPI.h> 
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();       

size_t size = 128 * 160 * 2; //2 bytes per pixel
char buffer[128 * 160 * 2]; //size + 1 for string

void handshake();
void setup() {
  Serial.begin(921600);     //increase
  tft.init();     //could be rx pin conflict  //git status other project
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(0, 0);

  //handshake();
}



void loop() {    
  //if (Serial.available() >= size) {
  while(Serial.read() != 0xAA) yield();
  size_t result = Serial.readBytes(buffer, size);    
  if (result == size) {
    tft.pushImage(0, 0, 128, 160, (uint16_t *)buffer);

  }
  //}
  yield();  //allows other internal processes to execute properly
  Serial.println("next"); Serial.flush();  //waits for outgoing data to complete //request next frame
 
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


