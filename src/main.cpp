#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define TRIG_PIN 25
#define ECHO_PIN 26
#define BUTTON_PIN 4
#define OLED_SDA 21
#define OLED_SCL 22

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

float readings[10];
int count = 0;

float measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) {
    return -1;
  }
  return duration * 0.034 / 2.0;
}

void calculateStats(float &minVal, float &maxVal, float &avgVal) {
  if (count == 0) {
    minVal = maxVal = avgVal = 0;
    return;
  }
  
  minVal = readings[0];
  maxVal = readings[0];
  float sum = 0;
  
  for (int i = 0; i < count; i++) {
    if (readings[i] < minVal) minVal = readings[i];
    if (readings[i] > maxVal) maxVal = readings[i];
    sum += readings[i];
  }
  avgVal = sum / count;
}

void setup() {
  Serial.begin(115200);
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  Wire.begin(OLED_SDA, OLED_SCL);
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED failed");
    while (1);
  }
  
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  float distance = measureDistance();
  
  // Save reading when button pressed
  if (digitalRead(BUTTON_PIN) == LOW) {
    if (count < 10) {
      readings[count++] = distance;
    } else {
      // Shift old readings left
      for (int i = 0; i < 9; i++) {
        readings[i] = readings[i + 1];
      }
      readings[9] = distance;
    }
    
    Serial.print("Captured: ");
    Serial.print(distance);
    Serial.println(" cm");
    
    while (digitalRead(BUTTON_PIN) == LOW);
    delay(300); // debounce
  }
  
  float minVal, maxVal, avgVal;
  calculateStats(minVal, maxVal, avgVal);
  
  // OLED Display
  display.clearDisplay();
  display.setTextSize(1);
  
  display.setCursor(0, 0);
  display.print("Current: ");
  display.print(distance, 1);
  display.println(" cm");
  
  display.setCursor(0, 16);
  display.print("MIN: ");
  display.print(minVal, 1);
  
  display.setCursor(0, 28);
  display.print("MAX: ");
  display.print(maxVal, 1);
  
  display.setCursor(0, 40);
  display.print("AVG: ");
  display.print(avgVal, 1);
  
  display.setCursor(0, 54);
  display.print("Saved: ");
  display.print(count);
  display.print("/10");
  
  display.display();
  delay(200);
}