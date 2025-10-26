/*
  Title: LED Mode Control using Two Buttons and OLED
  Name: Abdullah Tahir
  Registration No: 2023-ntu-cs-1004
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Pin Configuration
#define LED1 19
#define LED2 18
#define BUTTON_MODE 32
#define BUTTON_RESET 12

int mode = 0;
bool prevButtonState = HIGH;

void showMode(const char* text) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.print("Mode: ");
  display.print(text);
  display.display();
}

void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(BUTTON_MODE, INPUT_PULLUP);
  pinMode(BUTTON_RESET, INPUT_PULLUP);

  Wire.begin(2, 15); // SDA=2, SCL=15
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  showMode("Both OFF");
}

void loop() {
  bool modePressed = digitalRead(BUTTON_MODE);
  bool resetPressed = digitalRead(BUTTON_RESET);

  // Button1: Cycle modes
  if (prevButtonState == HIGH && modePressed == LOW) {
    mode = (mode + 1) % 4;
    switch (mode) {
      case 0: showMode("Both OFF"); break;
      case 1: showMode("Alternate Blink"); break;
      case 2: showMode("Both ON"); break;
      case 3: showMode("PWM Fade"); break;
    }
    delay(250); // Debounce
  }
  prevButtonState = modePressed;

  // Button2: Reset
  if (resetPressed == LOW) {
    mode = 0;
    showMode("Reset → Both OFF");
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    delay(300);
  }

  // Handle modes
  switch (mode) {
    case 0:
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
      break;

    case 1:
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, LOW);
      delay(300);
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, HIGH);
      delay(300);
      break;

    case 2:
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, HIGH);
      break;

    case 3:
      for (int i = 0; i <= 255; i++) {
        analogWrite(LED1, i);
        analogWrite(LED2, 255 - i);
        delay(5);
      }
      for (int i = 255; i >= 0; i--) {
        analogWrite(LED1, i);
        analogWrite(LED2, 255 - i);
        delay(5);
      }
      break;
  }
}
