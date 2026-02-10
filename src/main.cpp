#include <Arduino.h>
#include <Servo.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <RTClib.h>
#include <DHT.h>

//pins defined
#define PIN_TILT        2
#define PIN_SERVO_1     3
#define PIN_DHT         4
#define PIN_SERVO_2     5
#define PIN_RGB_R       6
#define PIN_BUZZER      7
#define PIN_TRIG        8
#define PIN_ECHO        9
#define PIN_RGB_G       10
#define PIN_RGB_B       11

//oled
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//dht11
#define DHTTYPE DHT11
DHT dht(PIN_DHT, DHTTYPE);

//servos
Servo servo1;
Servo servo2;

RTC_DS1307 rtc;
enum RobotState {
    IDLE,
    HAPPY,
    ANGRY,
    HELPFUL
};
RobotState currentState = IDLE;
void displayTime() {
    static uint32_t lastUpdate = 0;
    uint32_t nowMillis = millis();
    if (nowMillis -lastUpdate < 1000) return;
        lastUpdate = nowMillis;

    DateTime now = rtc.now();
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print(now.hour());
    display.print(':');
    display.print(now.minute());
    display.print(':');
    display.print(now.second());
    display.display();
}

//ultrasonic
long readUltrasonicCM() {
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);
    long duration = pulseIn(PIN_ECHO, HIGH, 30000);
    if (duration == 0) return -1;
    return duration * 0.0343 / 2;
}
void setup() {
    randomSeed(analogRead(A0));
    pinMode(PIN_TILT, INPUT);
    digitalWrite(PIN_TILT, HIGH);
    pinMode(PIN_TRIG, OUTPUT);
    pinMode(PIN_ECHO, INPUT);
    pinMode(PIN_BUZZER, OUTPUT);
    pinMode(PIN_RGB_R, OUTPUT);
    pinMode(PIN_RGB_G, OUTPUT);
    pinMode(PIN_RGB_B, OUTPUT);
    servo1.attach(PIN_SERVO_1);
    servo2.attach(PIN_SERVO_2);
    dht.begin();
    Wire.begin();
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("SSD1306 allocation failed"));
        for (;;);
    }
    if (!rtc.begin()) {
        Serial.println(F("RTC allocation failed"));
        while (1);
    }
    if (!rtc.isrunning()) {
        Serial.println(F("RTC initialization failed"));
    }
    delay(2000);
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(WHITE);
    display.setCursor(0, 0);
    display.println(F("I'm N0H4!"));
    display.println(F("Nice to meet you!"));
    display.display();
    //initial pos
    servo1.write(0);
    servo2.write(90);
    digitalWrite(PIN_RGB_G, HIGH);
}
void loop() {
    // write your code here
    long distance = readUltrasonicCM();
    static unsigned long lastDHTCheck = 0;
    if (millis() - lastDHTCheck > 4000) {
        lastDHTCheck = millis();
        float temp = dht.readTemperature();
        float hum = dht.readHumidity();
        if (!isnan(temp) && !isnan(hum)) {
            display.clearDisplay();
            display.setCursor(10, 10);
            display.setTextSize(2);
            display.setTextColor(WHITE);
            display.print("Temp: ");
            display.print(temp);
            display.println(" C");
            display.print("Hum: ");
            display.print(hum);
            display.println(" %");
            display.display();
        }
    }
    displayTime();
    if (distance > 0 && distance <= 3) {
        currentState = HAPPY;
    }else if (digitalRead(PIN_TILT) == LOW){
        if (currentState != ANGRY) {
            currentState = ANGRY;
        }
    }else {
        currentState = IDLE;
    }
    switch (currentState) {
        case HAPPY:
            analogWrite(PIN_RGB_R, 0);
            analogWrite(PIN_RGB_G, 0);
            analogWrite(PIN_RGB_B, 255);
            break;
        case ANGRY:
            analogWrite(PIN_RGB_R, 255);
            analogWrite(PIN_RGB_G, 0);
            analogWrite(PIN_RGB_B, 0);
            break;
            default:
            currentState = IDLE;
            analogWrite(PIN_RGB_G, 255);
            analogWrite(PIN_RGB_B, 0);
            analogWrite(PIN_RGB_R, 0);
            break;
    }
}

