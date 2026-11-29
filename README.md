# 아두이노 랜덤 코드 디스플레이 (PPi-PPi-Of-Magic)

미디어 콘텐츠에서 영감을 받아 제작한 인터랙티브 프롭 디바이스입니다.  
버튼을 누르면 OLED 화면에 랜덤 코드 애니메이션이 출력되고, DFPlayer Mini를 통해 음성이 재생됩니다.

---

## 📦 부품 목록

| 부품 | 모델 / 사양 |
|------|------------|
| MCU | Arduino Nano |
| 디스플레이 | 2.23" OLED SSD1305 128×32 (I2C) |
| 오디오 모듈 | DFPlayer Mini |
| 스피커 | 소형 스피커 (3Ω ~ 8Ω) |
| 입력 | 택트 스위치 |
| 저장 | MicroSD 카드 |

---

## 🔌 핀 연결

### OLED (SSD1305) ↔ Arduino Nano

| OLED 핀 | Arduino Nano 핀 |
|---------|----------------|
| SDA | A4 |
| SCL | A5 |
| VCC | 5V |
| GND | GND |

### DFPlayer Mini ↔ Arduino Nano

| DFPlayer 핀 | Arduino Nano 핀 |
|------------|----------------|
| RX | D12 (SoftwareSerial TX) |
| TX | D13 (SoftwareSerial RX) |
| VCC | 5V |
| GND | GND |
| SPK+ / SPK- | 스피커 |

### 스위치 ↔ Arduino Nano

| 스위치 | Arduino Nano 핀 |
|--------|----------------|
| 한쪽 단자 | D7 (INPUT_PULLUP) |
| 반대쪽 단자 | GND |

---

## 📚 사용 라이브러리

| 라이브러리 | 용도 |
|-----------|------|
| `U8g2lib` | OLED SSD1305 디스플레이 제어 |
| `SoftwareSerial` | DFPlayer Mini 시리얼 통신 |
| `DFRobotDFPlayerMini` | MP3 모듈 제어 |
| `Wire` | I2C 통신 |

> Arduino IDE 라이브러리 매니저에서 설치 가능합니다.

---

## 🗂️ MicroSD 폴더 구조

```
SD:/
├── 01/
│   ├── 001.mp3   ← 코드 표시 애니메이션 효과음
│   └── 002.mp3   ← 시작 시 1회 재생 오디오
└── 02/
    ├── 001.mp3   ← 시퀀스 보이스 1
    ├── 002.mp3   ← 시퀀스 보이스 2
    ├── ...
    └── 015.mp3   ← 시퀀스 보이스 15
```

> DFPlayer Mini는 폴더명을 2자리 숫자(`01`, `02`)로, 파일명을 3자리 숫자(`001.mp3`)로 저장해야 합니다.

---

## ⚙️ 동작 흐름

1. **전원 ON** — 로고 비트맵 3초 표시 후 MP3 초기화
2. **대기 화면** — `********` 8글자 표시, BGM 재생
3. **버튼 누를 때마다** — `clickCount % 14` 기준으로 14단계 시퀀스 순환
   - 랜덤 코드 애니메이션: 8글자가 무작위 ASCII 문자로 깜빡이다 한 글자씩 확정
   - PROGMEM에 저장된 9종 문자열 중 무작위 선택 출력
   - 시퀀스 완료 후 자동으로 처음부터 반복

---

## 🗃️ 파일 구성

```
PPi-PPi-Of-Magic/
├── PiPi_Of_Magic.ino    ← 메인 소스코드
├── circuit.png          ← 회로도
└── README.md
```

---

## 🔧 빌드 환경

- Arduino IDE 1.8.x 이상 / Arduino IDE 2.x
- 보드: Arduino Nano (ATmega328P)

---

## 📝 개선 예정

- 배터리 연결 및 전원 스위치 추가
- 고해상도 OLED 모듈로 교체
