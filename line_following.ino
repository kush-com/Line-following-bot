int trackLeft = 11;  // Sensor input pins
int trackCentre = 12;
int trackRight = 6;

int motor1pin1 = 2;  // Motor A control pins
int motor1pin2 = 3;
int motor2pin1 = 5;  // Motor B control pins
int motor2pin2 = 4;
int ENA = 9;         // PWM speed control Motor A
int ENB = 10;        // PWM speed control Motor B

int speed1 = 50;    // Slower speed for turning
int speed2 = 80;    // Normal forward speed

void setup () {
  Serial.begin(9600);
  pinMode(trackLeft, INPUT);
  pinMode(trackCentre, INPUT);
  pinMode(trackRight, INPUT);
  pinMode(motor1pin1, OUTPUT);
  pinMode(motor1pin2, OUTPUT);
  pinMode(motor2pin1, OUTPUT);
  pinMode(motor2pin2, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void loop () {
  bool moveLeft = digitalRead(trackLeft);
  bool moveForward = digitalRead(trackCentre);
  bool moveRight = digitalRead(trackRight);

  // Default stop motors
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(motor1pin1, LOW);
  digitalWrite(motor1pin2, LOW);
  digitalWrite(motor2pin1, LOW);
  digitalWrite(motor2pin2, LOW);

  if(moveForward && !moveLeft && !moveRight) {
    // Move forward - both motors same speed and direction
    analogWrite(ENA, speed2);
    analogWrite(ENB, speed2);
    digitalWrite(motor1pin1, HIGH);
    digitalWrite(motor1pin2, LOW);
    digitalWrite(motor2pin1, HIGH);
    digitalWrite(motor2pin2, LOW);
  }
  else if(moveLeft) {
    // Turn left - slow down motor B, keep motor A forward
    analogWrite(ENA, speed1);
    analogWrite(ENB, speed2);
    digitalWrite(motor1pin1, HIGH);
    digitalWrite(motor1pin2, LOW);
    digitalWrite(motor2pin1, HIGH);
    digitalWrite(motor2pin2, LOW);
  }
  else if(moveRight) {
    // Turn right - slow down motor A, keep motor B forward
    analogWrite(ENA, speed2);
    analogWrite(ENB, speed1);
    digitalWrite(motor1pin1, HIGH);
    digitalWrite(motor1pin2, LOW);
    digitalWrite(motor2pin1, HIGH);
    digitalWrite(motor2pin2, LOW);
  }
  else {
    // No sensor triggered - stop motors
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
    digitalWrite(motor1pin1, LOW);
    digitalWrite(motor1pin2, LOW);
    digitalWrite(motor2pin1, LOW);
    digitalWrite(motor2pin2, LOW);
  }

  delay(100); // Shorten delay for responsiveness
}
