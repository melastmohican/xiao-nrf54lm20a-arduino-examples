/*
 * XIAO nRF54LM20A + Wio-SX1262 Ping-Pong port (RadioLib 8.x)
 * Compatible with Heltec WiFi LoRa 32 V3 SX126x_PingPong/SX126x_PingPong.ino:
 *   915.0 MHz, BW 125 kHz, SF7, CR 4/5, SyncWord 0x12 (private), Preamble 8, 5 dBm
 *   Variable-length ASCII payload: "hello <n>, Rssi : <rssi>"
 */

#include <RadioLib.h>

#define RF_FREQUENCY            915000000UL  // Hz (US ISM band, matches Heltec pingpong.ino)
#define TX_OUTPUT_POWER         5            // dBm
#define LORA_BANDWIDTH_KHZ      125          // kHz
#define LORA_SPREADING_FACTOR   7            // SF7
#define LORA_CODING_RATE        5            // 4/5
#define LORA_PREAMBLE_LENGTH    8            // symbols
#define RX_TIMEOUT_MS           3000UL       // ms (re-TX on timeout to avoid boot deadlock)
#define BUFFER_SIZE             30

// Wio-SX1262 for XIAO pin mapping (SPI: D8=SCK, D9=MISO, D10=MOSI)
SX1262 radio = new Module(/*NSS*/PIN_D4, /*DIO1*/PIN_D1, /*NRST*/PIN_D2, /*BUSY*/PIN_D3);

enum States_t {
  STATE_RX,
  STATE_TX
};

static char txpacket[BUFFER_SIZE];
static int16_t txNumber = 0;
static int16_t Rssi = 0;
static States_t state = STATE_TX;

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("XIAO nRF54LM20A SX1262 PingPong (Heltec-compatible)");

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
  config.power = TX_OUTPUT_POWER;
  config.preambleLength = LORA_PREAMBLE_LENGTH;

  int rc = radio.begin(config);
  if (rc == RADIOLIB_ERR_NONE) {
    Serial.println("radio.begin() success!");
  } else {
    Serial.print("radio.begin() failed, code ");
    Serial.println(rc);
    while (true) {
      digitalWrite(LED_BUILTIN, LOW);
      delay(100);
      digitalWrite(LED_BUILTIN, HIGH);
      delay(100);
    }
  }

  radio.setDio2AsRfSwitch(true);
  radio.setRfSwitchPins(PIN_D5, RADIOLIB_NC);  // D5 = RF_SW, high while receiving
  state = STATE_TX;
}

void loop() {
  switch (state) {
    case STATE_TX: {
      delay(1000);
      txNumber++;
      snprintf(txpacket, sizeof(txpacket), "hello %d, Rssi : %d", txNumber, Rssi);
      size_t len = strlen(txpacket);

      Serial.print("\r\nsending packet \"");
      Serial.print(txpacket);
      Serial.print("\" , length ");
      Serial.println(len);

      digitalWrite(LED_BUILTIN, LOW);
      int rc = radio.transmit(reinterpret_cast<uint8_t*>(txpacket), len);
      digitalWrite(LED_BUILTIN, HIGH);

      if (rc == RADIOLIB_ERR_NONE) {
        Serial.println("TX done......");
        state = STATE_RX;
      } else {
        Serial.print("TX failed, code ");
        Serial.println(rc);
        state = STATE_TX;
      }
      break;
    }

    case STATE_RX: {
      Serial.println("into RX mode");
      String rxStr;
      int rc = radio.receive(rxStr, 0, RX_TIMEOUT_MS);

      if (rc == RADIOLIB_ERR_NONE) {
        Rssi = static_cast<int16_t>(radio.getRSSI());
        float snr = radio.getSNR();

        Serial.print("\r\nreceived packet \"");
        Serial.print(rxStr);
        Serial.print("\" with Rssi ");
        Serial.print(Rssi);
        Serial.print(" , SNR ");
        Serial.print(snr, 1);
        Serial.print(" , length ");
        Serial.println(rxStr.length());
        Serial.println("wait to send next packet");

        state = STATE_TX;
      } else if (rc == RADIOLIB_ERR_RX_TIMEOUT) {
        Serial.println("RX timeout, retrying TX...");
        state = STATE_TX;
      } else {
        Serial.print("RX failed, code ");
        Serial.println(rc);
        state = STATE_RX;
      }
      break;
    }
  }
}
