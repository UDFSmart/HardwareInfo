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

#pragma once

#include <Arduino.h>
#include <stdint.h>

namespace HardwareInfo {

  // =========================================
  // PLATFORM
  // =========================================

  String getPlatform();
  String getChipId();
  String getChipModel();
  String getMacAddress();

  // =========================================
  // MEMORY
  // =========================================

  uint32_t getFreeHeap();
  uint32_t getFreeSketchSpace();
  uint32_t getSketchSize();
  uint32_t getFlashSize();

  uint32_t getFlashChipRealSize();

  // =========================================
  // CPU
  // =========================================

  uint32_t getCpuFrequency();
  uint32_t getChipRevision();

  // =========================================
  // WIFI
  // =========================================

  String getWiFiSSID();
  String getWiFiIP();
  int32_t getWiFiRSSI();

  bool isWiFiConnected();
  String getWiFiGateway();
  String getWiFiSubnetMask();
  String getWiFiDNS();
  String getWiFiBSSID();

  // =========================================
  // SYSTEM
  // =========================================

  uint32_t getUptime();
  uint32_t getUptimeMillis();

  String getResetReason();
  String getSDKVersion();

  // =========================================
  // TIME
  // =========================================

  int64_t getUnixTime();
  bool isTimeSynchronized();

  // =========================================
  // ESP32 PSRAM
  // =========================================

  uint32_t getPSRAMSize();
  uint32_t getFreePSRAM();

  // =========================================
  // CAPABILITIES
  // =========================================

  bool hasWiFi();
  bool hasHeapInfo();
  bool hasFlashInfo();
  bool hasPSRAM();

}
