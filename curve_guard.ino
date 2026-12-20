#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>

// Single-pin mapping (same as your BenchTwin wiring)
// OLED VCC        -> ESP32 3V3
// OLED GND        -> Common GND
// OLED SDA        -> ESP32 GPIO21
// OLED SCL        -> ESP32 GPIO22
// WS2812B 5V      -> ESP32 VIN (5V)
// WS2812B GND     -> Common GND
// WS2812B DIN     -> ESP32 GPIO13 (via 330 ohm resistor)
// Active Buzzer + -> ESP32 GPIO27
// Active Buzzer - -> Common GND
// Blue LED +      -> ESP32 GPIO25 (via 220 ohm resistor)
// Blue LED -      -> Common GND
// Red LED +       -> ESP32 GPIO26 (via 220 ohm resistor)
// Red LED -       -> Common GND

#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_ADDR 0x3C
#define OLED_SDA 21
#define OLED_SCL 22

#define STRIP_PIN 13
#define NUM_LEDS 8
#define BLUE_LED_PIN 25
#define RED_LED_PIN 26
#define BUZZER_PIN 27

Adafruit_SSD1306 oled(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
Adafruit_NeoPixel strip(NUM_LEDS, STRIP_PIN, NEO_GRB + NEO_KHZ800);

int mode = 0; // 0=CLEAR, 1=2-WHEELER, 2=HEAVY/OBS, 3=PEDESTRIAN
float distM = 0.0f;
bool oledOk = false;
unsigned long lastOledMs = 0;
unsigned long lastLedMs = 0;

void drawOled() {
  if (!oledOk) return;

  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("CurveGuard 2W | BIKE");

  if (mode == 0) {
    oled.setTextSize(2);
    oled.setCursor(0, 20);
    oled.println("CLEAR");
    oled.setTextSize(1);
    oled.setCursor(0, 48);
    oled.println("Send 1, 2, 3, or 0");
  } else {
    char* name = "HAZARD";
    if (mode == 1) name = "2-WHEELER";
    if (mode == 2) name = "HEAVY/OBS";
    if (mode == 3) name = "PEDESTRIAN";

    oled.setTextSize(2);
    oled.setCursor(0, 16);
    oled.println(name);

    oled.setTextSize(1);
    oled.setCursor(0, 42);
    oled.print("Dist: ");
    oled.print(distM, 1);
    oled.println(" m");

    oled.setCursor(0, 54);
    if (mode == 2 && distM <= 3.0f) {
      oled.println("CLOSE ZONE (<=3.0m)!");
    } else {
      oled.println("APPROACHING CURVE");
    }
  }
  oled.display();
}

void setMode(int newMode, float newDist) {
  mode = newMode;
  distM = newDist;

  digitalWrite(BLUE_LED_PIN, (mode == 1) ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, (mode == 2) ? HIGH : LOW);

  if (mode == 0) {
    strip.clear();
    strip.show();
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("MODE=0 CLEAR | STRIP OFF | BUZZER OFF");
  } else if (mode == 1) {
    Serial.println("MODE=1 2-WHEELER (4.5m) | BLUE CHASE | BUZZER OFF");
  } else if (mode == 2) {
    Serial.println("MODE=2 HEAVY/OBS (2.0m) | RED CHASE | BUZZER ON");
  } else if (mode == 3) {
    Serial.println("MODE=3 PEDESTRIAN (3.2m) | GREEN CHASE | BUZZER OFF");
  }

  drawOled();
}

void setup() {
  Serial.begin(115200);

  pinMode(BLUE_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BLUE_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin(OLED_SDA, OLED_SCL);
  oledOk = oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);

  strip.begin();
  strip.setBrightness(90);
  strip.clear();
  strip.show();

  // 120ms startup beep to verify buzzer wiring
  digitalWrite(BUZZER_PIN, HIGH);
  delay(120);
  digitalWrite(BUZZER_PIN, LOW);

  setMode(0, 0.0f);
  Serial.println("READY - Press 1, 2, 3, or 0");
}

void loop() {
  unsigned long now = millis();

  // React instantly to single key: 1, 2, 3, or 0
  if (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '1') setMode(1, 4.5f);
    else if (c == '2') setMode(2, 2.0f);
    else if (c == '3') setMode(3, 3.2f);
    else if (c == '0') setMode(0, 0.0f);
  }

  // Update WS2812B LED strip every 100ms (prevents simulator crash/lag)
  if (mode != 0 && (now - lastLedMs >= 100)) {
    lastLedMs = now;
    uint32_t col = strip.Color(255, 20, 0);
    if (mode == 1) col = strip.Color(0, 140, 255);
    else if (mode == 3) col = strip.Color(0, 220, 70);

    int activeLed = (now / ((mode == 2) ? 100 : 180)) % NUM_LEDS;
    strip.clear();
    strip.setPixelColor(activeLed, col);
    if (mode == 2) {
      strip.setPixelColor((activeLed + NUM_LEDS - 1) % NUM_LEDS, col);
    }
    strip.show();
  }

  // Buzzer pulses only when mode is 2 (distance <= 3.0 m)
  if (mode == 2 && distM <= 3.0f) {
    digitalWrite(BUZZER_PIN, ((now / 150) % 2 == 0) ? HIGH : LOW);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Refresh OLED periodically just in case
  if (now - lastOledMs >= 500) {
    lastOledMs = now;
    drawOled();
  }

  delay(20);
}