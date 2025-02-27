// Motor Driver Pins
#define ENA 16  // D0 -> GPIO16 (PWM for Motor 1)
#define IN1 5   // D1 -> GPIO5
#define IN2 0   // D3 -> GPIO0 (⚠️ Avoid using for normal I/O, affects boot)
#define ENB 2   // D4 -> GPIO2 (⚠️ Pulled-up, onboard LED)
#define IN3 12  // D6 -> GPIO12
#define IN4 15  // D8 -> GPIO15 (⚠️ Pulled-down at boot)

// Ultrasonic Sensor Output Pins
#define ROUT 14  // D5 -> GPIO14 (Right sensor output)
#define LOUT 13  // D7 -> GPIO13 (Left sensor output)
#define FOUT 4   // D2 -> GPIO4  (Front sensor output)

// Encoder Pins
#define RC1 3  // RX -> GPIO3 (⚠️ Used for Serial RX, avoid if debugging)
#define LC1 1  // TX -> GPIO1 (⚠️ Used for Serial TX, avoid if debugging)





long durationF, distanceF, durationR, distanceR, durationL, distanceL;
float Kp = 0.1;
float Kd = 0.2;
short base_A = 70;
short base_B = 70;
float error = 0;



volatile long encoder1_count = 0;
volatile long encoder2_count = 0;

void IRAM_ATTR readEncoder1() {
  encoder1_count++;
}

void IRAM_ATTR readEncoder2() {
  encoder2_count++;
}

void setup() {
  Serial.begin(9600);

  // Motor driver pins
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Encoder pins
  pinMode(ENCODERL_C1, INPUT_PULLUP);
  pinMode(ENCODERR_C1, INPUT_PULLUP);

  // Ultra sonic sensor
  pinMode(ROUT, OUTPUT);
  pinMode(FOUT, OUTPUT);
  pinMode(LOUT, OUTPUT);


  // Attach interrupts for encoders
  attachInterrupt(digitalPinToInterrupt(ENCODERL_C1), readEncoder1, RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODERR_C1), readEncoder2, RISING);

  Serial.println("Setup complete");
}

void loop() {
  if (!wallFront()) {
    PID_moveForward();
    delay(10);
  }
  while (wallFront()) {
    if (!wallRight()) {
      turnRight();
      delay(5)
    }
  }
}
bool wallLeft() {
  short sensorValue = digitalRead(LOUT);
  if (sensorValue == LOW) {
    return true;
  }
  return false;
}
bool wallRight() {
  short sensorValue = digitalRead(ROUT);
  if (sensorValue == LOW) {
    return true;
  }
  return false;
}
bool wallFront() {
  short sensorValue = digitalRead(FOUT);
  if (sensorValue == LOW) {
    return true;
  }
  return false;
}


void turnRight() {
  // Reset encoder counts before turning
  encoder1_count = 0;
  encoder2_count = 0;

  int targetCount = 300;  // Adjust based on actual turning needs

  // Keep turning until encoder counts reach the target
  while (encoder1_count < targetCount && encoder2_count < targetCount) {
    if (encoder1_count < targetCount) {

      moveBackward(70, 0);
      delay(2);
    }  // Left motor moves backward
    if (encoder2_count < targetCount) {
      moveForward(0, 70);  // Right motor moves forward
      delay(2);
    }  // Small delay to prevent CPU overuse
  }


  stopMotors();  // Stop after turn is complete
  delay(1000);   // Small delay for stability
}
void turnLeft() {
  // Reset encoder counts before turning
  encoder1_count = 0;
  encoder2_count = 0;

  int targetCount = 250;  // Adjust based on actual turning needs

  // Keep turning until encoder counts reach the target
  while (encoder1_count < targetCount && encoder2_count < targetCount) {
    if (encoder1_count < targetCount) {

      moveBackward(0, 70);
      delay(2);
    }  // Left motor moves backward
    if (encoder2_count < targetCount) {
      moveForward(70, 0);  // Right motor moves forward
      delay(2);
    }  // Small delay to prevent CPU overuse
  }


  stopMotors();  // Stop after turn is complete
  delay(1000);   // Small delay for stability
}

void moveForward(short speedA, short speedB) {
  analogWrite(ENA, speedA);
  analogWrite(ENB, speedB);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  Serial.println("Moving Forward...");
}

void stopMotors() {
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  Serial.println("Motors Stopped.");
}
void moveBackward(int speed1, int speed2) {
  analogWrite(ENA, speed1);
  analogWrite(ENB, speed2);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  Serial.println("Moving Backward...");
}
short PID_correction() {
  float curr_error = encoder1_count - encoder2_count;
  float derivative = error - curr_error;
  short correction = (short)(Kp * (curr_error) + Kd * derivative);
  error = curr_error;
  Serial.print(correction);
  return correction;
}
void PID_moveForward() {
  short correction = PID_correction();
  base_B = constrain(base_B - correction, 45, 120);
  base_A = constrain(base_A + correction, 45, 120);
  moveForward(base_A, base_B);
}
