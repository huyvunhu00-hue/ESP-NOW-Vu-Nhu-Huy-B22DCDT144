#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <DHT.h>

#define DHTPIN 4       
#define DHTTYPE DHT22  
DHT dht(DHTPIN, DHTTYPE);

uint8_t broadcastAddress[] = {0x98, 0xA3, 0x16, 0xCD, 0x5E, 0x68};

typedef struct struct_message {
  uint32_t message_id;
  float temp;
  float hum;
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Gói tin số [");
  Serial.print(myData.message_id);
  Serial.print("] - Trạng thái: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Gửi thành công" : "Gửi thất bại");
}

void setup() {
  Serial.begin(115200);
  
  dht.begin();
  
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Lỗi khởi tạo ESP-NOW!");
    return;
  }

  esp_now_register_send_cb(OnDataSent);
  
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Lỗi không thể kết nối với mạch nhận!");
    return;
  }

  myData.message_id = 0;
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Không thể đọc dữ liệu từ cảm biến DHT!");
  } else {
    myData.message_id++;
    myData.temp = t;
    myData.hum = h;

    Serial.print("Nhiệt độ: "); Serial.print(t); Serial.print("°C - ");
    Serial.print("Độ ẩm: "); Serial.print(h); Serial.println("%");

    esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
  }
  
  delay(2000); 
}