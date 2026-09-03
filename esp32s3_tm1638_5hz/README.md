# ESP32-S3 với Module TM1638 (LED Chớp Tắt 5Hz)

Dự án điều khiển 8 LED đơn trên module TM1638 nhấp nháy với tần số 5Hz (chu kỳ 200ms: 100ms BẬT, 100ms TẮT).

## 1. Sơ đồ đấu nối phần cứng

| Chân TM1638 | Chân ESP32-S3 | Chú thích |
| :--- | :--- | :--- |
| **VCC** | **3V3** (hoặc **5Vin**) | Khuyên dùng 3V3 để an toàn mức logic GPIO |
| **GND** | **GND** | Nối chung mass |
| **STB** | **GPIO 4** | Strobe / Chip Select |
| **CLK** | **GPIO 5** | Clock |
| **DIO** | **GPIO 6** | Data I/O |

## 2. Thông số tần số
- Tần số: **5Hz**
- Chu kỳ: $T = \frac{1}{5} = 200\text{ms}$
- Thời gian sáng: **100ms**
- Thời gian tắt: **100ms**
