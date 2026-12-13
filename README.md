# Seeed Studio XIAO nRF54LM20A Sketches

[![GitHub](https://img.shields.io/badge/GitHub-xiao--nrf54lm20a--arduino--examples-blue?logo=github)](https://github.com/melastmohican/xiao-nrf54lm20a-arduino-examples)

Arduino sketches for the Seeed Studio XIAO nRF54LM20A, powered by the Nordic nRF54LM20A (ARM Cortex-M33, 2.4 GHz multi-protocol radio), including LoRa sketches for the Wio-SX1262 for XIAO.

## Status

All sketches compile with the versions listed below. `hwinfo` and all six LoRa sketches have also been run on hardware, the LoRa ones against a Heltec WiFi LoRa 32 V3. The other sketches are only confirmed to compile.

## Hardware Setup

- Board: Seeed Studio XIAO nRF54LM20A or nRF54LM20A Sense
- Memory: 2 MB on-chip non-volatile memory, 512 KB RAM, 8 MB external QSPI flash
- Power management: nPM1300 PMIC
- Sense only: LSM6DS3TR-C 6-axis IMU and PDM microphone
- LoRa (optional): Wio-SX1262 for XIAO
- OLED (optional, `SX1262_XIAO_RX` only): SSD1306 128x64 on software I2C

### Pinout

![Seeed Studio XIAO nRF54LM20A Pinout](https://files.seeedstudio.com/wiki/XIAO_nRF54LM20A/fix/XIAO_nRF54LM20A_f.png)

- Onboard:
  - RGB LED: `LED_RED`, `LED_GREEN`, `LED_BLUE`, active low. `LED_BUILTIN` is the red one.
  - User button: `PIN_BUTTON`, active low
- Wio-SX1262 wiring:
  - `NSS`: `D4`
  - `DIO1`: `D1`
  - `NRST`: `D2`
  - `BUSY`: `D3`
  - `RF_SW`: `D5` (receive is about 30 dB weaker if it is not driven)
  - `SCK` / `MISO` / `MOSI`: `D8` / `D9` / `D10`
- OLED: `SCL` on `D6`, `SDA` on `D7`

## Software Prerequisites

- Tool: `arduino-cli` (tested with 1.6.0)
- Core: `nrf54l15clean:nrf54l15clean` version 1.0.24 ([lolren/nrf54-arduino-core](https://github.com/lolren/nrf54-arduino-core))
- Board FQBN: `nrf54l15clean:nrf54l15clean:xiao_nrf54lm20b` (listed as "XIAO nRF54LM20A / Sense"; the `lm20b` in the ID is expected)
- Libraries:
  - Bundled with the core: Bluefruit52Lib, Adafruit_SPIFlash
  - [RadioLib](https://github.com/jgromes/RadioLib) 8.0.0 (LoRa sketches)
  - [U8g2](https://github.com/olikraus/u8g2) (`SX1262_XIAO_RX` only)

## Directory Structure and Sketches

### 1. Basics and Diagnostics

- `Blink/`: Toggles the onboard LED once a second.
- `RGBlink/`: Cycles the RGB LED through seven colors.
- `hwinfo/`: Reports radio features, chip details from the FICR registers (device ID, part, variant, package, RAM, RRAM, UUID), CPU clock, die temperature, heap usage, core version and uptime.
- `FlashInfo/`: Reads the JEDEC ID and size of the onboard QSPI flash, then puts it in deep power-down.

### 2. Bluetooth LE

- `BleActiveScanner/`: Scans with `SCAN_REQ` and logs advertising and scan response payloads (core HAL).
- `central_scan/`: Bluefruit central scanner that flags BLE UART devices. It waits for the Serial Monitor before starting.
- `beacon/`: Bluefruit beacon advertiser.
- `nrf_blinky/`: Peripheral with the Nordic LED Button Service. A connected app can control the LED; the button is read from `D0`.

### 3. LoRa (Wio-SX1262, 915 MHz)

Attach the antenna before powering a transmitting sketch.

All use BW 125 kHz, CR 4/5, sync word `0x12`, preamble 8. Change `RF_FREQUENCY` or `config.frequency` if 915 MHz is not legal where you are.

| Sketch | SF | Payload | Pairs with |
|---|---|---|---|
| `SX1262_XIAO_LoRaSender/` | 7 | ASCII string every second | `LoRaReceiver`, `Receive_Blocking` |
| `SX1262_XIAO_LoRaReceiver/` | 7 | ASCII string | `LoRaSender` |
| `SX1262_XIAO_Receive_Blocking/` | 7 | Any; logs RSSI, SNR, frequency error | `LoRaSender` |
| `SX1262_XIAO_PingPong/` | 7 | `hello <n>, Rssi : <rssi>` | A second ping-pong board |
| `SX1262_XIAO_TX/` | 10 | 12-byte `SensorData` | `SX1262_XIAO_RX` |
| `SX1262_XIAO_RX/` | 10 | 12-byte `SensorData`, shown on OLED | `SX1262_XIAO_TX` |

The LoRa sketches are also meant to work with their Heltec WiFi LoRa 32 V3 counterparts.

### Matter

There are no Matter sketches here. The Arduino core's Matter support is experimental and cannot be added to Home Assistant or another hub. For that, see Seeed's [Matter guide](https://wiki.seeedstudio.com/xiao_nrf54lm20a_with_matter/), which uses the nRF Connect SDK.

## Core Examples for This Board

The core ships more examples than are copied here. Find them in the Arduino IDE under `File > Examples`:

- `nRF54-Board-Examples > XIAO-nRF54LM20A`: QSPI flash info, read/write and deep sleep, RGB LED
- `nRF54-Board-Examples > XIAO-nRF54LM20A-Sense`: IMU and microphone
- `Nrf54L15-Clean-Implementation > PMIC`: nPM1300 battery, charger and low-power control
- `Nrf54L15-Clean-Implementation > BLE`, `LowPower`, `Thread`, `Zigbee`

## Build and Flash

Compile:

```sh
arduino-cli compile -b nrf54l15clean:nrf54l15clean:xiao_nrf54lm20b hwinfo
```

Upload:

```sh
arduino-cli upload -p /dev/cu.usbmodemXXXX -b nrf54l15clean:nrf54l15clean:xiao_nrf54lm20b hwinfo
```

Open the serial monitor:

```sh
arduino-cli monitor -p /dev/cu.usbmodemXXXX -c baudrate=115200
```

## Credits

Several sketches come from the Arduino core and other projects. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Resources

### XIAO nRF54LM20A

- [Product page](https://www.seeedstudio.com/Seeed-Studio-XIAO-nRF54LM20A-Pre-Soldered-p-6843.html)
- Seeed wiki:
  - [Getting started](https://wiki.seeedstudio.com/xiao_nrf54lm20a_getting_started/)
  - [Arduino](https://wiki.seeedstudio.com/xiao_nrf54lm20a_with_arduino/)
  - [nRF Connect SDK](https://wiki.seeedstudio.com/xiao_nrf54lm20a_ncs/)
  - [MicroPython](https://wiki.seeedstudio.com/xiao_nrf54lm20a_with_micropython/)
  - [Pin multiplexing](https://wiki.seeedstudio.com/xiao_nrf54lm20a_pin_multiplexing/)
  - [Onboard peripherals](https://wiki.seeedstudio.com/xiao_nrf54lm20a_with_onboard/)
  - [Low power](https://wiki.seeedstudio.com/xiao_nrf54lm20a_with_low_power/)
  - [Bluetooth low power](https://wiki.seeedstudio.com/xiao_nrf54lm20a_with_bluetooth_lowpower/)
  - [Matter](https://wiki.seeedstudio.com/xiao_nrf54lm20a_with_matter/)
  - [NFC](https://wiki.seeedstudio.com/xiao_nrf54lm20a_with_nfc/)
  - [ePaper and SD card](https://wiki.seeedstudio.com/xiao_nrf54lm20a_with_epaper_and_sdcard/)
- [Seeed blog: Meet XIAO nRF54LM20A Sense](https://www.seeedstudio.com/blog/2026/06/30/meet-xiao-nrf54lm20a-sense-motion-wake-up-always-connected-built-for-ultra-low-power/)
- [platform-seeedboards](https://github.com/Seeed-Studio/platform-seeedboards)
- [Nordic news](https://www.nordicsemi.com/Nordic-news/2026/09/Seeeds-XIAO-nRF54LM20A-Sense-and-XIAO-nRF54LM20A-support-battery-powered-applications-with-security)
- [Hackster: launch announcement](https://www.hackster.io/news/seeed-studio-launches-new-xiao-dev-boards-equipped-with-nrf54lm20a-socs-a762430a0666)
- [Hackster: getting started](https://www.hackster.io/r-scott-coppersmith/getting-started-with-the-new-seeed-studio-xiao-nrf54lm20a-0dd291)
- [lolren/nrf54-arduino-core](https://github.com/lolren/nrf54-arduino-core)

### Wio-SX1262 for XIAO

- [Product page](https://www.seeedstudio.com/Wio-SX1262-for-XIAO-p-6379.html)
- [LoRa mesh hardware guide](https://www.seeedstudio.com/blog/2026/09/11/lora-mesh-network-hardware-guide/)
- [Forum: LoRa point-to-point with XIAO](https://forum.seeedstudio.com/t/using-the-wio-sx1262-for-xiao-to-easily-build-lora-point-to-point-communication-with-various-xiaos/291605)
- [Meshtastic docs](https://meshtastic.org/docs/hardware/devices/seeed-studio/wio-series/wio-sx1262s/)
- [Meshtastic kit: XIAO ESP32S3](https://wiki.seeedstudio.com/xiao_esp32s3_&_wio_SX1262_kit_for_meshtastic/)
- [Meshtastic kit: XIAO nRF52840](https://wiki.seeedstudio.com/xiao_nrf52840&_wio_SX1262_kit_for_meshtastic/)
