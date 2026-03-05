#include <TFT_eSPI.h> 
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();       

void setup() {
  Serial.begin(115200);   // Must match Python baudrate  //increase
  pinMode(LED_BUILTIN, OUTPUT);  // Built-in LED
  //Set up the display
  tft.init();     //could be rx pin conflict  //change .h of other project
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(0, 0);
}

void loop() {
  if (Serial.available() > 0) {
    size_t size = 5;   
    char buffer[size + 1] ; 
    size_t result = Serial.readBytes(buffer, size);  //result = "hello"
    
    if (result == size) {
      buffer[size] = '\0';  //buffer = "hello\0"
      tft.print(buffer); 
      Serial.println("world");

      // Example action: Toggle LED
      for (uint8_t i = 0; i <= 10; i++) {
        digitalWrite(LED_BUILTIN, LOW);   // Turn LED ON (LOW for ESP8266)
        delay(500);
        digitalWrite(LED_BUILTIN, HIGH);  // Turn LED OFF
        delay(500);
      }
    }
  }
}