#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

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

void showWelcome() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(15, 10);
  display.println("ALKALINE DISPENSER");

  display.setTextSize(2);
  display.setCursor(25, 30);
  display.println("READY");

  display.display();
}

void beepOnce() {
  tone(buzzer, 2000, 150);
  delay(180);
  noTone(buzzer);
}

void showPHAnimation(const char* ph) {

  for (int i = 0; i <= 4; i++) {

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    display.setTextSize(1);
    display.setCursor(15, 5);
    display.println("ALKALINE WATER");

    display.setTextSize(2);
    display.setCursor(10, 23);
    display.print("pH: ");
    display.println(ph);

    display.drawRect(10, 52, 108, 7, SSD1306_WHITE);
    display.fillRect(12, 54, i * 25, 3, SSD1306_WHITE);

    display.display();

    delay(120);
  }
}

void showFlushAnimation() {

  for (int i = 0; i <= 100; i += 10) {

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    display.setTextSize(2);
    display.setCursor(12, 10);
    display.println("FLUSHING");

    display.setTextSize(1);
    display.setCursor(25, 36);
    display.println("Outlet Active");

    display.drawRect(10, 52, 108, 8, SSD1306_WHITE);
    display.fillRect(12, 54, i, 4, SSD1306_WHITE);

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
