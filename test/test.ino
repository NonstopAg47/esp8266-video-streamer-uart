#include <TFT_eSPI.h> 
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();       

void handshake();
void setup() {
  Serial.begin(115200);   // Must match Python baudrate  //increase
  pinMode(LED_BUILTIN, OUTPUT);  // Built-in LED
  //Set up the display
  tft.init();     //could be rx pin conflict  //change .h of other project
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(0, 0);

  handshake();
}

void loop() {    

}

void handshake() {
  for(;;) {
    if (Serial.available() > 0) {
      size_t size = 5;   
      char buffer[size + 1] ; 
      size_t result = Serial.readBytes(buffer, size);  //result = "hello"
      
      if (result == size) {
        buffer[size] = '\0';  //buffer = "hello\0"
        tft.print(buffer); 
        Serial.println("world");
        return;
      }
    }
    yield();  //allows other internal processes to execute properly
  }
}