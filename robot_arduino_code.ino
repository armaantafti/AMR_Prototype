// LEFT DRIVER
#define ENA_L 5
#define IN1_L 8
#define IN2_L 7
#define ENB_L 6
#define IN3_L 4
#define IN4_L 2

// RIGHT DRIVER
#define ENA_R 9
#define IN1_R 12
#define IN2_R 13
#define ENB_R 10
#define IN3_R 11
#define IN4_R 3

//SENSOR

#define TRIG_PIN A0
#define ECHO_PIN A1


void setup() {
  pinMode(ENA_L, OUTPUT);
  pinMode(IN1_L, OUTPUT);
  pinMode(IN2_L, OUTPUT);
  pinMode(ENB_L, OUTPUT);
  pinMode(IN3_L, OUTPUT);
  pinMode(IN4_L, OUTPUT);

  pinMode(ENA_R, OUTPUT);
  pinMode(IN1_R, OUTPUT);
  pinMode(IN2_R, OUTPUT);
  pinMode(ENB_R, OUTPUT);
  pinMode(IN3_R, OUTPUT);
  pinMode(IN4_R, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(9600);
}

int baseSpeed = 120;  // same value you already use
int targetSpeedLeft = 0;
int targetSpeedRight = 0;

int currentSpeedLeft = 0;
int currentSpeedRight = 0;

const int ACCEL_STEP = 5;
const int ACCEL_DELAY = 20;

const int SAFE_DISTANCE = 30;

void setLeftMotor(int speed) {
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    digitalWrite(IN1_L, LOW);
    digitalWrite(IN2_L, HIGH);
    digitalWrite(IN3_L, LOW);
    digitalWrite(IN4_L, HIGH);
  }
  else if (speed < 0) {
    digitalWrite(IN1_L, HIGH);
    digitalWrite(IN2_L, LOW);
    digitalWrite(IN3_L, HIGH);
    digitalWrite(IN4_L, LOW);
    speed = -speed;
  }
  else {
    analogWrite(ENA_L, 0);
    analogWrite(ENB_L, 0);
    return;
  }

  analogWrite(ENA_L, speed);
  analogWrite(ENB_L, speed);
}

void setRightMotor(int speed) {
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    digitalWrite(IN1_R, LOW);
    digitalWrite(IN2_R, HIGH);
    digitalWrite(IN3_R, LOW);
    digitalWrite(IN4_R, HIGH);
  }
  else if (speed < 0) {
    digitalWrite(IN1_R, HIGH);
    digitalWrite(IN2_R, LOW);
    digitalWrite(IN3_R, HIGH);
    digitalWrite(IN4_R, LOW);
    speed = -speed;
  }
  else {
    analogWrite(ENA_R, 0);
    analogWrite(ENB_R, 0);
    return;
  }

  analogWrite(ENA_R, speed);
  analogWrite(ENB_R, speed);
}




void forward() {
  targetSpeedLeft = baseSpeed;
  targetSpeedRight = baseSpeed;
}

void back() {
  targetSpeedLeft = -baseSpeed;
  targetSpeedRight = -baseSpeed;
}

void left() {
  targetSpeedLeft = -baseSpeed / 2;
  targetSpeedRight = baseSpeed;
}

void right() {
  targetSpeedLeft = baseSpeed;
  targetSpeedRight = -baseSpeed / 2;
}

void stop() {
  targetSpeedLeft = 0;
  targetSpeedRight = 0;
}


void updateMotorsSmoothly() {
  if (currentSpeedLeft < targetSpeedLeft)
    currentSpeedLeft += ACCEL_STEP;
  else if (currentSpeedLeft > targetSpeedLeft)
    currentSpeedLeft -= ACCEL_STEP;

  if (currentSpeedRight < targetSpeedRight)
    currentSpeedRight += ACCEL_STEP;
  else if (currentSpeedRight > targetSpeedRight)
    currentSpeedRight -= ACCEL_STEP;

  setLeftMotor(currentSpeedLeft);
  setRightMotor(currentSpeedRight);

  delay(ACCEL_DELAY);
}

long getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms

  if (duration == 0) return -1; // no echo

  long distance = duration * 0.034 / 2;
  return distance;
}

bool obstacleAhead() {
  long d = getDistanceCM();

  if (d > 0 && d < SAFE_DISTANCE) {
    return true;   // obstacle detected
  }
  return false;    // path is clear
}





void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();

  if (cmd == 'F') {
  if (!obstacleAhead()) {
    forward();
  } else {
    stop();   // or do nothing
  }
}

    else if (cmd == 'B') back();
    else if (cmd == 'L') left();
    else if (cmd == 'R') right();
    else if (cmd == 'S') stop();
    else if (cmd >= '0' && cmd <= '9') {
      baseSpeed = map(cmd - '0', 0, 9, 0, 255);
    }
  }

  updateMotorsSmoothly();
}


