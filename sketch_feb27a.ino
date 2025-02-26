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
  stopMotors();
  delay(1000);
   turnLeft();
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
  delay(1000);    // Small delay for stability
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
      moveForward(70,0);  // Right motor moves forward
      delay(2);
    }  // Small delay to prevent CPU overuse
  }
  

  stopMotors();  // Stop after turn is complete
  delay(1000);    // Small delay for stability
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