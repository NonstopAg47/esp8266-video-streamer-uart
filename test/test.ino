// ESP8266 Serial Receiver Code
#include <TFT_eSPI.h> // Hardware-specific library
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();       // Invoke custom library

void setup() {
  Serial.begin(115200);   // Must match Python baudrate
  pinMode(LED_BUILTIN, OUTPUT);  // Built-in LED
  //Set up the display
  /*tft.init();     //could be rx pin conflict
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(0, 0);*/
}

void loop() {
  if (Serial.available() > 0) {
    char received = Serial.read();
    
    if (received == 'h') {
      Serial.println(received);
      //tft.println("value");
      //tft.println(received); 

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