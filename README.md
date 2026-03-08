# ESP32-C6 Matter Dimmable Light

This project implements a Matter-enabled dimmable light accessory using the ESP32-C6 microcontroller and Arduino framework. It allows you to control an LED's on/off state and brightness via Matter-compatible smart home platforms.

## Features

- **Matter Protocol**: Secure, local smart home connectivity.
- **Dimmable Light**: Adjust brightness and toggle on/off.
- **State Persistence**: Remembers last on/off state and brightness after reboot.
- **Physical Button Support**: Toggle or decommission the device using the onboard button.
- **Commissioning Support**: Prints pairing code and QR code for onboarding.

## Hardware

- **Board**: Seeed Studio XIAO ESP32C6 (or compatible ESP32-C6 board)
- **LED**: Uses the onboard LED (LED_BUILTIN)
- **Button**: Uses the BOOT button (BOOT_PIN)

## Getting Started

### Prerequisites

- [PlatformIO](https://platformio.org/) installed
- Supported ESP32-C6 board

### Commissioning

- On first boot, the device prints a manual pairing code and QR code URL.
- Use a Matter-compatible app (e.g., Apple Home, Google Home, or others) to commission the device.

### Usage

- **Toggle Light**: Press and release the BOOT button.
- **Decommission**: Hold the BOOT button for 5 seconds to reset pairing.
