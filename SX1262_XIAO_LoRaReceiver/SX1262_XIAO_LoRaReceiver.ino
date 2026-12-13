/*
 * XIAO nRF54LM20A + Wio-SX1262 Simple ASCII LoRa Receiver (RadioLib 8.x)
 * Port of HeltecWiFiLoRa32/LoRaReceiver/LoRaReceiver.ino
 *   915.0 MHz, BW 125 kHz, SF7, CR 4/5, SyncWord 0x12 (private), Preamble 8
 *   Receives ASCII strings (pairs with SX1262_XIAO_LoRaSender or Heltec LoRaSender).
 */

#include <RadioLib.h>

#define RF_FREQUENCY            915000000UL  // Hz
#define LORA_BANDWIDTH_KHZ      125          // kHz
#define LORA_SPREADING_FACTOR   7            // SF7
#define LORA_CODING_RATE        5            // 4/5
#define LORA_PREAMBLE_LENGTH    8            // symbols
#define RX_TIMEOUT_MS           5000UL       // ms

// Wio-SX1262 for XIAO pin mapping (SPI: D8=SCK, D9=MISO, D10=MOSI)
SX1262 radio = new Module(/*NSS*/PIN_D4, /*DIO1*/PIN_D1, /*NRST*/PIN_D2, /*BUSY*/PIN_D3);

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("XIAO nRF54LM20A SX1262 LoRaReceiver (RadioLib 8)");

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);  // active-low LED off

  radio.tcxoVoltage = RadioLibTCXOVoltage_t::Voltage1V7;
  radio.useRegulatorLDO = false;

  ConfigLoRa_t config;
  config.frequency = RF_FREQUENCY;
  config.bandwidth = RADIOLIB_UNIT_KILO(LORA_BANDWIDTH_KHZ);
  config.spreadingFactor = LORA_SPREADING_FACTOR;
  config.codingRate = LORA_CODING_RATE;
  config.syncWord = RADIOLIB_LORA_SYNC_WORD_PRIVATE;
  config.power = 14;
  config.preambleLength = LORA_PREAMBLE_LENGTH;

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
  Serial.println("into RX mode");
}

void loop() {
  String rxStr;
  int state = radio.receive(rxStr, 0, RX_TIMEOUT_MS);

  if (state == RADIOLIB_ERR_NONE) {
    digitalWrite(LED_BUILTIN, LOW);
    int16_t rssi = static_cast<int16_t>(radio.getRSSI());
    float snr = radio.getSNR();

    Serial.print("\r\nreceived packet \"");
    Serial.print(rxStr);
    Serial.print("\" with rssi ");
    Serial.print(rssi);
    Serial.print(" , snr ");
    Serial.print(snr, 1);
    Serial.print(" , length ");
    Serial.println(rxStr.length());

    digitalWrite(LED_BUILTIN, HIGH);
    Serial.println("into RX mode");
  } else if (state == RADIOLIB_ERR_RX_TIMEOUT) {
    // Keep listening quietly
  } else if (state == RADIOLIB_ERR_CRC_MISMATCH) {
    Serial.println("CRC error!");
  } else {
    Serial.print("RX failed, code ");
    Serial.println(state);
  }
}
