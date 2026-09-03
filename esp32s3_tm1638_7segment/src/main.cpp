/*
 * Điều khiển Module TM1638
 * Chân kết nối:
 * STB  -> GPIO 4
 * CLK  -> GPIO 5
 * DIO  -> GPIO 6
 * VCC  -> 5V (hoặc 3.3V)
 * GND  -> GND
 */

#include <Arduino.h>

const int STB_PIN = 4;
const int CLK_PIN = 5;
const int DIO_PIN = 6;

// Bảng mã 7 đoạn (Common Cathode) cho số từ 0 - 9
const uint8_t DIGIT_MAP[] = {
  0x3F, // 0
  0x06, // 1
  0x5B, // 2
  0x4F, // 3
  0x66, // 4
  0x6D, // 5
  0x7D, // 6
  0x07, // 7
  0x7F, // 8
  0x6F  // 9
};

// Mã 7 đoạn cho một số ký tự đặc biệt
#define CHAR_BLANK 0x00 // Tắt LED
#define CHAR_H     0x76 // H
#define CHAR_E     0x79 // E
#define CHAR_L     0x38 // L
#define CHAR_O     0x3F // O
#define CHAR_S     0x6D // S
#define CHAR_C     0x39 // C
#define CHAR_D     0x5E // d
#define CHAR_N     0x54 // n
#define CHAR_DASH  0x40 // -

// Hàm gửi 1 byte dữ liệu (LSB First)
void tm1638_sendByte(uint8_t data) {
  shiftOut(DIO_PIN, CLK_PIN, LSBFIRST, data);
}

// Hàm gửi lệnh điều khiển tới TM1638
void tm1638_sendCommand(uint8_t cmd) {
  digitalWrite(STB_PIN, LOW);
  tm1638_sendByte(cmd);
  digitalWrite(STB_PIN, HIGH);
}

// Khởi tạo TM1638
void tm1638_init() {
  pinMode(STB_PIN, OUTPUT);
  pinMode(CLK_PIN, OUTPUT);
  pinMode(DIO_PIN, OUTPUT);

  digitalWrite(STB_PIN, HIGH);
  digitalWrite(CLK_PIN, HIGH);

  // Bật hiển thị với độ sáng cao nhất (0x8F)
  tm1638_sendCommand(0x8F);
}

// Hiển thị mảng 8 ký tự 7 đoạn lên 8 LED
void tm1638_display(const uint8_t rawSegments[8]) {
  tm1638_sendCommand(0x40); // Chế độ ghi dữ liệu tăng địa chỉ tự động

  digitalWrite(STB_PIN, LOW);
  tm1638_sendByte(0xC0); // Bắt đầu từ địa chỉ 0x00

  for (int i = 0; i < 8; i++) {
    tm1638_sendByte(rawSegments[i]); // Dữ liệu cho LED 7 đoạn thứ i
    tm1638_sendByte(0x00);           // Dữ liệu cho LED đơn (0x00 nếu tắt)
  }

  digitalWrite(STB_PIN, HIGH);
}

// Xóa trắng toàn bộ màn hình
void tm1638_clear() {
  uint8_t blank[8] = {0};
  tm1638_display(blank);
}

void setup() {
  // Khởi tạo TM1638 1 lần duy nhất khi bật nguồn
  tm1638_init();
}

void loop() {
  // -------------------------------------------------------------
  // GIAI ĐOẠN 1: Hiển thị chữ " HELLO  " trong 3 giây (3000ms)
  // -------------------------------------------------------------
  uint8_t helloText[8] = {
    CHAR_BLANK,
    CHAR_H,
    CHAR_E,
    CHAR_L,
    CHAR_L,
    CHAR_O,
    CHAR_BLANK,
    CHAR_BLANK
  };
  tm1638_display(helloText);
  delay(3000);

  // -------------------------------------------------------------
  // GIAI ĐOẠN 2: Đếm từ giây 4 đến giây 10 (tổng cộng 10 giây)
  // Hiển thị: "SEC - 04" -> "SEC - 10"
  // -------------------------------------------------------------
  for (int sec = 4; sec <= 10; sec++) {
    uint8_t countText[8] = {
      CHAR_S,
      CHAR_E,
      CHAR_C,
      CHAR_DASH,
      CHAR_BLANK,
      CHAR_BLANK,
      DIGIT_MAP[sec / 10], // Hàng chục
      DIGIT_MAP[sec % 10]  // Hàng đơn vị
    };
    tm1638_display(countText);
    delay(1000);
  }

  // -------------------------------------------------------------
  // GIAI ĐOẠN 3: Hiển thị chữ "  DONE  " trong 2 giây rồi lặp lại
  // -------------------------------------------------------------
  uint8_t doneText[8] = {
    CHAR_BLANK,
    CHAR_BLANK,
    CHAR_D,
    CHAR_O,
    CHAR_N,
    CHAR_E,
    CHAR_BLANK,
    CHAR_BLANK
  };
  tm1638_display(doneText);
  delay(2000); // Giữ chữ DONE 2 giây trước khi quay lại từ đầu
}
