# 아두이노 랜덤 코드 디스플레이 (PPi-PPi-Of-Magic)

미디어 콘텐츠 속에 나오는 장치를 **실물로 재현**한 인터랙티브 프롭 디바이스입니다.
버튼을 누를 때마다 OLED에 8자리 랜덤 코드가 한 글자씩 확정되는 연출이 나오고, DFPlayer Mini로 음성이 재생됩니다.
버튼 1개로 **14단계 시퀀스**가 순환합니다.

## 🎯 재현 대상

| 원작 속 장치 | 직접 제작한 장치 |
|:---:|:---:|
| <img src="media/original_device.png" width="200" alt="원작 속 장치"> | <img src="media/hardware.jpg" width="420" alt="제작 완료 보드"> |

왼쪽은 원작 속 장치, 오른쪽은 이를 Arduino Nano 한 보드로 만든 결과입니다.

---

## 🎬 시연 영상

| 영상 | 설명 |
|------|------|
| [제작물 동작 영상](media/demo_device.mp4) | 직접 만든 장치가 동작하는 모습 (97초) |
| [게임 속 연출 영상](media/demo_ingame.mp4) | 영감을 받은 게임 속 연출 (2초) |

> 영상 링크를 누르면 GitHub 화면에서 바로 재생됩니다.

---

## 📄 포스터

[`poster_A0.pdf`](poster_A0.pdf) — A0(84.1 × 118.9cm) 학술 포스터. 1쪽은 밝은 버전, 2쪽은 어두운 버전입니다.

---

## 📦 부품 목록

| 부품 | 모델 / 사양 |
|------|------------|
| MCU | Arduino Nano |
| 디스플레이 | 2.23" OLED SSD1305 128×32 (I²C) |
| 오디오 모듈 | DFPlayer Mini |
| 스피커 | 소형 스피커 (3Ω ~ 8Ω) |
| 입력 | 택트 스위치 |
| 저장 | MicroSD 카드 |

---

## 🧭 시스템 구조

```mermaid
flowchart LR
  SW["택트 스위치"] -- "D7" --> NANO["Arduino Nano"]
  NANO -- "I²C (A4 · A5)" --> OLED["OLED SSD1305"]
  NANO -- "UART (D12 · D13)" --> DFP["DFPlayer Mini"]
  SD[("MicroSD")] --> DFP
  DFP -- "SPK+ / SPK−" --> SPK["스피커"]
```

전원은 Arduino Nano의 5V / GND에서 OLED, DFPlayer Mini, 스위치로 공통 공급합니다.

---

## 🔌 핀 연결

### OLED (SSD1305) ↔ Arduino Nano

| OLED 핀 | Arduino Nano 핀 |
|---------|----------------|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

### DFPlayer Mini ↔ Arduino Nano

소스에서 `SoftwareSerial mySoftwareSerial(12, 13);` 으로 선언했으므로 **D12 = 수신(RX), D13 = 송신(TX)** 입니다.

| Arduino Nano 핀 | 역할 | 연결 대상 |
|----------------|------|----------|
| D12 | SoftwareSerial RX | DFPlayer **TX** |
| D13 | SoftwareSerial TX | DFPlayer **RX** |
| 5V | 전원 | DFPlayer VCC |
| GND | 접지 | DFPlayer GND |

DFPlayer의 `SPK+ / SPK−` 는 스피커에 연결합니다.

### 택트 스위치 ↔ Arduino Nano

| 스위치 | Arduino Nano 핀 |
|--------|----------------|
| 한쪽 단자 | D7 (`INPUT_PULLUP`) |
| 반대쪽 단자 | GND |

---

## 📚 사용 라이브러리

| 라이브러리 | 용도 |
|-----------|------|
| `U8g2lib` | OLED SSD1305 제어, 폰트 렌더링 |
| `DFRobotDFPlayerMini` | MP3 재생, 폴더/파일 번호 지정 |
| `SoftwareSerial` | D12/D13 ↔ DFPlayer UART 통신 |
| `Wire` | I²C 통신 |

Arduino IDE의 **라이브러리 매니저**에서 `U8g2` 와 `DFRobotDFPlayerMini` 를 검색해 설치합니다.
(`SoftwareSerial`, `Wire` 는 기본 포함)

---

## 🗂️ MicroSD 폴더 구조

```
SD:/
├── 01/
│   ├── 001.mp3   ← 코드 애니메이션 효과음
│   └── 002.mp3   ← 시작 시 / 시퀀스 종료 시 재생
└── 02/
    ├── 001.mp3 ~ 009.mp3   ← 대사 음성
    ├── 010.mp3 ~ 013.mp3   ← 완료(_CLEAR._) · 4턴 시작 음성
    ├── 014.mp3             ← 4턴 마지막 순환용 음성
    └── 015.mp3             ← 4턴 마지막 순환 직전 음성 (약 5~6초)
```

- DFPlayer Mini는 폴더를 **2자리 숫자**(`01`, `02`), 파일을 **3자리 숫자**(`001.mp3`)로 저장해야 합니다.
- SD카드는 FAT32로 포맷하는 것을 권장합니다.

---

## ⚙️ 동작 흐름

1. **전원 ON** — 로고 비트맵 3초 표시 → DFPlayer 초기화(볼륨 20) → `01/002` 재생
2. **대기 화면** — `********` 8글자 표시
3. **버튼을 누를 때마다** — `clickCount` 가 0 → 13 으로 증가하며 14단계 순환 후 처음으로 복귀 (`clickCount = (clickCount + 1) % 14`)

### 14단계 시퀀스

| 클릭 | 턴 | 화면 동작 | 재생 음성 |
|:---:|:---:|----------|----------|
| 0 | 1턴 | 랜덤 8자 코드 애니메이션 | `01/001` |
| 1 | 1턴 | 랜덤 대사 1개 (4줄 가운데 정렬) | `02/001` |
| 2 | 1턴 | `_CLEAR._` 애니메이션 | `01/001` → `02/010` |
| 3 | 2턴 | 랜덤 8자 코드 애니메이션 | `01/001` |
| 4 | 2턴 | 랜덤 대사 1개 | `02/002` |
| 5 | 2턴 | 랜덤 대사 1개 | `02/003` |
| 6 | 2턴 | `_CLEAR._` 애니메이션 | `01/001` → `02/011` |
| 7 | 3턴 | 랜덤 8자 코드 애니메이션 | `01/001` |
| 8 | 3턴 | 랜덤 대사 3개 연속 (2초 간격) | `02/004` → `005` → `006` |
| 9 | 3턴 | 랜덤 대사 3개 연속 (3초 간격) | `02/007` → `008` → `009` |
| 10 | 3턴 | `_CLEAR._` 애니메이션 | `01/001` → `02/012` |
| 11 | 4턴 | 랜덤 8자 코드 애니메이션 | `01/001` → `02/013` |
| 12 | 4턴 | 대사 9종 전체를 1초 간격으로 순환 | `02/015` (7초 대기) → `02/014` |
| 13 | 4턴 | `********` 로 초기화 | `01/002` |

---

## 🧩 코드 구성

| 함수 | 역할 |
|------|------|
| `generateGenuinelyRandomTarget()` | ASCII 33 ~ 126 범위의 랜덤 8글자 생성 |
| `runDecryptionEffect(text)` | 8글자가 무작위로 깜빡이다 한 글자씩 확정되는 연출 (글자당 5프레임, 프레임당 30ms) |
| `printCenteredMultiLine(text)` | 4줄 대사를 OLED 가운데 정렬로 출력 |
| `loadAttack(index)` | PROGMEM에 저장된 대사 9종 중 하나를 RAM 버퍼로 읽기 |

- **PROGMEM 사용**: 로고 비트맵(128×32)과 대사 9종을 Flash에 저장해 SRAM 사용량을 줄였습니다.
- **`COL_OFFSET`**: OLED 가로 정렬을 보정하는 값입니다 (현재 `-2`). 화면이 한쪽으로 치우치면 이 값을 조정합니다.
- **랜덤 시드**: `analogRead(A0) ^ analogRead(A1) ^ millis()` 로 부팅마다 다른 결과가 나오게 했습니다.
- **버튼 처리**: `INPUT_PULLUP` 사용, 버튼에서 손을 뗄 때까지 대기 후 50ms 지연으로 중복 입력을 막습니다.

---

## 🔧 빌드 및 업로드

1. Arduino IDE 1.8.x 이상 또는 2.x 설치
2. 라이브러리 설치: `U8g2`, `DFRobotDFPlayerMini`
3. 보드: **Arduino Nano**, 프로세서: **ATmega328P** (클론 보드는 *Old Bootloader* 선택이 필요할 수 있음)
4. `PiPi_Of_Magic.ino` 를 열어 업로드
5. MicroSD 카드에 위의 폴더 구조로 MP3 파일을 넣고 DFPlayer에 삽입

---

## 🗃️ 파일 구성

```
PPi-PPi-Of-Magic/
├── README.md
├── PiPi_Of_Magic.ino     ← 메인 소스코드
├── poster_A0.pdf         ← 학술 포스터 (밝은 버전 / 어두운 버전)
└── media/
    ├── original_device.png ← 원작 속 장치 이미지
    ├── hardware.jpg      ← 제작 완료 사진
    ├── demo_device.mp4   ← 제작물 동작 영상
    └── demo_ingame.mp4   ← 게임 속 연출 영상
```

---

## 📝 개선 예정

- 리튬 배터리 + 충전 모듈로 무선 독립 구동
- 전원 스위치 추가
- 고해상도 OLED 모듈로 교체
