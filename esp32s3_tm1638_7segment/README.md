# ESP32-S3 TM1638 7-Segment Display (10s Loop Effect)

Điều khiển module TM1638 (8 LED 7 đoạn) bằng ESP32-S3 với hiệu ứng hiển thị lặp chu kỳ 10 giây.

## Sơ đồ chân kết nối (Pinout)
- **STB:** GPIO 4
- **CLK:** GPIO 5
- **DIO:** GPIO 6
- **VCC:** 5V (hoặc 3.3V)
- **GND:** GND

## Kịch bản hiển thị (Lặp liên tục)
1. `0 - 3s`: Hiển thị chữ ` HELLO  `
2. `3 - 10s`: Đếm giây `SEC - 04` -> `SEC - 10`
3. `10 - 12s`: Hiển thị `  DONE  ` (2 giây) rồi lặp lại chu kỳ từ đầu.
