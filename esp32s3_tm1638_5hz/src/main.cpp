#include <Arduino.h>
#include <TM1638plus.h>

// Định nghĩa chân GPIO trên ESP32-S3 nối tới TM1638
#define STB_PIN   4  // GPIO 4 -> Chân STB
#define CLK_PIN   5  // GPIO 5 -> Chân CLK
#define DIO_PIN   6  // GPIO 6 -> Chân DIO

// Khởi tạo TM1638plus (tham số high_freq = true cho ESP32)
TM1638plus tm(STB_PIN, CLK_PIN, DIO_PIN, true);

// Tần số 5Hz -> Chu kỳ 200ms: Bật 100ms, Tắt 100ms
const unsigned long HALF_PERIOD_MS = 100;
unsigned long previousMillis = 0;
bool ledState = false;

void setAllLeds(bool state) {
  for (uint8_t i = 0; i < 8; i++) {
    tm.setLED(i, state ? 1 : 0);
  }
}

void setup() {
  Serial.begin(115200);
  
  tm.displayBegin();
  tm.brightness(4); // Mức độ sáng 4/7
  tm.reset();
  
  // Hiển thị chữ "5HZ" trên LED 7 đoạn
  tm.displayText("FREQ 5HZ");
  Serial.println("ESP32-S3 TM1638 5Hz Blink khoi dong thanh cong!");
}

void loop() {
  unsigned long currentMillis = millis();

  // Nhấp nháy 8 LED đơn với chu kỳ 200ms (5Hz)
  if (currentMillis - previousMillis >= HALF_PERIOD_MS) {
    previousMillis = currentMillis;
    ledState = !ledState;
    setAllLeds(ledState);
  }
}
