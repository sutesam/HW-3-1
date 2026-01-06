// 定義腳位
const int buttonPin = 2;
const int blueLed = 9;
const int greenLed = 10;

// 變數設定
int mode = 0;              // 目前的模式 (0, 1, 2, 3)
bool lastButtonState = HIGH; // 上一次按鈕的狀態

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); // 使用內建上拉電阻
  pinMode(blueLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
}

void loop() {
  // 讀取按鈕狀態
  int reading = digitalRead(buttonPin);

  // 偵測按鈕「按下」的那一刻 (從 HIGH 變 LOW)
  if (reading == LOW && lastButtonState == HIGH) {
    delay(50); // 簡易防彈跳
    mode++;
    if (mode > 3) mode = 0; // 超過三下就回到模式 0 (關燈)
    
    // 如果切換到模式 1，先執行一次漸變
    if (mode == 1) {
      fadeOutBlue();
    }
  }
  lastButtonState = reading;

  // 根據模式執行對應動作
  switch (mode) {
    case 0: // 模式 0：熄燈
      digitalWrite(blueLed, HIGH);
      digitalWrite(greenLed, HIGH);
      break;

    case 1: // 模式 1：按一下後已完成漸變，保持熄燈或等待下次觸發
      digitalWrite(blueLed, LOW);
      break;

    case 2: // 模式 2：藍光閃爍
      digitalWrite(blueLed, HIGH);
      delay(200);
      digitalWrite(blueLed, LOW);
      delay(200);
      break;

    case 3: // 模式 3：藍光與綠光交替閃爍
      digitalWrite(blueLed, HIGH);
      digitalWrite(greenLed, LOW);
      delay(200);
      digitalWrite(blueLed, LOW);
      delay(200);
      digitalWrite(greenLed, HIGH);
      delay(200);
      digitalWrite(greenLed, LOW);
      delay(200);
      break;
  }
}

// 藍光漸變熄滅的副程式
void fadeOutBlue() {
  for (int brightness = 255; brightness >= 0; brightness--) {
    analogWrite(blueLed, brightness);
    delay(5); // 調整此數值可改變漸變速度
  }
}