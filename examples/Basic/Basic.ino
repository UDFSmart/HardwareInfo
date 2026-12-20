#include "hardware_info.h"


void printHardwareInfo() {
  Serial.println();
  Serial.println(F("========== HARDWARE INFO =========="));

  // PLATFORM
  Serial.println(F("--- PLATFORM ---"));
  Serial.printf("Platform:      %s\n", HardwareInfo::getPlatform().c_str());
  Serial.printf("Chip ID:       %s\n", HardwareInfo::getChipId().c_str());
  Serial.printf("Chip Model:    %s\n", HardwareInfo::getChipModel().c_str());
  Serial.printf("MAC Address:   %s\n", HardwareInfo::getMacAddress().c_str());

  // MEMORY
  Serial.println(F("--- MEMORY ---"));
  Serial.printf("Free Heap:     %u bytes\n", HardwareInfo::getFreeHeap());
  Serial.printf("Free Sketch:   %u bytes\n", HardwareInfo::getFreeSketchSpace());
  Serial.printf("Sketch Size:   %u bytes\n", HardwareInfo::getSketchSize());
  Serial.printf("Flash Size:    %u bytes\n", HardwareInfo::getFlashSize());

  Serial.printf("Flash Real:    %u bytes\n", HardwareInfo::getFlashChipRealSize());

  // CPU
  Serial.println(F("--- CPU ---"));
  Serial.printf("CPU Freq:      %u MHz\n", HardwareInfo::getCpuFrequency());
  Serial.printf("Chip Revision: %u\n", HardwareInfo::getChipRevision());

  // WIFI
  Serial.println(F("--- WIFI ---"));
  Serial.printf("Connected:     %s\n", HardwareInfo::isWiFiConnected() ? "Yes" : "No");
  Serial.printf("SSID:          %s\n", HardwareInfo::getWiFiSSID().c_str());
  Serial.printf("IP:            %s\n", HardwareInfo::getWiFiIP().c_str());
  Serial.printf("RSSI:          %d dBm\n", HardwareInfo::getWiFiRSSI());
  Serial.printf("Gateway:       %s\n", HardwareInfo::getWiFiGateway().c_str());
  Serial.printf("Subnet Mask:   %s\n", HardwareInfo::getWiFiSubnetMask().c_str());
  Serial.printf("DNS:           %s\n", HardwareInfo::getWiFiDNS().c_str());
  Serial.printf("BSSID:         %s\n", HardwareInfo::getWiFiBSSID().c_str());

  // SYSTEM
  Serial.println(F("--- SYSTEM ---"));
  Serial.printf("Uptime:        %u s (%u ms)\n",
                HardwareInfo::getUptime(),
                HardwareInfo::getUptimeMillis());
  Serial.printf("Reset Reason:  %s\n", HardwareInfo::getResetReason().c_str());
  Serial.printf("SDK Version:   %s\n", HardwareInfo::getSDKVersion().c_str());

  // TIME
  Serial.println(F("--- TIME ---"));
  Serial.printf("Unix Time:     %lld\n", (long long)HardwareInfo::getUnixTime());
  Serial.printf("Time Synced:   %s\n", HardwareInfo::isTimeSynchronized() ? "Yes" : "No");

  // ESP32 PSRAM
  Serial.println(F("--- PSRAM ---"));
  Serial.printf("PSRAM Size:    %u bytes\n", HardwareInfo::getPSRAMSize());
  Serial.printf("Free PSRAM:    %u bytes\n", HardwareInfo::getFreePSRAM());

  // CAPABILITIES
  Serial.println(F("--- CAPABILITIES ---"));
  Serial.printf("Has WiFi:      %s\n", HardwareInfo::hasWiFi() ? "Yes" : "No");
  Serial.printf("Has Heap Info: %s\n", HardwareInfo::hasHeapInfo() ? "Yes" : "No");
  Serial.printf("Has Flash:     %s\n", HardwareInfo::hasFlashInfo() ? "Yes" : "No");
  Serial.printf("Has PSRAM:     %s\n", HardwareInfo::hasPSRAM() ? "Yes" : "No");

  Serial.println(F("==================================="));
}

void setup() {
  Serial.begin(115200);
  delay(1000);  // даём Serial Monitor успеть подключиться (особенно актуально для ESP32-C3 / USB CDC)

  printHardwareInfo();
}

void loop() {
  // put your main code here, to run repeatedly:
}
