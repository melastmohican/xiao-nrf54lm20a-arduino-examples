/*
 * XIAO nRF54LM20A + Wio-SX1262 Simple ASCII LoRa Sender (RadioLib 8.x)
 * Port of HeltecWiFiLoRa32/LoRaSender/LoRaSender.ino
 *   915.0 MHz, BW 125 kHz, SF7, CR 4/5, SyncWord 0x12 (private), Preamble 8, 5 dBm
 *   Sends "Hello world number 0.01", "0.02", ... every 1 second.
 */

#include <RadioLib.h>

#define RF_FREQUENCY            915000000UL  // Hz
#define TX_OUTPUT_POWER         5            // dBm
#define LORA_BANDWIDTH_KHZ      125          // kHz
#define LORA_SPREADING_FACTOR   7            // SF7
#define LORA_CODING_RATE        5            // 4/5
#define LORA_PREAMBLE_LENGTH    8            // symbols
#define BUFFER_SIZE             32

// Wio-SX1262 for XIAO pin mapping (SPI: D8=SCK, D9=MISO, D10=MOSI)
SX1262 radio = new Module(/*NSS*/PIN_D4, /*DIO1*/PIN_D1, /*NRST*/PIN_D2, /*BUSY*/PIN_D3);

static char txpacket[BUFFER_SIZE];
static uint32_t txCenti = 0;  // counts in 0.01 increments (avoids %f in snprintf)

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("XIAO nRF54LM20A SX1262 LoRaSender (RadioLib 8)");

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
  delay(1000);
  txCenti++;
  snprintf(txpacket, sizeof(txpacket), "Hello world number %lu.%02lu",
           (unsigned long)(txCenti / 100UL), (unsigned long)(txCenti % 100UL));
  size_t len = strlen(txpacket);

  Serial.print("\r\nsending packet \"");
  Serial.print(txpacket);
  Serial.print("\" , length ");
  Serial.println(len);

  digitalWrite(LED_BUILTIN, LOW);
  int state = radio.transmit(reinterpret_cast<uint8_t*>(txpacket), len);
  digitalWrite(LED_BUILTIN, HIGH);

  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("TX done......");
  } else if (state == RADIOLIB_ERR_TX_TIMEOUT) {
    Serial.println("TX Timeout......");
  } else {
    Serial.print("TX failed, code ");
    Serial.println(state);
  }
}
