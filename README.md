# Thêm WiFi cho Arduino bằng ESP-01 và đế ra chân UART

Code và sơ đồ của video **Thêm WiFi cho Arduino chỉ với 4 dây | ESP-01 + đế ra chân UART** trên kênh Vọc Vạch IoT.

▶ Xem video: (cập nhật sau khi đăng)

![Thumbnail](images/thumbnail.png)

## Linh kiện

- Arduino Uno R3
- Module ESP-01 (ESP8266)
- Đế ra chân UART cho ESP-01 (có sẵn mạch hạ áp 3,3V và chuyển mức tín hiệu)
- Dây cắm

## Sơ đồ nối dây

![Sơ đồ nối dây](images/so-do-noi-day.png)

| Đế ESP-01 | | Arduino Uno |
|---|---|---|
| VCC | nối thẳng | 5V |
| GND | nối thẳng | GND |
| TX | nối thẳng | D2 (RX của SoftwareSerial) |
| RX | nối thẳng | D3 (TX của SoftwareSerial) |

Đế đã có mạch hạ áp xuống 3,3V và chuyển mức tín hiệu, nên cấp 5V và nối thẳng dây tín hiệu được. TX và RX **bắt chéo**: TX của đế vào chân nhận của Arduino, RX của đế vào chân gửi. Dùng chân 2 và 3 làm cổng UART phụ để cổng USB vẫn rảnh cho Serial Monitor.

## Chạy thử

1. Nạp [`chuyen_tiep/chuyen_tiep.ino`](chuyen_tiep/chuyen_tiep.ino) vào Arduino Uno.
2. Mở Serial Monitor, chọn **9600 baud** và **Both NL & CR** (ô góc dưới bên phải).
3. Gõ `AT`: nếu thấy `OK` là đã nói chuyện được với ESP-01.
4. Kết nối WiFi: `AT+CWJAP="TenWiFi","MatKhau"`. Thấy `WIFI CONNECTED`, `WIFI GOT IP`, `OK` là đã lên mạng.

Lưu ý: nhiều ESP-01 mặc định chạy 115200 baud, SoftwareSerial không ổn ở tốc độ này. Nếu module của bạn đang ở 115200, đổi sang 9600 bằng lệnh `AT+UART_DEF=9600,8,1,0,0` (gõ ở 115200 bằng một cổng khác, hoặc tạm dùng `esp.begin(115200)`).

## Lỗi hay gặp

- **Không thấy gì trả về:** kiểm tra TX, RX đã bắt chéo chưa (TX của đế vào D2, RX của đế vào D3).
- **Ra một đống ký tự lạ:** sai tốc độ baud. Serial Monitor, `Serial.begin()` và `esp.begin()` phải khớp với tốc độ của module.
- **Gõ AT không thấy OK:** Serial Monitor chưa gửi kèm CR và LF. Chọn "Both NL & CR". Phần mềm khác (PlatformIO `--eol CRLF`, PuTTY, CoolTerm, Hercules) cũng cần bật gửi kèm CR+LF.
- **Lúc được lúc không:** quên nối GND chung.
