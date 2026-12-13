/*
 * XIAO nRF54LM20A + Wio-SX1262 Blocking LoRa Receiver (RadioLib 8.x)
 * Port of HeltecWiFiLoRa32/SX126x_Receive_Blocking/SX126x_Receive_Blocking.ino
 * Generic ASCII LoRa sniffer: logs payload, RSSI, SNR, and frequency error.
 */

#include <RadioLib.h>

#define RF_FREQUENCY            915000000UL  // Hz (US ISM band)
#define LORA_BANDWIDTH_KHZ      125          // kHz
#define LORA_SPREADING_FACTOR   7            // SF7 (change to match your transmitter)
#define LORA_CODING_RATE        5            // 4/5
#define LORA_PREAMBLE_LENGTH    8            // symbols
#define RX_TIMEOUT_MS           5000UL       // ms

// Wio-SX1262 for XIAO pin mapping (SPI: D8=SCK, D9=MISO, D10=MOSI)
SX1262 radio = new Module(/*NSS*/PIN_D4, /*DIO1*/PIN_D1, /*NRST*/PIN_D2, /*BUSY*/PIN_D3);

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);  // active-low LED off

  Serial.print("[SX1262] Initializing ... ");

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
    Serial.println("success!");
  } else {
    Serial.print("failed, code ");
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
  Serial.print("[SX1262] Waiting for incoming transmission ... ");

  String str;
  int state = radio.receive(str, 0, RX_TIMEOUT_MS);

  if (state == RADIOLIB_ERR_NONE) {
    digitalWrite(LED_BUILTIN, LOW);
    Serial.println("success!");

    Serial.print("[SX1262] Data:\t\t");
    Serial.println(str);

    Serial.print("[SX1262] Length:\t");
    Serial.print(str.length());
    Serial.println(" bytes");

    Serial.print("[SX1262] RSSI:\t\t");
    Serial.print(radio.getRSSI(), 2);
    Serial.println(" dBm");

    Serial.print("[SX1262] SNR:\t\t");
    Serial.print(radio.getSNR(), 2);
    Serial.println(" dB");

    Serial.print("[SX1262] Freq error:\t");
    Serial.print(radio.getFrequencyError());
    Serial.println(" Hz");

    digitalWrite(LED_BUILTIN, HIGH);
  } else if (state == RADIOLIB_ERR_RX_TIMEOUT) {
    Serial.println("timeout!");
  } else if (state == RADIOLIB_ERR_CRC_MISMATCH) {
    Serial.println("CRC error!");
  } else {
    Serial.print("failed, code ");
    Serial.println(state);
  }
}
