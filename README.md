# HardwareInfo

**Cross-platform hardware information library for Arduino-compatible boards.**

HardwareInfo is a lightweight C++ library designed to provide a unified interface for retrieving hardware, memory, CPU, network, and system information across different Arduino-compatible platforms.

The library aims to simplify hardware monitoring and device diagnostics by providing a consistent API regardless of the underlying microcontroller.

## Features

- **Platform information** — platform name, chip ID, and chip model.
- **Hardware information** — MAC address, CPU frequency, and chip revision.
- **Memory information** — free heap, sketch size, free sketch space, and flash size.
- **Wi-Fi information** — connection status, SSID, IP address, RSSI, gateway, subnet mask, DNS, and BSSID.
- **System information** — uptime, reset reason, and SDK version.
- **Time information** — Unix timestamp and time synchronization status.
- **PSRAM information** — total and free PSRAM on supported ESP32 boards.
- **Capability detection** — check whether specific hardware features are supported.

## Supported Platforms

| Platform | Status |
|---|---|
| ESP8266 | Initial target |
| ESP32 | Initial target |
| ESP32-C3 | Initial target |
| Arduino AVR | Planned |
| Arduino SAMD | Planned |
| Raspberry Pi Pico / RP2040 | Planned |

Platform support and available functions depend on the installed Arduino Core version and hardware capabilities.

## Installation

### Arduino IDE

1. Download or clone this repository.
2. Copy the library into your Arduino libraries directory.
3. Restart Arduino IDE.
4. Include the library in your sketch:

```cpp
#include <hardware_info.h>
```

### PlatformIO

Clone or add this repository as a library dependency.

## Usage

```cpp
#include <Arduino.h>
#include <hardware_info.h>

void setup() {
    Serial.begin(115200);

    Serial.println("=== Hardware Information ===");

    Serial.println("Platform: " + HardwareInfo::getPlatform());
    Serial.println("Chip ID: " + HardwareInfo::getChipId());
    Serial.println("Chip Model: " + HardwareInfo::getChipModel());
    Serial.println("MAC Address: " + HardwareInfo::getMacAddress());

    Serial.println("\n=== Memory ===");

    Serial.println("Free Heap: " + String(HardwareInfo::getFreeHeap()));
    Serial.println("Flash Size: " + String(HardwareInfo::getFlashSize()));
    Serial.println("Sketch Size: " + String(HardwareInfo::getSketchSize()));
    Serial.println("Free Sketch Space: " + String(HardwareInfo::getFreeSketchSpace()));

    Serial.println("\n=== CPU ===");

    Serial.println("CPU Frequency: " + String(HardwareInfo::getCpuFrequency()) + " MHz");
    Serial.println("Chip Revision: " + String(HardwareInfo::getChipRevision()));

    Serial.println("\n=== System ===");

    Serial.println("Uptime: " + String(HardwareInfo::getUptime()) + " seconds");
    Serial.println("SDK Version: " + HardwareInfo::getSDKVersion());
    Serial.println("Reset Reason: " + HardwareInfo::getResetReason());

    Serial.println("\n=== Wi-Fi ===");

    if (HardwareInfo::isWiFiConnected()) {
        Serial.println("SSID: " + HardwareInfo::getWiFiSSID());
        Serial.println("IP Address: " + HardwareInfo::getWiFiIP());
        Serial.println("RSSI: " + String(HardwareInfo::getWiFiRSSI()) + " dBm");
        Serial.println("Gateway: " + HardwareInfo::getWiFiGateway());
        Serial.println("Subnet Mask: " + HardwareInfo::getWiFiSubnetMask());
        Serial.println("DNS: " + HardwareInfo::getWiFiDNS());
        Serial.println("BSSID: " + HardwareInfo::getWiFiBSSID());
    } else {
        Serial.println("Wi-Fi is not connected.");
    }

    Serial.println("\n=== Time ===");

    if (HardwareInfo::isTimeSynchronized()) {
        Serial.println("Unix Time: " + String((long)HardwareInfo::getUnixTime()));
    } else {
        Serial.println("Time is not synchronized.");
    }

    Serial.println("\n=== Capabilities ===");

    Serial.println("Wi-Fi: " + String(HardwareInfo::hasWiFi() ? "Yes" : "No"));
    Serial.println("Heap Info: " + String(HardwareInfo::hasHeapInfo() ? "Yes" : "No"));
    Serial.println("Flash Info: " + String(HardwareInfo::hasFlashInfo() ? "Yes" : "No"));
    Serial.println("PSRAM: " + String(HardwareInfo::hasPSRAM() ? "Yes" : "No"));
}

void loop() {
}
```

## API Reference

All functions are available inside the `HardwareInfo` namespace.

### Platform

| Function | Description |
|---|---|
| `getPlatform()` | Returns the platform name. |
| `getChipId()` | Returns the chip identifier. |
| `getChipModel()` | Returns the chip model. |
| `getMacAddress()` | Returns the Wi-Fi station MAC address where supported. |

### Memory

| Function | Description |
|---|---|
| `getFreeHeap()` | Returns available heap memory in bytes. |
| `getFreeSketchSpace()` | Returns available sketch space in bytes. |
| `getSketchSize()` | Returns the current sketch size in bytes. |
| `getFlashSize()` | Returns the flash memory size in bytes. |

### CPU

| Function | Description |
|---|---|
| `getCpuFrequency()` | Returns CPU frequency in MHz. |
| `getChipRevision()` | Returns chip revision where supported. |

### Wi-Fi

| Function | Description |
|---|---|
| `getWiFiSSID()` | Returns the connected network SSID. |
| `getWiFiIP()` | Returns the local IP address. |
| `getWiFiRSSI()` | Returns Wi-Fi signal strength in dBm. |
| `isWiFiConnected()` | Checks whether Wi-Fi is connected. |
| `getWiFiGateway()` | Returns the gateway IP address. |
| `getWiFiSubnetMask()` | Returns the subnet mask. |
| `getWiFiDNS()` | Returns the DNS server IP address. |
| `getWiFiBSSID()` | Returns the connected access point BSSID. |

### System

| Function | Description |
|---|---|
| `getUptime()` | Returns uptime in seconds. |
| `getUptimeMillis()` | Returns uptime in milliseconds. |
| `getResetReason()` | Returns the last reset reason. |
| `getSDKVersion()` | Returns the SDK version. |

### Time

| Function | Description |
|---|---|
| `getUnixTime()` | Returns the current Unix timestamp. |
| `isTimeSynchronized()` | Checks whether the system time appears synchronized. |

Time functions depend on the system clock being configured, for example through NTP.

### PSRAM

| Function | Description |
|---|---|
| `getPSRAMSize()` | Returns total available PSRAM in bytes. |
| `getFreePSRAM()` | Returns free PSRAM in bytes. |

### Capabilities

| Function | Description |
|---|---|
| `hasWiFi()` | Checks whether the platform supports Wi-Fi. |
| `hasHeapInfo()` | Checks whether heap information is supported.
