/*
 *    Copyright 2026 UDFOwner
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 *
 *    More details: https://udfsoft.com/
 */

#include "hardware_info.h"

#include <time.h>

#if defined(ESP8266)

#include <ESP8266WiFi.h>

#elif defined(ESP32)

#include <WiFi.h>
#include <esp_mac.h>
#include <esp_system.h>

#endif


namespace HardwareInfo {

// =========================================
// PLATFORM
// =========================================

String getPlatform() {

#if defined(ESP8266)
  return "ESP8266";

#elif defined(ESP32)
  return "ESP32";

#elif defined(ARDUINO_ARCH_AVR)
  return "AVR";

#elif defined(ARDUINO_ARCH_SAMD)
  return "SAMD";

#elif defined(ARDUINO_ARCH_RP2040)
  return "RP2040";

#elif defined(ARDUINO)
  return "Arduino";

#else
  return "Unknown";
#endif
}


// =========================================
// CHIP ID
// =========================================

String getChipId() {

  char buf[17];

#if defined(ESP8266)

  snprintf(buf, sizeof(buf), "%06lX",
           (unsigned long)ESP.getChipId());

  return String(buf);

#elif defined(ESP32)

  uint64_t id = ESP.getEfuseMac();

  snprintf(buf, sizeof(buf), "%012llX",
           (unsigned long long)(id & 0xFFFFFFFFFFFFULL));

  return String(buf);

#else
  return "unknown";
#endif
}

// =========================================
// CHIP MODEL
// =========================================

String getChipModel() {

#if defined(ESP32)

  const char* model = ESP.getChipModel();
  return model ? String(model) : String("unknown");

#elif defined(ESP8266)

  return "ESP8266";

#else
  return "unknown";
#endif
}


// =========================================
// MAC ADDRESS
// =========================================

String getMacAddress() {
#if defined(ESP32)
  uint8_t mac[6] = { 0 };
  if (esp_read_mac(mac, ESP_MAC_WIFI_STA) != ESP_OK) {
    return "";
  }

  char buf[18];
  snprintf(buf, sizeof(buf), "%02X:%02X:%02X:%02X:%02X:%02X",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  return String(buf);

#elif defined(ESP8266)
  return WiFi.macAddress();

#else
  return "";
#endif
}


// =========================================
// MEMORY
// =========================================

uint32_t getFreeHeap() {

#if defined(ESP8266) || defined(ESP32)

  return ESP.getFreeHeap();

#else
  return 0;
#endif
}


uint32_t getFreeSketchSpace() {

#if defined(ESP8266) || defined(ESP32)

  return ESP.getFreeSketchSpace();

#else
  return 0;
#endif
}


uint32_t getSketchSize() {

#if defined(ESP8266) || defined(ESP32)

  return ESP.getSketchSize();

#else
  return 0;
#endif
}


uint32_t getFlashSize() {

#if defined(ESP8266) || defined(ESP32)

  return ESP.getFlashChipSize();

#else
  return 0;
#endif
}

uint32_t getFlashChipRealSize() {
#if defined(ESP8266)
  return ESP.getFlashChipRealSize();
#elif defined(ESP32)
  return ESP.getFlashChipSize();
#else
  return 0;
#endif
}

// =========================================
// CPU
// =========================================

uint32_t getCpuFrequency() {

#if defined(ESP8266) || defined(ESP32)

  return ESP.getCpuFreqMHz();

#else
  return 0;
#endif
}


uint32_t getChipRevision() {

#if defined(ESP32)

  return ESP.getChipRevision();

#else
  return 0;
#endif
}


// =========================================
// WIFI
// =========================================

String getWiFiSSID() {

#if defined(ESP8266) || defined(ESP32)

  return WiFi.SSID();

#else
  return "";
#endif
}

String getWiFiIP() {
#if defined(ESP8266) || defined(ESP32)
  if (isWiFiConnected())
    return WiFi.localIP().toString();
#endif

  return "";
}


int32_t getWiFiRSSI() {
#if defined(ESP8266) || defined(ESP32)
  if (isWiFiConnected())
    return WiFi.RSSI();
#endif


  return 0;
}

bool isWiFiConnected() {
#if defined(ESP8266) || defined(ESP32)
  return WiFi.status() == WL_CONNECTED;
#else
  return false;
#endif
}

String getWiFiGateway() {
#if defined(ESP8266) || defined(ESP32)
  if (isWiFiConnected())
    return WiFi.gatewayIP().toString();
#endif

  return "";
}

String getWiFiSubnetMask() {
#if defined(ESP8266) || defined(ESP32)
  if (isWiFiConnected())
    return WiFi.subnetMask().toString();
#endif

  return "";
}

String getWiFiDNS() {
#if defined(ESP8266) || defined(ESP32)
  if (isWiFiConnected())
    return WiFi.dnsIP().toString();
#endif

  return "";
}

String getWiFiBSSID() {
#if defined(ESP8266) || defined(ESP32)
  if (isWiFiConnected())
    return WiFi.BSSIDstr();
#endif

  return "";
}

// =========================================
// SYSTEM
// =========================================

uint32_t getUptime() {

  return millis() / 1000UL;
}


uint32_t getUptimeMillis() {

  return millis();
}


String getResetReason() {
#if defined(ESP8266)
  return ESP.getResetReason();

#elif defined(ESP32)
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON:   return "Power-on";
    case ESP_RST_EXT:       return "External pin";
    case ESP_RST_SW:        return "Software reset";
    case ESP_RST_PANIC:     return "Exception/panic";
    case ESP_RST_INT_WDT:   return "Interrupt watchdog";
    case ESP_RST_TASK_WDT:  return "Task watchdog";
    case ESP_RST_WDT:       return "Other watchdog";
    case ESP_RST_DEEPSLEEP: return "Deep sleep";
    case ESP_RST_BROWNOUT:  return "Brownout";
    case ESP_RST_SDIO:      return "SDIO";
    default:                return "Unknown";
  }

#else
  return "unknown";
#endif
}


String getSDKVersion() {

#if defined(ESP8266) || defined(ESP32)

  return ESP.getSdkVersion();

#else
  return "unknown";
#endif
}


// =========================================
// TIME
// =========================================

int64_t getUnixTime() {

  time_t now = time(nullptr);

  if (now < 1577836800) {
    return 0;
  }

  return (int64_t)now;
}


bool isTimeSynchronized() {

  return getUnixTime() > 0;
}


// =========================================
// ESP32 PSRAM
// =========================================

uint32_t getPSRAMSize() {

#if defined(ESP32)

  return ESP.getPsramSize();

#else
  return 0;
#endif
}


uint32_t getFreePSRAM() {

#if defined(ESP32)

  return ESP.getFreePsram();

#else
  return 0;
#endif
}


// =========================================
// CAPABILITIES
// =========================================

bool hasWiFi() {

#if defined(ESP8266) || defined(ESP32)
  return true;
#else
  return false;
#endif
}


bool hasHeapInfo() {

#if defined(ESP8266) || defined(ESP32)
  return true;
#else
  return false;
#endif
}


bool hasFlashInfo() {

#if defined(ESP8266) || defined(ESP32)
  return true;
#else
  return false;
#endif
}


bool hasPSRAM() {

#if defined(ESP32)
  return ESP.getPsramSize() > 0;
#else
  return false;
#endif
}

}  // namespace HardwareInfo
