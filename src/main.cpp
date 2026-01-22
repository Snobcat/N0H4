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
void angryShake() {
    for (int i = 0; i < 3; i++) {
        servoHead.write(60);
        delay(100);
        servoHead.write(120);
        delay(100);
    }
    servoHead.write(90);
}
void n0Angry() {
    for (uint8_t i = 0; i < 4; i++) {
        tone(buzzerPin, 300, 120);
        delay(140);
        tone(buzzerPin, 220, 120);
        delay(120);
    }
    tone(buzzerPin, 150, 300);
    delay(320);
    noTone(buzzerPin);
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
    }else if (currentState == HAPPY  && touched){
        currentState = ANGRY;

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
            n0Angry();
            angryShake();
            break;
        case HELPFUL:

            break;
    }
}
