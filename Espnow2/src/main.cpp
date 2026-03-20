#include <Arduino.h> 
#include <esp_now.h>
#include <WiFi.h>

typedef struct struct_message {
  uint32_t message_id;
  float temp;
  float hum;
} struct_message;

struct_message myData;

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  
  Serial.print("Đã nhận gói tin số: [");
  Serial.print(myData.message_id);
  Serial.println("]");

  Serial.print("-> Nhiệt độ: ");
  Serial.print(myData.temp);
  Serial.println(" *C");

  Serial.print("-> Độ ẩm: ");
  Serial.print(myData.hum);
  Serial.println(" %");
  Serial.println("-------------------------");
  
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Lỗi khởi tạo ESP-NOW!");
    return;
  }
  
  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("Đã khởi tạo xong. Đang chờ dữ liệu DHT...");
}

void loop() {
}