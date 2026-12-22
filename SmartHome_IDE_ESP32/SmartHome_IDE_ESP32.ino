/                  Md Anoar Hossaiin
  SMART HOME SYSTEM - ESP32
  ---------------------------------
  1) Water Tank Auto Motor Control (Ultrasonic Sensor - HC-SR04)
     - Distance = 5 cm  -> Tank FULL  -> Motor OFF
     - Distance = 15 cm -> Water LOW  -> Motor ON (stays ON till 5cm)
  2) LDR Sensor -> Andhokar hole Light ON, na hole OFF
  3) IR Sensor -> Object/Hand detect korle Door open (Servo)
  4) PIR Sensor -> Motion detect korle Fan ON

  Pin Mapping (ESP32 - GPIO numbering):
  ----------------------------
  Ultrasonic  : Trig = GPIO5,  Echo = GPIO18
  Motor Relay : GPIO27
  LDR         : GPIO34 (ADC1_CH6, input only pin)
  Light Relay : GPIO26
  IR Sensor   : GPIO14
  Door Servo  : GPIO13
  PIR Sensor  : GPIO12
  Fan Relay   : GPIO25

  Note: ESP32 er analogRead() resolution 12-bit (0-4095), Arduino Nano er moto 10-bit (0-1023) na.
*/

#include <ESP32Servo.h>

// ---------- Pin Definitions ----------
#define TRIG_PIN     5
#define ECHO_PIN     18
#define MOTOR_RELAY  27

#define LDR_PIN      34
#define LIGHT_RELAY  26

#define IR_SENSOR    14
#define SERVO_PIN    13

#define PIR_SENSOR   12
#define FAN_RELAY    25

// ---------- Variables ----------
Servo doorServo;

bool motorRunning = false;    // motor state memory (hysteresis)
int  ldrThreshold = 2000;     // ESP32 12-bit ADC (0-4095), nijer LDR onujayi adjust korben

const int DOOR_OPEN_ANGLE  = 90;
const int DOOR_CLOSE_ANGLE = 0;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MOTOR_RELAY, OUTPUT);

  pinMode(LIGHT_RELAY, OUTPUT);

  pinMode(IR_SENSOR, INPUT);
  pinMode(PIR_SENSOR, INPUT);
  pinMode(FAN_RELAY, OUTPUT);

  doorServo.attach(SERVO_PIN);
  doorServo.write(DOOR_CLOSE_ANGLE);

  // Sob kichu prothome OFF thakbe (relay module active LOW hole logic ulta kore nin)
  digitalWrite(MOTOR_RELAY, LOW);
  digitalWrite(LIGHT_RELAY, LOW);
  digitalWrite(FAN_RELAY, LOW);
}

void loop() {
  handleWaterTank();
  handleLight();
  handleDoor();
  handleFan();

  delay(200); // sensor gulo stable rakhar jonno
}

// ---------------- 1. WATER TANK MOTOR CONTROL ----------------
void handleWaterTank() {
  long distance = getDistanceCM();

  Serial.print("Tank Distance: ");
  Serial.println(distance);

  if (distance <= 5) {
    // Tank full
    motorRunning = false;
  } else if (distance >= 15) {
    // Water level low, motor start
    motorRunning = true;
  }
  // 5 - 15 er moddhe thakle age theke chalu thaka obostha e thakbe (hysteresis)

  digitalWrite(MOTOR_RELAY, motorRunning ? HIGH : LOW);
}

long getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  long distance = duration * 0.0343 / 2;

  if (distance == 0) distance = 999; // sensor error hole boro value dibe
  return distance;
}

// ---------------- 2. LDR -> LIGHT CONTROL ----------------
void handleLight() {
  int ldrValue = analogRead(LDR_PIN); // 0 - 4095 (ESP32 12-bit ADC)

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  if (ldrValue < ldrThreshold) {
    // Andhokar
    digitalWrite(LIGHT_RELAY, HIGH);
  } else {
    digitalWrite(LIGHT_RELAY, LOW);
  }
}

// ---------------- 3. IR SENSOR -> DOOR ----------------
void handleDoor() {
  int irState = digitalRead(IR_SENSOR); // Sadharonoto LOW = object detected (module bhede change hote pare)

  if (irState == LOW) {
    doorServo.write(DOOR_OPEN_ANGLE);
  } else {
    doorServo.write(DOOR_CLOSE_ANGLE);
  }
}

// ---------------- 4. PIR SENSOR -> FAN ----------------
void handleFan() {
  int motion = digitalRead(PIR_SENSOR);

  if (motion == HIGH) {
    digitalWrite(FAN_RELAY, HIGH); // Motion paile fan on
  } else {
    digitalWrite(FAN_RELAY, LOW);
  }
}
