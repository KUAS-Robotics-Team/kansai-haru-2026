
#include <config.h>
#include "ESPNowHandler.h"

uint8_t broadcastAddress[] = {0x8c,0x4F,0x00, 0x30, 0x43, 0x80}; // receiver
struct_message myData;
esp_now_peer_info_t peerInfo;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
 //   Serial.print("\r\nLast Packet Send Status:\t");
 //   Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void initESPNow() {
    WiFi.mode(WIFI_STA);
    if (esp_now_init() != ESP_OK) {
   //     Serial.println("Error initializing ESP-NOW");
        return;
    }
    esp_now_register_send_cb(OnDataSent);
    memcpy(peerInfo.peer_addr, broadcastAddress, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
   //     Serial.println("Failed to add peer");
        return;
    }
}

void sendFlagState(uint8_t state) {
    myData.flagState = state;  

    esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *)&myData, sizeof(myData));
    if (result == ESP_OK) {
       // Serial.printf("Sent flagState: %d\n", state);
    } else {
      //  Serial.println("Error sending flagState");
    }
}
