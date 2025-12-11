#include <LiquidCrystal.h>
#include <LedControl.h>

// ---------------- LCD ----------------
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// ---------------- MAX7219 ----------------
LedControl lc = LedControl(6, 13, 10, 1); // DIN=6, CLK=13, CS=10

// ---------------- IO ----------------
#define BUZZER 8
#define FLASH_LED 9
#define BUTTON 7

// ---------------- Notes we need ----------------
#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_AS4 466
#define NOTE_C5 523

// Happy Birthday melody (full)
const int melody[] = {
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_F4, NOTE_E4,
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_G4, NOTE_F4,
  NOTE_C4, NOTE_C4, NOTE_C5, NOTE_A4, NOTE_F4, NOTE_E4, NOTE_D4,
  NOTE_AS4, NOTE_AS4, NOTE_A4, NOTE_F4, NOTE_G4, NOTE_F4
};

const int durations[] = {
  4,4,2,2,2,1,
  4,4,2,2,2,1,
  4,4,2,2,2,2,1,
  4,4,2,2,2,1
};

const int NUM_NOTES = sizeof(melody) / sizeof(melody[0]);

// ---------------- Matrix drawing (Tetris-style rows) ----------------
byte frame[8];

void clearFrame(byte buf[8]) {
  for (int r = 0; r < 8; r++) buf[r] = 0;
}
void drawFrame(byte buf[8]) {
  for (int r = 0; r < 8; r++) lc.setRow(0, r, buf[r]);
}

// Heart sprite 5x5
const byte HEART_5x5[5] = {
  B01010,
  B11111,
  B11111,
  B01110,
  B00100
};
const int HEART_W = 5;
const int HEART_H = 5;

// Heart animation state (matrix mounted 90° left)
int heartX = 7;
int heartY = 0;

unsigned long lastFall = 0;
const unsigned long fallInterval = 180;

inline void mapXY_90Left(int x, int y, int &xo, int &yo) {
  xo = y;
  yo = 7 - x;
}

void stampHeartRot90Left(int x, int y) {
  for (int sy = 0; sy < HEART_H; sy++) {
    for (int sx = 0; sx < HEART_W; sx++) {
      bool on = (HEART_5x5[sy] >> (HEART_W - 1 - sx)) & 1;
      if (!on) continue;

      int lx = x + sx;
      int ly = y + sy;
      if (lx < 0 || lx > 7 || ly < 0 || ly > 7) continue;

      int px, py;
      mapXY_90Left(lx, ly, px, py);
      frame[py] |= (1 << px);
    }
  }
}

void updateHeartAnimation() {
  unsigned long now = millis();
  if (now - lastFall < fallInterval) return;
  lastFall = now;

  heartX--; // falls "down" for viewer (with your 90° left mount)

  if (heartX < -HEART_W) {
    heartX = 7;
    heartY++;
    if (heartY > 7) heartY = 0;
  }

  clearFrame(frame);
  stampHeartRot90Left(heartX, heartY);
  drawFrame(frame);
}

// ---------------- Song + LED sync ----------------
void playHappyBirthdayWithSync() {
  for (int i = 0; i < NUM_NOTES; i++) {
    int noteMs = 1000 / durations[i];

    tone(BUZZER, melody[i], noteMs);
    digitalWrite(FLASH_LED, HIGH);

    unsigned long start = millis();
    while (millis() - start < (unsigned long)noteMs) {
      updateHeartAnimation();
    }

    noTone(BUZZER);
    digitalWrite(FLASH_LED, LOW);

    unsigned long gapStart = millis();
    while (millis() - gapStart < 60) {
      updateHeartAnimation();
    }
  }
}

// ---------------- Button gating ----------------
bool armed = false;     // becomes true only after button is confirmed released
bool hasRun = false;

bool buttonPressedEvent() {
  // Active-low because INPUT_PULLUP
  static bool lastStable = HIGH;
  static unsigned long lastChange = 0;

  bool raw = digitalRead(BUTTON);

  if (raw != lastStable) {
    lastChange = millis();
    lastStable = raw;
  }

  // stable for 40ms?
  if (millis() - lastChange >= 40) {
    // return true only on a stable LOW (press)
    return (lastStable == LOW);
  }
  return false;
}

void showIntro() {
  lcd.display();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Press button if");
  lcd.setCursor(0, 1);
  lcd.print("getting older!");
}

void showHagMessage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Happy Birthday");
  lcd.setCursor(0, 1);
  lcd.print("you old hag!");
}

void setup() {
  pinMode(BUZZER, OUTPUT);
  pinMode(FLASH_LED, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);

  // LCD message first
  lcd.begin(16, 2);
  showIntro();

  // Matrix init + show heart immediately
  lc.shutdown(0, false);
  lc.setIntensity(0, 6);
  lc.clearDisplay(0);

  clearFrame(frame);
  stampHeartRot90Left(heartX, heartY);
  drawFrame(frame);

  // IMPORTANT: do NOT arm the button until it is released (HIGH)
  // This prevents immediate auto-start if the pin is LOW at boot.
  armed = false;
}

void loop() {
  updateHeartAnimation();

  // Keep intro visible; don’t allow triggering until button is released
  if (!hasRun && !armed) {
    if (digitalRead(BUTTON) == HIGH) {
      // require it to stay released briefly
      static unsigned long releasedSince = 0;
      if (releasedSince == 0) releasedSince = millis();
      if (millis() - releasedSince > 250) armed = true;
    } else {
      // still pressed/shorted, keep waiting
      // and reset timer
      static unsigned long releasedSince = 0;
      releasedSince = 0;
    }
    return; // nothing else until armed
  }

  // Now wait for an actual press
  if (!hasRun && armed && buttonPressedEvent()) {
    // Wait for release so it doesn’t re-trigger
    while (digitalRead(BUTTON) == LOW) {
      updateHeartAnimation();
    }

    showHagMessage();
    playHappyBirthdayWithSync();

    // shut off LCD after song
    lcd.clear();
    lcd.noDisplay();

    hasRun = true;
  }
}
