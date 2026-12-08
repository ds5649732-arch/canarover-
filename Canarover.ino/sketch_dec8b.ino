
#include <Servo.h>
#include <SoftwareSerial.h>
#include <DHT.h>
SoftwareSerial bt(2, 3);

// L298N motor driver
int ENA = 5;    // left side speed
int IN1 = 4;
int IN2 = 7;
int IN3 = 8;
int IN4 = 12;
int ENB = 6;    // right side speed

int servoPin = 9;     // arm moves the sensors up and down

int h2sPin = A0;      // MQ-136 (hydrogen sulphide)
int ch4Pin = A1;      // MQ-4 (methane)
int airPin = A2;      // MQ-135 (air quality)

int greenLed = 10;
int yellowLed = 11;
int redLed = 13;
int buzzer = A3;      // analog pin used as a normal on/off pin

DHT dht(A4, DHT11);

int motorSpeed = 180;   // 0 to 255. my motors are 3-6V so don't go too high

int armDown = 10;       // servo angle when arm is down (heavy gases)
int armUp = 170;        // servo angle when arm is up (light gases)

int h2sDanger = 400;
int h2sSafe = 300;
int ch4Danger = 400;
int ch4Safe = 300;
int airDanger = 400;
int airSafe = 300;

unsigned long warmUpTime = 180000;  // 3 minutes for the MQ sensors to heat up

Servo arm;

int h2s = 0;
int ch4 = 0;
int air = 0;
float temp = 0;
float humidity = 0;

bool danger = false;
bool beepState = false;
unsigned long lastRead = 0;
unsigned long lastDht = 0;


void setup() {
  Serial.begin(9600);   // USB, so I can see readings on the laptop while testing
  bt.begin(9600);       // phone

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzer, OUTPUT);

  arm.attach(servoPin);
  arm.write(armDown);

  dht.begin();

  stopCar();
  Serial.println("CanaRover ready");
}


void loop() {

  readPhone();

  if (millis() - lastDht >= 2000) {
    lastDht = millis();
    readDHT();
  }

  // read the gas sensors once every second
  if (millis() - lastRead >= 1000) {
    lastRead = millis();

    readSensors();

    // MQ sensors give wrong high numbers while warming up, so wait
    if (millis() > warmUpTime) {
      checkDanger();
    }

    updateLights();
    sendReadings();
  }
}


// ---------------- PHONE ----------------

void readPhone() {
  if (bt.available()) {
    char c = bt.read();

    if (c == 'F') forward();
    if (c == 'B') backward();
    if (c == 'L') turnLeft();
    if (c == 'R') turnRight();
    if (c == 'S') stopCar();

    if (c == 'U') arm.write(armUp);
    if (c == 'D') arm.write(armDown);
  }
}

void sendReadings() {
  String line = "H2S:" + String(h2s);
  line = line + " CH4:" + String(ch4);
  line = line + " AIR:" + String(air);
  line = line + " T:" + String(temp, 1);
  line = line + " H:" + String(humidity, 0) + "%";

  if (millis() < warmUpTime) {
    line = line + " WARMING UP";
  } else if (danger) {
    line = line + " DANGER";
  } else {
    line = line + " SAFE";
  }

  Serial.println(line);   // laptop
  bt.println(line);       // phone
}


// ---------------- SENSORS ----------------

void readSensors() {
  h2s = analogRead(h2sPin);
  ch4 = analogRead(ch4Pin);
  air = analogRead(airPin);
}

void readDHT() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t)) temp = t;
  if (!isnan(h)) humidity = h;
}


// ---------------- DANGER ----------------

void checkDanger() {
  
  bool somethingBad = false;
  if (h2s > h2sDanger) somethingBad = true;
  if (ch4 > ch4Danger) somethingBad = true;
  if (air > airDanger) somethingBad = true;


  bool allSafe = true;
  if (h2s > h2sSafe) allSafe = false;
  if (ch4 > ch4Safe) allSafe = false;
  if (air > airSafe) allSafe = false;

  if (somethingBad) {
    danger = true;
  }

  if (danger == true && allSafe) {
    danger = false;
  }
}

void updateLights() {
  digitalWrite(greenLed, LOW);
  digitalWrite(yellowLed, LOW);
  digitalWrite(redLed, LOW);
  digitalWrite(buzzer, LOW);

  if (millis() < warmUpTime) {
    digitalWrite(yellowLed, HIGH);   // still warming up
  } else if (danger) {
    digitalWrite(redLed, HIGH);
    // beep on and off every second
    beepState = !beepState;
    digitalWrite(buzzer, beepState);
  } else {
    digitalWrite(greenLed, HIGH);
  }
}

void forward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}