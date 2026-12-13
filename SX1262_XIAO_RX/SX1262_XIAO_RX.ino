// Updated for XIAO nRF54LM20A (nrf54l15clean) + Wio-SX1262 and RadioLib 8.x
// Matches Heltec WiFi LoRa 32 V3 arduino_lora_sender.ino:
//   915.0 MHz, BW 125 kHz, SF10, CR 4/5, SyncWord 0x12, Preamble 8
//   12-byte packed SensorData payload: chipId[6] + temperature(float) + counter(uint16_t)

#include <U8g2lib.h>
#include <RadioLib.h>

// Optional SSD1306 software I2C display, SCL=PIN_D6, SDA=PIN_D7
U8G2_SSD1306_128X64_NONAME_F_SW_I2C display(U8G2_R0, /*clock=*/ PIN_D6, /*data=*/ PIN_D7, /*reset=*/ U8X8_PIN_NONE);

// Wio-SX1262 for XIAO pin mapping (SPI: D8=SCK, D9=MISO, D10=MOSI)
SX1262 radio = new Module(/*NSS*/PIN_D4, /*DIO1*/PIN_D1, /*NRST*/PIN_D2, /*BUSY*/PIN_D3);

struct SensorData {
  uint8_t chipId[6];
  float temperature;
  uint16_t counter;
} __attribute__((packed));

static uint16_t g_packetsReceived = 0;
static uint16_t g_packetsError = 0;

void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println("XIAO nRF54LM20A Wio-SX1262 LoRa RX (Heltec SensorData format)");

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);  // active-low LED off

  radio.tcxoVoltage = RadioLibTCXOVoltage_t::Voltage1V7;
  radio.useRegulatorLDO = false;

  ConfigLoRa_t config;
  config.frequency = RADIOLIB_UNIT_MEGA(915);
  config.bandwidth = RADIOLIB_UNIT_KILO(125);
  config.spreadingFactor = 10;
  config.codingRate = 5;
  config.syncWord = RADIOLIB_LORA_SYNC_WORD_PRIVATE;
  config.power = 14;
  config.preambleLength = 8;

  int state = radio.begin(config);
  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("radio.begin() success!");
  } else {
    Serial.print("radio.begin() failed, code ");
    Serial.println(state);
    while (true) {
      digitalWrite(LED_BUILTIN, LOW);
      delay(100);
      digitalWrite(LED_BUILTIN, HIGH);
      delay(100);
    }
  }

  radio.setDio2AsRfSwitch(true);
  radio.setRfSwitchPins(PIN_D5, RADIOLIB_NC);  // D5 = RF_SW, high while receiving

  display.begin();
  display.clearBuffer();
  display.setFont(u8g2_font_8x13B_tr);
  display.setCursor(0, 15);
  display.print("XIAO SX1262 RX");
  display.setCursor(0, 35);
  display.print("915MHz SF10");
  display.setCursor(0, 55);
  display.print("Listening...");
  display.sendBuffer();

  Serial.println("Listening for packets...");
}

void loop() {
  uint8_t packet[sizeof(SensorData)];
  int state = radio.receive(packet, sizeof(packet));

  if (state == RADIOLIB_ERR_NONE) {
    digitalWrite(LED_BUILTIN, LOW);  // LED on while handling packet

    size_t packetSize = radio.getPacketLength();
    if (packetSize == sizeof(SensorData)) {
      g_packetsReceived++;

      SensorData data;
      memcpy(&data, packet, sizeof(SensorData));

      float rssi = radio.getRSSI();
      float snr = radio.getSNR();

      char chipIdStr[13];
      snprintf(chipIdStr, sizeof(chipIdStr), "%02X%02X%02X%02X%02X%02X",
               data.chipId[0], data.chipId[1], data.chipId[2],
               data.chipId[3], data.chipId[4], data.chipId[5]);

      Serial.println("\n--- Packet Received ---");
      Serial.print("Chip ID: ");
      Serial.println(chipIdStr);
      Serial.print("Temperature: ");
      Serial.print(data.temperature, 2);
      Serial.println(" C");
      Serial.print("Counter: ");
      Serial.println(data.counter);
      Serial.print("RSSI: ");
      Serial.print(rssi, 2);
      Serial.println(" dBm");
      Serial.print("SNR: ");
      Serial.print(snr, 2);
      Serial.println(" dB");
      Serial.print("Total received: ");
      Serial.println(g_packetsReceived);

      display.clearBuffer();
      display.setFont(u8g2_font_8x13B_tr);
      display.setCursor(0, 15);
      display.print("ID:");
      display.print(chipIdStr + 4);
      display.setCursor(0, 31);
      display.print("Pkt:");
      display.print(data.counter);
      display.print(" ");
      display.print(data.temperature, 1);
      display.print("C");
      display.setCursor(0, 47);
      display.print("RSSI:");
      display.print((int)rssi);
      display.print("dBm");
      display.setCursor(0, 63);
      display.print("SNR:");
      display.print(snr, 1);
      display.print("dB");
      display.sendBuffer();
    } else {
      g_packetsError++;
      Serial.print("Invalid packet size: ");
      Serial.print(packetSize);
      Serial.println(" bytes (expected 12)");
    }

    digitalWrite(LED_BUILTIN, HIGH);
  } else if (state == RADIOLIB_ERR_RX_TIMEOUT) {
    // Normal RX timeout, keep listening
  } else if (state == RADIOLIB_ERR_CRC_MISMATCH) {
    g_packetsError++;
    Serial.println("CRC error!");
  } else {
    g_packetsError++;
    Serial.print("Receive failed, code ");
    Serial.println(state);
  }
}
