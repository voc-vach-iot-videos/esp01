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

## Module của bạn không chạy ở 9600?

Tốc độ baud mặc định tuỳ firmware nhà bán nạp sẵn, hay gặp nhất:

| Module xuất xưởng | Hay gặp ở | Cần làm |
|---|---|---|
| 9600 | firmware AT cũ (0.9.x) | không cần đổi, chạy luôn |
| 115200 | firmware AT 1.x của Espressif (phổ biến nhất) | đổi về 9600 (cách dưới) |
| 57600, 38400, 19200 | một số lô hàng | đổi về 9600 |

**Lưu ý:** lúc vừa cấp nguồn, ESP-01 luôn in vài dòng ký tự lạ ở **74880 baud**. Đó là thông báo khởi động, không phải lỗi, cũng không phải tốc độ làm việc.

### Bước 1: tìm tốc độ hiện tại

`SoftwareSerial` trên Uno không nhận ổn ở 115200, nên dò bằng cổng cứng của Uno:

1. Nạp sketch trống (File > Examples > 01.Basics > BareMinimum) vào Uno.
2. Tạm đổi dây: TX của đế vào **D1**, RX của đế vào **D0** (lúc này Uno chỉ làm cầu USB nên nối thẳng, không bắt chéo). VCC, GND giữ nguyên.
3. Mở Serial Monitor, chọn **Both NL & CR**, gõ `AT` lần lượt ở 115200, 9600, 57600, 38400, 19200. Tốc độ nào trả về `OK` là tốc độ của module.

### Bước 2: đổi về 9600

Vẫn ở tốc độ vừa tìm được, gõ `AT+GMR` để xem phiên bản firmware rồi chọn lệnh:

| Firmware (dòng `AT version` của `AT+GMR`) | Lệnh đổi về 9600, lưu vĩnh viễn |
|---|---|
| 1.1 trở lên | `AT+UART_DEF=9600,8,1,0,0` |
| 1.0 | `AT+UART=9600,8,1,0,0` |
| 0.9.x (cũ) | `AT+CIOBAUD=9600` |

Thấy `OK` là xong: đổi Serial Monitor sang 9600, gõ `AT` phải ra `OK`. Trả dây về D2/D3 và nạp lại `chuyen_tiep.ino`.

Lệnh báo `ERROR` thì nạp lại firmware AT mới bằng mạch nạp ESP-01, hoặc tạm dùng tốc độ của module: sửa `esp.begin(...)` cho khớp. Từ 57600 trở lên `SoftwareSerial` dễ mất chữ, nên cố đưa về 9600.

## Lỗi hay gặp

- **Không thấy gì trả về:** kiểm tra TX, RX đã bắt chéo chưa (TX của đế vào D2, RX của đế vào D3).
- **Ra một đống ký tự lạ:** sai tốc độ baud. `esp.begin()` phải khớp tốc độ của module, Serial Monitor phải khớp `Serial.begin()`. Xem mục "Module của bạn không chạy ở 9600?".
- **Ký tự lạ chỉ lúc vừa cấp nguồn rồi thôi:** thông báo khởi động ở 74880 baud, bình thường.
- **Gõ AT không thấy OK:** Serial Monitor chưa gửi kèm CR và LF. Chọn "Both NL & CR". Phần mềm khác (PlatformIO `--eol CRLF`, PuTTY, CoolTerm, Hercules) cũng cần bật gửi kèm CR+LF.
- **Lúc được lúc không:** quên nối GND chung.
