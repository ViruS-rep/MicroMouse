//Left motor : B (Motor 2)
//Right motor :A (Motor 1)
#define ENA 19  // PWM for Motor 1
#define ENB 4   // PWM for Motor 2
#define IN1 18
#define IN2 21
#define IN3 14
#define IN4 13

#define ENCODERL_C1 32  // Motor 2 Encoder B
#define ENCODERL_C2 33  // Motor 2 Encoder A (optional)
#define ENCODERR_C1 35  // Motor 1 Encoder B
#define ENCODERR_C2 34  // Motor 1 Encoder A (optional)

#define trigpinF 25
#define trigpinR 23
#define trigpinL 27
#define echopinF 2
#define echopinR 22
#define echopinL 26

long durationF, distanceF, durationR, distanceR, durationL, distanceL;
float pos = 0;
float eprev = 0;
float prevT = 0;
float Kp = 1.5;
float Kd = 0;
short base_A = 70;
short base_B = 70;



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
  pinMode(trigpinF, OUTPUT);
  pinMode(trigpinR, OUTPUT);
  pinMode(trigpinL, OUTPUT);
  pinMode(echopinF, INPUT);
  pinMode(echopinR, INPUT);
  pinMode(echopinL, INPUT);

  // Attach interrupts for encoders
  attachInterrupt(digitalPinToInterrupt(ENCODERL_C1), readEncoder1, RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODERR_C1), readEncoder2, RISING);

  Serial.println("Setup complete");
}

void loop() {

  float error = 0;
  distanceF = wallFront();
  
  distanceR = wallRight();
  
  distanceL = wallLeft();
  
  //  PID_moveForward(&base_A, &base_B , distanceR ,distanceL,&error);
  // if (encoder1_count <= 3000)

  // {
  //   moveForward(70, 70);
  //   delay(20);
  // } else {
  //   stopMotors();
  //   delay(500);
  //   turnRight();
  // }
  if (wallFront() > 25) {
    PID_moveForward(distanceR, distanceL, &error);
    delay(10);
  }
  if (wallFront() < 25) {
    stopMotors();
    delay(1000);
    }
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
  while (encoder1_count < targetCount) {
    moveBackward(70, 0);
    delay(2);
  }  // Left motor moves backward
  while (encoder2_count < targetCount) {
    moveForward(0, 70);  // Right motor moves forward
    delay(2);
  }

  stopMotors();  // Stop after turn is complete
  delay(100);    // Small delay for stability
}
void turnLeft() {
  // Reset encoder counts before turning
  encoder1_count = 0;
  encoder2_count = 0;

  int targetCount = 300;  // Adjust based on actual turning needs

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
  while (encoder1_count < targetCount) {
    moveBackward(0, 70);
    delay(2);
  }  // Left motor moves backward
  while (encoder2_count < targetCount) {
    moveForward(70, 0);  // Right motor moves forward
    delay(2);
  }

  stopMotors();  // Stop after turn is complete
  delay(100);    // Small delay for stability
}


long wallRight() {
  long duration;
  float distance;

  // Send a 10µs pulse to trigger pin
  digitalWrite(trigpinR, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpinR, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigpinR, LOW);

  // Read echo pin duration (time for the pulse to return)
  duration = pulseIn(echopinR, HIGH);

  // Calculate distance (Speed of sound = 343 m/s)
  distance = (duration * 0.0343) / 2;  // Convert to cm

  Serial.print("Distance Right: ");
  Serial.print(distance);
  Serial.println(" cm");
  return distance;
}
long wallLeft() {
  long duration;
  float distance;

  // Send a 10µs pulse to trigger pin
  digitalWrite(trigpinL, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpinL, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigpinL, LOW);

  // Read echo pin duration (time for the pulse to return)
  duration = pulseIn(echopinL, HIGH);

  // Calculate distance (Speed of sound = 343 m/s)
  distance = (duration * 0.0343) / 2;  // Convert to cm

  Serial.print("Distance Left: ");
  Serial.print(distance);
  Serial.println(" cm");
  return distance;
}
long wallFront() {
  long duration;
  float distance;

  // Send a 10µs pulse to trigger pin
  digitalWrite(trigpinF, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpinF, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigpinF, LOW);

  // Read echo pin duration (time for the pulse to return)
  duration = pulseIn(echopinF, HIGH);

  // Calculate distance (Speed of sound = 343 m/s)
  distance = (duration * 0.0343) / 2;  // Convert to cm

  Serial.print("Distance Front ");
  Serial.print(distance);
  Serial.println(" cm");
  return distance;
}


void moveForward(short speedA, short speedB) {
  analogWrite(ENA, speedA);  // 128
  analogWrite(ENB, speedB);  // 150

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  Serial.println("Moving Forward...");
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

void stopMotors() {
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  Serial.println("Motors Stopped.");
}
short PID_correction(float wallRight, float wallLeft, float *error) {
  float curr_error = wallLeft - wallRight-1.6;
  float derivative = curr_error - *error;
  short correction = (short )(Kp * (curr_error) + Kd * derivative);
  *error = curr_error;
  Serial.print(correction);
  return correction;
}
void PID_moveForward(float wallRight, float wallLeft, float *error) {
  short correction = PID_correction(wallRight, wallLeft, error);
  base_B = constrain(base_B - correction, 45, 120);
  base_A = constrain(base_A + correction, 45, 120);
  moveForward(base_A, base_B);
}