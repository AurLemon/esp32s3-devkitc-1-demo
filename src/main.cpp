#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

namespace {
  constexpr uint8_t kI2cSdaPin = 4;
  constexpr uint8_t kI2cSclPin = 5;
  constexpr uint8_t kOledAddress = 0x3C;
  constexpr uint8_t kBuzzerPin = 6;
  constexpr uint32_t kBeepIntervalMs = 2000;
  constexpr uint32_t kBeepDurationMs = 300;

  U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

  void showHelloLemon() {
    display.clearBuffer();
    display.setFont(u8g2_font_ncenB14_tr);
    display.drawStr(18, 28, "Hello");
    display.drawStr(18, 52, "Lemon");
    display.sendBuffer();
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("Booting OLED demo");

  Serial.println("Step 1/6: Beep buzzer once");
  pinMode(kBuzzerPin, OUTPUT);
  digitalWrite(kBuzzerPin, LOW);
  digitalWrite(kBuzzerPin, HIGH);
  delay(120);
  digitalWrite(kBuzzerPin, LOW);
  Serial.println("Buzzer beep done");

  Serial.println("Step 2/6: Initialize I2C bus");

  Wire.begin(kI2cSdaPin, kI2cSclPin);
  Wire.setClock(100000);
  Serial.print("I2C ready, SDA=");
  Serial.print(kI2cSdaPin);
  Serial.print(", SCL=");
  Serial.print(kI2cSclPin);
  Serial.println(", CLK=100kHz");

  Serial.println("Step 3/6: Configure OLED I2C address");
  display.setI2CAddress(kOledAddress << 1);
  Serial.print("OLED address set to 0x");
  Serial.println(kOledAddress, HEX);

  Serial.println("Step 4/6: Call display.begin()");
  if (!display.begin()) {
    Serial.println("display.begin() failed");
    while (true) {
      delay(1000);
    }
  }
  Serial.println("display.begin() success");

  Serial.println("Step 5/6: Apply display settings");
  display.setPowerSave(0);
  display.setContrast(255);
  delay(100);

  Serial.println("Step 6/6: Draw text");
  showHelloLemon();

  Serial.println("Render done: Hello Lemon");
}

void loop() {
  static uint32_t lastBeepMs = 0;
  const uint32_t now = millis();
  if (now - lastBeepMs >= kBeepIntervalMs) {
    lastBeepMs = now;
    Serial.println("Buzzer tick");
    digitalWrite(kBuzzerPin, HIGH);
    delay(kBeepDurationMs);
    digitalWrite(kBuzzerPin, LOW);
    Serial.println("Buzzer off");
  }
  delay(10);
}
