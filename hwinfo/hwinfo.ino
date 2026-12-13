/*
   Hardware info

   Prints information about the XIAO nRF54LM20A to the Serial Monitor and
   blinks the onboard LED between reports.

   Port of XIAO_MG24/hwinfo/hwinfo.ino (originally by Tamas Jozsi, Silicon Labs)
   to the nrf54l15clean core. Also includes the chip details from the former
   GetChipID sketch (a port of HeltecWiFiLoRa32/GetChipID).
 */

#include <Arduino.h>
#include <nrf54l15_hal.h>

xiao_nrf54l15::TempSensor mcuTemp;

static void print_device_info();
static void print_radio_features();
static void print_chip_info();

void setup()
{
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, !LED_STATE_ON);
  delay(1500);
}

void loop()
{
  print_device_info();
  digitalWrite(LED_BUILTIN, LED_STATE_ON);
  delay(1000);
  digitalWrite(LED_BUILTIN, !LED_STATE_ON);
  delay(2000);
}

static void print_device_info()
{
  Serial.println("Hardware: Seeed Studio XIAO nRF54LM20A");

  Serial.print("Radio features: ");
  print_radio_features();

  char id[17];
  snprintf(id, sizeof(id), "%08lX%08lX",
           (unsigned long)NRF_FICR->INFO.DEVICEID[1],
           (unsigned long)NRF_FICR->INFO.DEVICEID[0]);
  Serial.print("Unique ID: ");
  Serial.println(id);

  print_chip_info();

  Serial.print("CPU speed: ");
  Serial.print((float)F_CPU / 1000000.0f);
  Serial.println(" MHz");

  Serial.print("CPU temperature: ");
  int32_t milliC = 0;
  if (mcuTemp.sampleMilliDegreesC(&milliC)) {
    Serial.print((float)milliC / 1000.0f);
    Serial.println(" C");
  } else {
    Serial.println("read failed");
  }

  int total_heap = dbgHeapTotal();
  int used_heap = dbgHeapUsed();
  Serial.print("Heap usage: ");
  Serial.print(used_heap);
  Serial.print(" bytes / ");
  Serial.print(total_heap);
  Serial.print(" bytes (");
  Serial.print(total_heap > 0 ? (float)used_heap * 100.0f / (float)total_heap : 0.0f);
  Serial.println("%)");

  Serial.print("Core version: ");
  Serial.println(ARDUINO_NRF54L15_CLEAN_VERSION_STRING);

  unsigned long uptime = millis();
  char up[32];
  snprintf(up, sizeof(up), "(%luh %lum %lus)", uptime / 3600000UL,
           (uptime / 60000UL) % 60UL, (uptime / 1000UL) % 60UL);
  Serial.print("Uptime: ");
  Serial.print(uptime);
  Serial.print(" ms ");
  Serial.println(up);

  Serial.println("------------------------------");
}

// Factory information registers (FICR).
static void print_chip_info()
{
  uint32_t variant = NRF_FICR->INFO.VARIANT;
  char variantStr[5] = {
    (char)(variant >> 24), (char)(variant >> 16),
    (char)(variant >> 8), (char)variant, '\0'
  };

  char buf[64];
  snprintf(buf, sizeof(buf), "Part: 0x%08lX Variant: %s (0x%08lX)",
           (unsigned long)NRF_FICR->INFO.PART, variantStr, (unsigned long)variant);
  Serial.println(buf);

  snprintf(buf, sizeof(buf), "Package: 0x%04lX RAM: %lu KB RRAM: %lu KB",
           (unsigned long)NRF_FICR->INFO.PACKAGE,
           (unsigned long)NRF_FICR->INFO.RAM,
           (unsigned long)NRF_FICR->INFO.RRAM);
  Serial.println(buf);

  snprintf(buf, sizeof(buf), "UUID: %08lX-%08lX-%08lX-%08lX",
           (unsigned long)NRF_FICR->INFO.UUID[0],
           (unsigned long)NRF_FICR->INFO.UUID[1],
           (unsigned long)NRF_FICR->INFO.UUID[2],
           (unsigned long)NRF_FICR->INFO.UUID[3]);
  Serial.println(buf);
}

// Reports the radio stacks compiled in through the Tools menu options.
static void print_radio_features()
{
  bool any = false;
#if defined(NRF54L15_CLEAN_BLE_ENABLED) && (NRF54L15_CLEAN_BLE_ENABLED != 0)
  Serial.print("BLE ");
  any = true;
#endif
#if defined(NRF54L15_CLEAN_ZIGBEE_ENABLED) && (NRF54L15_CLEAN_ZIGBEE_ENABLED != 0)
  Serial.print("Zigbee ");
  any = true;
#endif
#if defined(NRF54L15_CLEAN_OPENTHREAD_CORE_ENABLE) && (NRF54L15_CLEAN_OPENTHREAD_CORE_ENABLE != 0)
  Serial.print("Thread ");
  any = true;
#endif
#if defined(NRF54L15_CLEAN_MATTER_CORE_ENABLE) && (NRF54L15_CLEAN_MATTER_CORE_ENABLE != 0)
  Serial.print("Matter ");
  any = true;
#endif
  Serial.println(any ? "" : "None");
}
