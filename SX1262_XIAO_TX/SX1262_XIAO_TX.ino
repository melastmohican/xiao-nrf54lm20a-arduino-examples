// Updated for XIAO nRF54LM20A (nrf54l15clean) + Wio-SX1262 and RadioLib 8.x
// Matches Heltec WiFi LoRa 32 V3 arduino_lora_receiver.ino:
//   915.0 MHz, BW 125 kHz, SF10, CR 4/5, SyncWord 0x12, Preamble 8
//   12-byte packed SensorData payload: chipId[6] + temperature(float) + counter(uint16_t)

#include <RadioLib.h>
#include <nrf54l15_hal.h>

// Wio-SX1262 for XIAO pin mapping (SPI: D8=SCK, D9=MISO, D10=MOSI)
SX1262 radio = new Module(/*NSS*/PIN_D4, /*DIO1*/PIN_D1, /*NRST*/PIN_D2, /*BUSY*/PIN_D3);

xiao_nrf54l15::TempSensor mcuTemp;

struct SensorData {
  uint8_t chipId[6];
  float temperature;
  uint16_t counter;
} __attribute__((packed));

static uint8_t g_chipId[6];
static uint16_t g_packetCount = 0;

static void readChipId(uint8_t out[6]) {
  uint32_t id0 = NRF_FICR->INFO.DEVICEID[0];
  uint32_t id1 = NRF_FICR->INFO.DEVICEID[1];
  out[0] = (uint8_t)(id0 & 0xFFU);
  out[1] = (uint8_t)((id0 >> 8) & 0xFFU);
  out[2] = (uint8_t)((id0 >> 16) & 0xFFU);
  out[3] = (uint8_t)((id0 >> 24) & 0xFFU);
  out[4] = (uint8_t)(id1 & 0xFFU);
  out[5] = (uint8_t)((id1 >> 8) & 0xFFU);
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("XIAO nRF54LM20A Wio-SX1262 LoRa TX (Heltec SensorData format)");

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);  // active-low LED off

  readChipId(g_chipId);
  char idStr[13];
  snprintf(idStr, sizeof(idStr), "%02X%02X%02X%02X%02X%02X",
           g_chipId[0], g_chipId[1], g_chipId[2],
           g_chipId[3], g_chipId[4], g_chipId[5]);
  Serial.print("Chip ID: ");
  Serial.println(idStr);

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
}

void loop() {
  int32_t milliC = 0;
  float tempC = 0.0f;
  if (mcuTemp.sampleMilliDegreesC(&milliC)) {
    tempC = static_cast<float>(milliC) / 1000.0f;
  }

  SensorData pkt;
  memcpy(pkt.chipId, g_chipId, sizeof(pkt.chipId));
  pkt.temperature = tempC;
  pkt.counter = g_packetCount;

  Serial.print("Sending packet #");
  Serial.print(pkt.counter);
  Serial.print(" Temp=");
  Serial.print(pkt.temperature, 2);
  Serial.println(" C ...");

  digitalWrite(LED_BUILTIN, LOW);
  int state = radio.transmit(reinterpret_cast<uint8_t*>(&pkt), sizeof(pkt));
  digitalWrite(LED_BUILTIN, HIGH);

  if (state == RADIOLIB_ERR_NONE) {
    RadioLibTime_t toaUs = radio.getTimeOnAir(sizeof(pkt));
    int bps = (toaUs > 0) ? (int)((sizeof(pkt) * 8ULL * 1000000ULL) / toaUs) : 0;
    Serial.print("TX success! Datarate: ");
    Serial.print(bps);
    Serial.println(" bps");
    g_packetCount++;
  } else if (state == RADIOLIB_ERR_PACKET_TOO_LONG) {
    Serial.println("TX failed: packet too long!");
  } else if (state == RADIOLIB_ERR_TX_TIMEOUT) {
    Serial.println("TX failed: timeout!");
  } else {
    Serial.print("TX failed, code ");
    Serial.println(state);
  }

  delay(3000);
}
