#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

U8G2_SSD1305_128X32_ADAFRUIT_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

SoftwareSerial mySoftwareSerial(12, 13);
DFRobotDFPlayerMini myDFPlayer;

const int buttonPin = 7;
int clickCount = 0;

#define COL_OFFSET -2

// -------------------------------------------------------
// 로고 비트맵 128x32 (PROGMEM)
// -------------------------------------------------------
static const uint8_t PROGMEM logo_bmp[] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE4, 0x23, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x82, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x83, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x01, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xC1, 0x87, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xE1, 0x87, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x61, 0x86, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x01, 0x85, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x03, 0xC7, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x03, 0xC7, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x25, 0xA2, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF2, 0x6F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xCC, 0x33, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

// -------------------------------------------------------
// PROGMEM 대사 — 전부 4줄 고정
// -------------------------------------------------------
const char atk0[] PROGMEM = "When hacking\nthrough the ribs\nwith a hatchet,\nlike this...";
const char atk1[] PROGMEM = "When penetrating\nthe lungs\nwith a stiletto,\nlike this...";
const char atk2[] PROGMEM = "When cleaving\nthrough the shoulder\nand the skull with\na bastard sword...";
const char atk3[] PROGMEM = "When punching\n10 or more holes\nin the torso\nwith a rapier...";
const char atk4[] PROGMEM = "When caving in\nthe back of the\nskull with\na hammer...";
const char atk5[] PROGMEM = "When rending\nthe body\nwith a\ngreatsword...";
const char atk6[] PROGMEM = "When boring\na 20-inch hole\nthrough flesh\nwith a lance...";
const char atk7[] PROGMEM = "When ripping the\nflesh to ten\nthousand strips\nwith a whip...";
const char atk8[] PROGMEM = "When lacerating\nthrough space itself\nwith a scythe, like\na certain someone...";

const char* const furiosoAttacks[] PROGMEM = {
  atk0, atk1, atk2, atk3, atk4, atk5, atk6, atk7, atk8
};

char atkBuf[80];

void loadAttack(int index) {
  const char* ptr = (const char*)pgm_read_word(&furiosoAttacks[index]);
  strncpy_P(atkBuf, ptr, sizeof(atkBuf) - 1);
  atkBuf[sizeof(atkBuf) - 1] = '\0';
}

// -------------------------------------------------------
// [함수 1] 랜덤 8글자 생성
// -------------------------------------------------------
void generateGenuinelyRandomTarget(char* buffer) {
  for (int i = 0; i < 8; i++) {
    buffer[i] = (char)random(33, 127);
  }
  buffer[8] = '\0';
}

// -------------------------------------------------------
// [함수 2] 해독 연출
// -------------------------------------------------------
void runDecryptionEffect(const char* targetText) {
  char currentDisplay[9];
  for (int i = 0; i < 8; i++) currentDisplay[i] = '*';
  currentDisplay[8] = '\0';

  display.setFont(u8g2_font_profont22_tf);
  const int curX = (128 - 8 * 13) / 2 - COL_OFFSET;
  const int curY = 24;

  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 5; j++) {
      display.clearBuffer();
      for (int k = i; k < 8; k++) {
        currentDisplay[k] = (char)random(33, 126);
      }
      display.drawStr(curX, curY, currentDisplay);
      display.sendBuffer();
      delay(30);
    }
    currentDisplay[i] = (i < (int)strlen(targetText)) ? targetText[i] : ' ';
  }

  display.clearBuffer();
  display.drawStr(curX, curY, currentDisplay);
  display.sendBuffer();
}

// -------------------------------------------------------
// [함수 3] 4줄 고정 가운데 정렬 출력
// -------------------------------------------------------
void printCenteredMultiLine(const char* text) {
  const int SW = 128, SH = 32;
  const int lineH = 7;
  const int charW = 4;
  const int lineCount = 4;

  display.setFont(u8g2_font_4x6_tf);
  const int startY = (SH - lineCount * lineH) / 2 + (lineH - 1);

  display.clearBuffer();

  char buf[80];
  strncpy(buf, text, sizeof(buf) - 1);
  buf[sizeof(buf) - 1] = '\0';

  char* line = strtok(buf, "\n");
  int currentY = startY;

  while (line != NULL) {
    int tw = strlen(line) * charW;
    int currentX = (SW - tw) / 2 - COL_OFFSET;
    if (currentX < 0) currentX = 0;
    display.drawStr(currentX, currentY, line);
    currentY += lineH;
    line = strtok(NULL, "\n");
  }

  display.sendBuffer();
}

// -------------------------------------------------------
// setup / loop
// -------------------------------------------------------
void setup() {
  Serial.begin(115200);
  mySoftwareSerial.begin(9600);
  pinMode(buttonPin, INPUT_PULLUP);

  randomSeed(analogRead(A0) ^ analogRead(A1) ^ millis());

  display.begin();
  display.setDrawColor(1);

  // 로고 3초 표시
  display.clearBuffer();
  display.drawXBMP(0, 0, 128, 32, logo_bmp);
  display.sendBuffer();
  delay(3000);

  // MP3 초기화
  delay(2000);
  myDFPlayer.begin(mySoftwareSerial);
  myDFPlayer.volume(20);
  delay(100);
  myDFPlayer.playFolder(1, 2);

  // ******** 대기 화면
  display.setFont(u8g2_font_profont22_tf);
  display.clearBuffer();
  display.drawStr((128 - 8 * 13) / 2 - COL_OFFSET, 24, "********");
  display.sendBuffer();
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {

    // 1턴
    if (clickCount == 0) {
      myDFPlayer.playFolder(1, 1);
      delay(100);
      char randomTarget[9];
      generateGenuinelyRandomTarget(randomTarget);
      runDecryptionEffect(randomTarget);
    }
    else if (clickCount == 1) {
      myDFPlayer.playFolder(2, 1);
      loadAttack(random(0, 9));
      printCenteredMultiLine(atkBuf);
    }
    else if (clickCount == 2) {
      myDFPlayer.playFolder(1, 1);
      runDecryptionEffect("_CLEAR._");
      delay(100);
      myDFPlayer.playFolder(2, 10);
    }

    // 2턴
    else if (clickCount == 3) {
      myDFPlayer.playFolder(1, 1);
      char randomTarget[9];
      generateGenuinelyRandomTarget(randomTarget);
      runDecryptionEffect(randomTarget);
    }
    else if (clickCount == 4) {
      myDFPlayer.playFolder(2, 2);
      loadAttack(random(0, 9));
      printCenteredMultiLine(atkBuf);
    }
    else if (clickCount == 5) {
      myDFPlayer.playFolder(2, 3);
      loadAttack(random(0, 9));
      printCenteredMultiLine(atkBuf);
    }
    else if (clickCount == 6) {
      myDFPlayer.playFolder(1, 1);
      runDecryptionEffect("_CLEAR._");
      delay(100);
      myDFPlayer.playFolder(2, 11);
    }

    // 3턴
    else if (clickCount == 7) {
      myDFPlayer.playFolder(1, 1);
      char randomTarget[9];
      generateGenuinelyRandomTarget(randomTarget);
      runDecryptionEffect(randomTarget);
    }
    else if (clickCount == 8) {
      myDFPlayer.playFolder(2, 4);
      loadAttack(random(0, 9)); printCenteredMultiLine(atkBuf);
      delay(2000);
      myDFPlayer.playFolder(2, 5);
      loadAttack(random(0, 9)); printCenteredMultiLine(atkBuf);
      delay(2000);
      myDFPlayer.playFolder(2, 6);
      loadAttack(random(0, 9)); printCenteredMultiLine(atkBuf);
    }
    else if (clickCount == 9) {
      myDFPlayer.playFolder(2, 7);
      loadAttack(random(0, 9)); printCenteredMultiLine(atkBuf);
      delay(3000);
      myDFPlayer.playFolder(2, 8);
      loadAttack(random(0, 9)); printCenteredMultiLine(atkBuf);
      delay(3000);
      myDFPlayer.playFolder(2, 9);
      loadAttack(random(0, 9)); printCenteredMultiLine(atkBuf);
    }
    else if (clickCount == 10) {
      myDFPlayer.playFolder(1, 1);
      runDecryptionEffect("_CLEAR._");
      delay(100);
      myDFPlayer.playFolder(2, 12);
    }

    // 4턴
    else if (clickCount == 11) {
      myDFPlayer.playFolder(1, 1);
      char randomTarget[9];
      generateGenuinelyRandomTarget(randomTarget);
      runDecryptionEffect(randomTarget);
      delay(100);
      myDFPlayer.playFolder(2, 13);
    }
    else if (clickCount == 12) {
      myDFPlayer.playFolder(2, 15);
      delay(7000); // 15번 재생 대기 (5~6초)

      myDFPlayer.playFolder(2, 14);
      for (int i = 0; i < 9; i++) {
        loadAttack(i);
        printCenteredMultiLine(atkBuf);
        delay(1000);
      }
    }
    else if (clickCount == 13) {
      myDFPlayer.playFolder(1, 2);
      runDecryptionEffect("********");
    }

    clickCount = (clickCount + 1) % 14;

    while (digitalRead(buttonPin) == LOW);
    delay(50);
  }
}
