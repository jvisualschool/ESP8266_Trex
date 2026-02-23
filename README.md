# 🦖 ESP8266 T-Rex Runner Game

ESP8266과 SH1106 OLED 디스플레이를 이용한 고전적인 크롬 공룡 게임(T-Rex Runner) 구현 프로젝트입니다. 하드웨어 버튼을 이용한 점프 컨트롤과 점수 시스템, 난이도 조절 기능이 포함되어 있습니다.

## 📸 프로젝트 스크린샷

<div align="center">
  <img src="screenshot1.png" width="30%" alt="Main Menu">
  <img src="screenshot2.png" width="30%" alt="Gameplay">
  <img src="screenshot3.png" width="30%" alt="Game Over">
</div>

---

## 🛠 하드웨어 구성

### 필요 부품
- **Controller**: ESP8266 (NodeMCU 또는 Wemos D1 Mini)
- **Display**: SH1106 I2C OLED (128x64)
- **Button**: 택트 스위치
- 기타: 점퍼 와이어, 브레드보드

### 핀 연결 (Pin Map)

| Module | ESP8266 Pin | GPIO | 비고 |
| :--- | :--- | :--- | :--- |
| **OLED SDA** | D5 | GPIO 14 | I2C 데이터 |
| **OLED SCL** | D6 | GPIO 12 | I2C 클럭 |
| **Button** | D3 | GPIO 0 | 내부 풀업 사용 |
| **LED** | 내장 LED | GPIO 2 | 점프/게임오버 피드백 |

---

## 💻 소프트웨어 설정

### 필수 라이브러리
Arduino IDE 라이브러리 관리자에서 다음 라이브러리를 설치해야 합니다:
- **ESP8266 and ESP32 OLED driver for SSD1306 displays** (by ThingPulse)
  - `SH1106Wire.h`를 사용합니다.

### 설치 및 빌드
1. 이 저장소를 클론하거나 다운로드합니다.
2. `ESP8266_Trex.ino` 파일을 Arduino IDE로 엽니다.
3. 보드 설정을 `NodeMCU 1.0 (ESP-12E Module)` 등으로 선택합니다.
4. 업로드 버튼을 눌러 ESP8266에 코드를 올립니다.

---

## 🕹 게임 기능 및 특징

- **클래식 메커니즘**: 장애물(선인장) 피하기, 점수 획득.
- **난이도 상승**: 점수가 올라갈수록 `gameSpeed`가 점진적으로 빨라집니다.
- **애니메이션**: 공룡의 달리기 모션과 배경 구름 이동 효과.
- **시뮬레이터 제공**: `index.html`을 통해 브라우저에서 게임 로직을 미리 테스트해 볼 수 있습니다.
- **이미지 변환 도구**: `convert.py`를 사용하여 사용자 정의 비트맵 이미지를 `images.h` 형식으로 변환할 수 있습니다.

---

## 📂 파일 구조

- `ESP8266_Trex.ino`: 메인 게임 로직 및 하드웨어 제어 코드.
- `images.h`: 게임에 사용되는 모든 비트맵 데이터 (공룡, 선인장, 구름).
- `index.html`: 웹 브라우저용 게임 에뮬레이터.
- `convert.py`: 이미지를 C언어 헤더 배열로 변환하는 Python 스크립트.

---

## 🤝 기여하기
이슈 제보나 기능 개선 제안(PR)은 언제나 환영합니다!

## 📜 라이선스
MIT License
