#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

const int buttons[] = {2, 3, 4, 5, 6, 7};

const char* phValues[] = {
  "5.5", "7.5", "8.5", "9.5", "10.5"
};

const int pumpLED = 8;
const int outletLED = 9;
const int buzzer = 10;

int lastReading[6] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};
int stableState[6] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};

unsigned long lastDebounceTime[6] = {0};
const unsigned long debounceDelay = 50;

bool flushing = false;
int selectedPH = -1;

void drawWaterDrop(int cx, int topY) {
  display.fillTriangle(cx, topY, cx - 10, topY + 18, cx + 10, topY + 18, SSD1306_WHITE);
  display.fillCircle(cx, topY + 20, 10, SSD1306_WHITE);
  display.drawPixel(cx + 5, topY + 19, SSD1306_BLACK);
  display.drawPixel(cx + 6, topY + 21, SSD1306_BLACK);
  display.drawPixel(cx + 5, topY + 23, SSD1306_BLACK);
  display.drawPixel(cx + 4, topY + 24, SSD1306_BLACK);
  display.drawPixel(cx + 2, topY + 25, SSD1306_BLACK);
}

void drawWaves(float phase) {
  for (int x = 0; x < SCREEN_WIDTH; x++) {
    int y1 = 50 + (int)(4.0 * sin((x * 0.14) + phase));
    display.drawPixel(x, y1, SSD1306_WHITE);
    display.drawPixel(x, y1 + 1, SSD1306_WHITE);

    if ((x / 6) % 2 == 0) {
      int y2 = 58 + (int)(2.5 * sin((x * 0.14) + phase + 1.2));
      display.drawPixel(x, y2, SSD1306_WHITE);
    }
  }
}

void showWelcome() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(40, 8);
  display.println("ALKALINE");

  display.setCursor(40, 20);
  display.println("DISPENSE");

  display.setCursor(34, 32);
  display.println("CONTROLLER");

  drawWaves(0.0);
  display.display();
}

void beepOnce() {
  tone(buzzer, 2000, 150);
  delay(180);
  noTone(buzzer);
}

void showPHAnimation(const char* ph) {

  for (int frame = 0; frame < 6; frame++) {

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    drawWaterDrop(22, 8);

    display.setTextSize(2);
    display.setCursor(42, 16);
    display.print("pH ");
    display.print(ph);

    drawWaves(frame * 0.7);

    display.display();
    delay(110);
  }
}

void showFlushAnimation() {

  for (int frame = 0; frame < 10; frame++) {

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    display.setTextSize(2);
    display.setCursor(16, 10);
    display.println("FLUSHING");

    display.setTextSize(1);
    display.setCursor(25, 32);
    display.println("Outlet Active");

    drawWaves(frame * 0.9);

    display.display();
    delay(100);
  }
}

void selectPH(int index) {

  selectedPH = index;
  flushing = false;

  digitalWrite(pumpLED, HIGH);
  digitalWrite(outletLED, LOW);

  beepOnce();

  showPHAnimation(phValues[index]);
}

void stopAndFlush() {

  flushing = true;
  selectedPH = -1;

  digitalWrite(pumpLED, LOW);
  digitalWrite(outletLED, HIGH);

  showFlushAnimation();
}

void setup() {

  Serial.begin(9600);

  for (int i = 0; i < 6; i++) {
    pinMode(buttons[i], INPUT_PULLUP);
  }

  pinMode(pumpLED, OUTPUT);
  pinMode(outletLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(pumpLED, LOW);
  digitalWrite(outletLED, LOW);
  digitalWrite(buzzer, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED initialization failed!");
    while (true) {}
  }

  display.clearDisplay();
  showWelcome();
}

void loop() {

  for (int i = 0; i < 6; i++) {

    int reading = digitalRead(buttons[i]);

    if (reading != lastReading[i]) {
      lastDebounceTime[i] = millis();
    }

    if ((millis() - lastDebounceTime[i]) > debounceDelay) {

      if (reading != stableState[i]) {

        stableState[i] = reading;

        if (stableState[i] == LOW) {

          if (i < 5) {
            selectPH(i);
          }
          else {
            stopAndFlush();
          }
        }
      }
    }

    lastReading[i] = reading;
  }
}
