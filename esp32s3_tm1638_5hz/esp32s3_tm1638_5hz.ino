#include <TM1638plus.h>

// Định nghĩa các chân kết nối giữa ESP32-S3 và TM1638
#define STB_PIN   4  // GPIO 4 -> STB
#define CLK_PIN   5  // GPIO 5 -> CLK
#define DIO_PIN   6  // GPIO 6 -> DIO

// Khởi tạo TM1638plus với xung tần số cao cho ESP32-S3
TM1638plus tm(STB_PIN, CLK_PIN, DIO_PIN, true);

// Tần số 5Hz -> Chu kỳ T = 1 / 5s = 200ms
// Bật 100ms, Tắt 100ms (50% duty cycle)
const unsigned long HALF_PERIOD_MS = 100; // 100ms BẬT + 100ms TẮT = 200ms (5Hz)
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
  tm.brightness(4); // Độ sáng mức 4/7
  tm.reset();
  
  tm.displayText("FREQ 5HZ");
  Serial.println("ESP32-S3 TM1638 5Hz Blink khoi dong!");
}

void loop() {
  unsigned long currentMillis = millis();

  // Đảo trạng thái sau mỗi 100ms để tạo tần số chớp tắt 5Hz
  if (currentMillis - previousMillis >= HALF_PERIOD_MS) {
    previousMillis = currentMillis;
    ledState = !ledState;
    setAllLeds(ledState);
  }
}
