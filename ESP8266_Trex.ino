#include <Wire.h>
#include "SH1106Wire.h"
#include "images.h"

#define MAIN_MENU_SCREEN 0
#define GAMEPLAY_SCREEN 1
#define GAMEOVER_SCREEN 2

#define DINO_WIDTH 18
#define DINO_HEIGHT 21
#define CACTUS_WIDTH 18
#define CACTUS_HEIGHT 21

// OLED 설정 (SDA=GPIO14, SCL=GPIO12)
SH1106Wire display(0x3c, 14, 12);

int gameState = MAIN_MENU_SCREEN;

// 버튼 설정: GPIO0 (D3)
const int buttonPin = 0; 
int buttonState = HIGH;

// 게임 변수 (wolfram-spec 참고)
float dinoY = 39.0;
float dinoVelocity = 0;
float gravity = 0.65;   // 점프감 개선을 위해 미세 조정
float jumpForce = -7.7; // 높이 약 20% 상향 조정 (-7.0 -> -7.7)
bool isJumping = false;

float cactusX[2];
int score = 0;
float gameSpeed = 3.2;

// 구름 변수
float cloudX = 128;
float cloudY = 10;

void setup() {
  display.init();
  display.flipScreenVertically();
  
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(2, OUTPUT); // 내장 LED
  analogWrite(2, 1023);

  resetGame();
  Serial.begin(115200);
}

void resetGame() {
  score = 0;
  dinoY = 39;
  dinoVelocity = 0;
  isJumping = false;
  gameSpeed = 3.5;
  cactusX[0] = 130;
  cactusX[1] = 130 + 120; // 초기 간격 넉넉하게
  cloudX = 128;
}

void loop() {
  display.clear();
  buttonState = digitalRead(buttonPin);

  if (gameState == MAIN_MENU_SCREEN) {
    showMainMenuScreen();
  } else if (gameState == GAMEPLAY_SCREEN) {
    showGamePlayScreen();
  } else if (gameState == GAMEOVER_SCREEN) {
    showGameOverScreen();
  }

  display.display();
  delay(15); // 약 66fps
}

void showMainMenuScreen() {
  display.setTextAlignment(TEXT_ALIGN_CENTER);
  display.setFont(ArialMT_Plain_16);
  display.drawString(64, 5, "DINO RUN"); // 타이틀을 약간 위로
  
  // 가만히 있는 모습 (y=28에서 시작, 높이 21 -> y=49에서 끝남)
  display.drawXbm(20, 28, DINO_WIDTH, DINO_HEIGHT, dino_still);
  
  display.setFont(ArialMT_Plain_10);
  display.drawString(64, 52, "Press to Start"); // 공룡 끝(49) + 3px = 52

  // SH1106 오프셋 마스크
  display.setColor(BLACK);
  display.fillRect(0, 0, 6, 64);
  display.setColor(WHITE);

  if (buttonState == LOW) {
    resetGame();
    gameState = GAMEPLAY_SCREEN;
    delay(200);
  }
}

void showGamePlayScreen() {
  // 1. 구름
  cloudX -= 0.4;
  if (cloudX < -32) cloudX = 130;
  display.drawXbm((int)cloudX, cloudY, 32, 14, cloud);

  // 2. 땅
  display.drawHorizontalLine(0, 60, 128);

  // 3. 점프 물리
  if (buttonState == LOW && !isJumping) {
    dinoVelocity = jumpForce;
    isJumping = true;
    analogWrite(2, 500);
  } else {
    analogWrite(2, 1023);
  }

  dinoY += dinoVelocity;
  dinoVelocity += gravity;

  // 천장 제한 완화 (머리만 밖으로 나갈 수 있도록 -10으로 조정)
  if (dinoY < -10) {
    dinoY = -10;
    dinoVelocity = 0;
  }

  if (dinoY >= 39) { // 바닥 착지
    dinoY = 39;
    dinoVelocity = 0;
    isJumping = false;
  }

  // 4. 애니메이션 (다리 교차)
  const uint8_t* currentDino;
  if (isJumping) {
    currentDino = dino_still;
  } else {
    currentDino = (millis() / 80 % 2 == 0) ? dino_run1 : dino_run2;
  }
  display.drawXbm(15, (int)dinoY, DINO_WIDTH, DINO_HEIGHT, currentDino);

  // 5. 선인장
  for (int i = 0; i < 2; i++) {
    cactusX[i] -= gameSpeed;
    if (cactusX[i] < -20) {
      cactusX[i] = 130 + random(60, 150); // 재생성 간격 늘림
      score++;
      if (gameSpeed < 12) gameSpeed += 0.12; // 속도 증가량 강화
    }
    display.drawXbm((int)cactusX[i], 39, CACTUS_WIDTH, CACTUS_HEIGHT, cactus);

    // 충돌 판정 (조금 더 정확하게)
    if (cactusX[i] > 10 && cactusX[i] < 15 + DINO_WIDTH - 6) {
      if (dinoY + DINO_HEIGHT - 6 > 40) {
        gameOver();
      }
    }
  }

  // 6. 점수
  display.setFont(ArialMT_Plain_10);
  display.setTextAlignment(TEXT_ALIGN_RIGHT);
  display.drawString(120, 0, "HI " + String(score));

  // SH1106 오프셋 마스크
  display.setColor(BLACK);
  display.fillRect(0, 0, 6, 64);
  display.setColor(WHITE);
}




void showGameOverScreen() {
  display.setTextAlignment(TEXT_ALIGN_CENTER);
  display.setFont(ArialMT_Plain_16);
  display.drawString(64, 15, "GAME OVER");
  
  display.setFont(ArialMT_Plain_24);
  display.drawString(64, 30, String(score));

  display.setFont(ArialMT_Plain_10);
  display.drawString(64, 52, "Press to Restart");

  if (buttonState == LOW) {
    resetGame();
    gameState = GAMEPLAY_SCREEN;
    delay(200);
  }
}

void gameOver() {
  gameState = GAMEOVER_SCREEN;
  // 죽었을 때 LED 효과
  for(int i=0; i<3; i++) {
    digitalWrite(2, LOW); delay(50);
    digitalWrite(2, HIGH); delay(50);
  }
}
