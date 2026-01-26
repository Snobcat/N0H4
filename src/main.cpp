#include <Arduino.h>
#include <Servo.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <RTClib.h>
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
const int buzzerPin = 13;
constexpr uint8_t ledPin = 8;
constexpr uint8_t IR_PIN = 2;
constexpr uint8_t touchPin = 7;
unsigned long lastMoveTime = 0;
unsigned long nextDelay = 0;
RTC_DS1307 rtc;
Servo servoBase;
Servo servoLeft;
Servo servoRight;
Servo servoHead;
enum RobotState {
    IDLE,
    HAPPY,
    ANGRY,
    HELPFUL
};
RobotState currentState = IDLE;
int shakeCount = 0;
bool shakeLeft = true;
unsigned long lastShakeTime = 0;
const unsigned long shakeInterval = 100;
bool angryActive = false;
void startAngryShake() {
    shakeCount = 0;
    shakeLeft = true;
    angryActive = true;
    lastShakeTime = millis();
}
void displayTime() {
    static uint32_t lastUpdate = 0;
    uint32_t nowMillis = millis();
    if (nowMillis -lastUpdate >= 1000) {
        lastUpdate = nowMillis;
    }
    DateTime now = rtc.now();
    Serial.print("Time: ");
    Serial.print(now.hour());
    Serial.print(":");
    Serial.print(now.minute());
    Serial.print(":");
    Serial.print(now.second());
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print(now.hour());
    display.print(':');
    display.print(now.minute());
    display.print(':');
    display.print(now.second());
    display.display();
}
void updateAngryShake() {
    if (!angryActive) return;
    if (millis() - lastShakeTime >= shakeInterval) {
        lastShakeTime = millis();
        servoHead.write(shakeLeft ? 60 : 120);
        shakeLeft = !shakeLeft;
        shakeCount++;
        if (shakeCount >= 6) { //3 shakes
            servoHead.write(90); //goes back to normal pos
            angryActive = false;
        }
    }
}
unsigned angryTimer = 0;
uint8_t angryStep = 0;
bool angryyActive = false;
void startN0Angry() {
    angryStep = 0;
    angryyActive = true;
    angryTimer = millis();
}
void updateN0Angry() {
    if (!angryyActive) return;
    if (millis() - angryTimer < 120) return;
    angryTimer = millis();
    switch (angryStep) {
        case 0: tone(buzzerPin, 300); break;
            case 1: noTone(buzzerPin); break;
            case 2: tone(buzzerPin, 220); break;
            case 3: noTone(buzzerPin); break;
            case 4: tone(buzzerPin, 150); break;
            case 5: noTone(buzzerPin);
                    angryActive = false;
                    break;
    }
    angryStep++;
}
unsigned long happyTimer = 0;
uint8_t happyStep = 0;
bool happyActive = false;
void startN0Happy() {
    happyStep = 0;
    happyActive = true;
    happyTimer = millis();
}
void updateN0Happy() {
    if (!happyActive) return;
    if (millis() - happyTimer < 90) return;
    happyTimer = millis();
    switch (happyStep) {
            case 0: tone(buzzerPin, 1200); break;
            case 1: noTone(buzzerPin); break;
            case 2: tone(buzzerPin, 1800); break;
            case 3: noTone(buzzerPin); break;
            case 4: tone(buzzerPin, 2200); break;
            case 5: noTone(buzzerPin); break;
            case 6: tone(buzzerPin, 1600); break;
            case 7: noTone(buzzerPin);
            happyActive = false;
            break;
    }
    happyStep++;
}

void randomIdleMove() {
    if (millis() - lastMoveTime >= nextDelay) {
        int angle = random(60, 120);
        servoHead.write(angle);
        nextDelay = random(300, 1200); //random pause
        lastMoveTime = millis();
    }
}
unsigned long headMoveTimer = 0;
unsigned long headMoveDelay = 0;
bool headMoveActive = false;
void randomHeadMove() {
    if (!headMoveActive) {
        int angle = random(60, 120);
        headMoveDelay = random(100, 300);
        servoHead.write(angle);
        headMoveTimer = millis();
        headMoveActive = true;
    }
    if (millis() - headMoveTimer >= headMoveDelay) {
        headMoveActive = false;
    }
}
void setup() {
// write your initialization code here
    randomSeed(analogRead(A0));
    pinMode(IR_PIN, INPUT);
    pinMode(ledPin, OUTPUT);
    pinMode(buzzerPin, OUTPUT);
    pinMode(touchPin, INPUT);
    Serial.begin(9600);
    Wire.begin();
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("SSD1306 allocation failed"));
        for (;;);
    }
    if (!rtc.begin()) {
        Serial.println("RTC allocation failed"));
        while (1);
    }
    if (!rtc.isrunning()) {
        Serial.println("RTC initialization failed"));
    }
    delay(2000);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0, 0);
    display.println("I'm N0H4!");
    display.println("Nice to meet you!");
    display.display();
    servoBase.attach(3);
    servoLeft.attach(5);
    servoRight.attach(6);
    servoHead.attach(9);
    //initial pos
    servoBase.write(90);
    servoLeft.write(90);
    servoRight.write(90);
    servoHead.write(90);
    digitalWrite(ledPin, HIGH);
    for (int pos = 90; pos < 180; pos++) {
        for (uint8_t i = 0; i < 3; i++) {
            digitalWrite(ledPin, LOW);
            delay(50);
            digitalWrite(ledPin, HIGH);
            delay(50);
        }
        delay(20);
        servoHead.write(pos);
    }
    for (int pos = 180; pos > 0; pos--) {
        for (uint8_t i = 0; i < 3; i++) {
            digitalWrite(ledPin, LOW);
            delay(50);
            digitalWrite(ledPin, HIGH);
            delay(50);
        }
        servoHead.write(pos);
        delay(20);
    }
    servoHead.write(90);
}
void loop() {
    // write your code here
    displayTime();
    int touched = digitalRead(touchPin);
    int val = digitalRead(IR_PIN);
    if (val == HIGH) {
        currentState = HAPPY;
        startN0Happy();
    }else if (touched){
        if (currentState != ANGRY) {
            currentState = ANGRY;
            startN0Angry();
            startAngryShake();
        }
    }else {
        currentState = IDLE;
    }
    switch (currentState) {
        case IDLE:
            randomHeadMove();
            randomIdleMove();
            break;
        case HAPPY:
            updateN0Happy();
            break;
        case ANGRY:
            updateN0Angry();
            updateAngryShake();
            break;
        case HELPFUL:
            break;
    }
}
