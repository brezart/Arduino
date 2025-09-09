
//motor 1
int directionPin1 = 12;
int pwmPin1 = 3;
int brakePin1 = 9;

//motor 2
int directionPin2 = 13;
int pwmPin2 = 11;
int brakePin2 = 8;

bool directionState;

// echo setup
const int trigPin = 9;
const int echoPin = 10;

float duration, distance;

void setup() {
  //setup pins for motorA
  pinMode(directionPin1, OUTPUT);
  pinMode(pwmPin1, OUTPUT);
  pinMode(brakePin1, OUTPUT);

  //setup pins for motorB
  pinMode(directionPin2, OUTPUT);
  pinMode(pwmPin2, OUTPUT);
  pinMode(brakePin2, OUTPUT);

  //setup echo sonic pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void backUp(int backupTime) {
  setDuty(110, 100);
  digitalWrite(directionPin1, LOW);
  digitalWrite(directionPin2, LOW);
  delay(backupTime);
  applyBrakes();
}

void proximitySensor() {
  //start sensing
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);  //returns microseconds

  distance = (duration * 0.000343) / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println("m");
}
void applyBrakes() {
  //apply brakes
  digitalWrite(brakePin1, HIGH);
  digitalWrite(brakePin2, HIGH);
}

void releaseBrakes() {
  digitalWrite(brakePin2, LOW);
  digitalWrite(brakePin1, LOW);
}

void setDuty(int pwm1, int pwm2) {
  analogWrite(pwmPin1, pwm1);
  analogWrite(pwmPin2, pwm2);
}

void goForward() {
  setDuty(130, 120);
  digitalWrite(directionPin1, HIGH);
  digitalWrite(directionPin2, HIGH);
  delay(2000);
}

void turnLeft(int turnTime) {
  setDuty(130, 120);
  applyBrakes();

  delay(200);

  digitalWrite(brakePin2, LOW);
  //start turning left
  digitalWrite(directionPin2, LOW);
  //wait
  delay(turnTime);
  applyBrakes();
}

void turnRight(int turnTime) {

  setDuty(130, 120);
  releaseBrakes();
  delay(200);
  // release right brake
  digitalWrite(brakePin1, LOW);
  //start turning right
  digitalWrite(directionPin1, LOW);
  //wait
  delay(turnTime);
  //stop
  applyBrakes();
}

void loop() {
  proximitySensor();

  const int RandomNumber = random(3);

  //if too close turn
  if (distance <= 0.15) {
    Serial.println("stopping and turning left");

    applyBrakes();

    delay(300);

    setDuty(130, 120);

    releaseBrakes();

    backUp(1000);

    delay(200);
    turnLeft(600);

  } else if (RandomNumber == 1) {  //turn left then go

    applyBrakes();
    delay(200);
    releaseBrakes();
    turnLeft(600);
    releaseBrakes();
    goForward();
    //release brakes

  } else if (RandomNumber == 2) {  // Just go straight

    setDuty(130, 120);
    releaseBrakes();
    goForward();

  } else if (RandomNumber == 0) {  //backup
    releaseBrakes();
    backUp(600);
  }

  else if (RandomNumber == 3) {  //turn right
    applyBrakes();
    turnRight(300);
  }
  delay(1000);
}
//  // Write low to motor 1 and 2 - Reverse
//  if(directionState == false){
//    digitalWrite(directionPin1, LOW);
//    digitalWrite(directionPin2, LOW);
//  }
//
//  //Write High to motor 1 and 2 - Forward
//  else{
//    digitalWrite(directionPin1, HIGH);
//    digitalWrite(directionPin2, HIGH);
//  }
//
//  //release brakes
//  digitalWrite(brakePin1, LOW);
//  digitalWrite(brakePin2, LOW);
//
//  //set work duty for motor
//  analogWrite(pwmPin1, 100);
//  analogWrite(pwmPin2, 100);
//
//  delay(2000);

//  //activates breaks
//  digitalWrite(brakePin1, HIGH);
//  digitalWrite(brakePin2, HIGH);
//
//  //set work duty for motor to 0
//  analogWrite(pwmPin1, 0);
//  analogWrite(pwmPin2, 0);

//}
