/*
  RGBlink

  Cycles the onboard active-low RGB LED on the XIAO nRF54LM20A through
  Red, Green, Blue, Yellow, Cyan, Magenta, and White, printing each color
  to Serial.
*/

#define ON_TIME_MS  500
#define OFF_TIME_MS 250

#ifndef LED_STATE_ON
#define LED_STATE_ON LOW
#endif

struct RgbColor {
  const char *name;
  bool r;
  bool g;
  bool b;
};

static const RgbColor palette[] = {
  { "Red",     true,  false, false },
  { "Green",   false, true,  false },
  { "Blue",    false, false, true  },
  { "Yellow",  true,  true,  false },
  { "Cyan",    false, true,  true  },
  { "Magenta", true,  false, true  },
  { "White",   true,  true,  true  },
};

static void setRgb(bool r, bool g, bool b) {
  const uint8_t on = LED_STATE_ON;
  const uint8_t off = (LED_STATE_ON == LOW) ? HIGH : LOW;

  digitalWrite(LED_RED,   r ? on : off);
  digitalWrite(LED_GREEN, g ? on : off);
  digitalWrite(LED_BLUE,  b ? on : off);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  setRgb(false, false, false);
}

void loop() {
  for (size_t i = 0; i < sizeof(palette) / sizeof(palette[0]); i++) {
    Serial.print("RGB LED: ");
    Serial.println(palette[i].name);

    setRgb(palette[i].r, palette[i].g, palette[i].b);
    delay(ON_TIME_MS);

    setRgb(false, false, false);
    delay(OFF_TIME_MS);
  }
}
