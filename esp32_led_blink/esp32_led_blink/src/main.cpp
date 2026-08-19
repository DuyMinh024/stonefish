#include <Adafruit_NeoPixel.h>

#define LED_PIN 48
#define NUM_LEDS 1

Adafruit_NeoPixel pixel(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(115200);
  pixel.begin();
  pixel.setBrightness(30); // Giảm độ sáng để tránh sụt áp
}

void loop() {
  pixel.setPixelColor(0, pixel.Color(0, 0, 255)); // Xanh dương
  pixel.show();
  Serial.println("LED ON  - " + String(millis()) + " ms");
  delay(250); // Sáng 250ms

  pixel.setPixelColor(0, pixel.Color(0, 0, 0)); // Tắt
  pixel.show();
  Serial.println("LED OFF - " + String(millis()) + " ms");
  delay(250); // Tắt 250ms
}