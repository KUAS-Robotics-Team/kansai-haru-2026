#ifndef ESPNOWHANDLER_H
#define ESPNOWHANDLER_H

#include <esp_now.h>
#include <WiFi.h>

typedef struct {
    uint8_t flagState;  // 0 = Close, 1 = Open
} struct_message;

void sendFlagState(uint8_t state);
void initESPNow();

#endif
