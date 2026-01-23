#include <Arduino.h>
#include <Servo.h>
const int buzzerPin = 13;
constexpr uint8_t ledPin = 8;
constexpr uint8_t IR_PIN = 2;
constexpr uint8_t touchPin = 7;
unsigned long lastMoveTime = 0;
unsigned long nextDelay = 0;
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
void n0Happy() {
    tone(buzzerPin, 1200, 80);
    delay(90);
    tone(buzzerPin, 1800, 80);
    delay(90);
    tone(buzzerPin, 2200, 120);
    delay(130);
    tone(buzzerPin, 1600, 150);
    delay(160);
    noTone(buzzerPin);
};
void randomIdleMove() {
    if (millis() - lastMoveTime >= nextDelay) {
        int angle = random(60, 120);
        servoHead.write(angle);
        nextDelay = random(300, 1200); //random pause
        lastMoveTime = millis();
    }
}
void randomHeadMove() {
    int angle = random(60, 120);
    int speed = random(10, 30);
    servoHead.write(angle);
    delay(speed * 10);
}
void setup() {
// write your initialization code here
    randomSeed(analogRead(A0));
    pinMode(IR_PIN, INPUT);
    pinMode(ledPin, OUTPUT);
    pinMode(buzzerPin, OUTPUT);
    pinMode(touchPin, INPUT);
    Serial.begin(9600);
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
    n0Happy();
}
void loop() {
    // write your code here
    int touched = digitalRead(touchPin);
    int val = digitalRead(IR_PIN);
    if (val == HIGH) {
        currentState = HAPPY;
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
            n0Happy();       // play happy sound
            break;
        case ANGRY:
            updateN0Angry();
            updateAngryShake();
            break;
        case HELPFUL:
            break;
    }
}
