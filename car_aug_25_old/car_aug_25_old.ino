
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


void backUp(){
  digitalWrite(brakePin1, LOW);
  digitalWrite(brakePin2, LOW);
  delay(200);
  analogWrite(pwmPin1, 110);
  analogWrite(pwmPin2, 100);
  digitalWrite(directionPin1, HIGH);
  digitalWrite(directionPin2, HIGH);
  delay(500);
}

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

void loop() {
  //start sensing
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH); //returns microseconds

  distance = (duration*0.000343)/2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println("m");

  const int RandomNumber = random(3);

  //if too close turn 
  if(distance <= 0.15){
    Serial.println("stopping and turning left");
    //apply brakes
    digitalWrite(brakePin1, HIGH);
    digitalWrite(brakePin2, HIGH);
    analogWrite(pwmPin1, 0);
    analogWrite(pwmPin2, 0);
    //wait
    delay(300);
    //set duty
    analogWrite(pwmPin1, 110);    
    analogWrite(pwmPin2, 100);
    //release both brakes
    digitalWrite(brakePin1, LOW);
    digitalWrite(brakePin2, LOW);
    //back up
    backUp();
    // stop
    digitalWrite(brakePin1, HIGH);
    digitalWrite(brakePin2, HIGH);
    //release left brake
    delay(200);
    digitalWrite(brakePin2, LOW);
    //start turning left
    digitalWrite(directionPin2, LOW);
    //wait
    delay(400);
    //stop
    digitalWrite(brakePin2, HIGH);
    analogWrite(pwmPin2, 0);
    
  }
  else if(RandomNumber == 1){ //turn left then go
    
    digitalWrite(brakePin1, HIGH);
    digitalWrite(brakePin2, HIGH);
    //release left brake
    digitalWrite(brakePin2, LOW);
    digitalWrite(brakePin1, LOW);
    //set work duty for motor 
    analogWrite(pwmPin1, 110);
    analogWrite(pwmPin2, 100);
    
    //start turning leftb
    digitalWrite(directionPin2, LOW);
    //wait
    delay(300);
    //stop left wheel
    digitalWrite(directionPin2, LOW);
    //start left and right wheel in sync
    digitalWrite(directionPin1, HIGH);
    digitalWrite(directionPin2, HIGH);
    
    
    //release brakes
    digitalWrite(brakePin1, LOW);
    digitalWrite(brakePin2, LOW);
  
  
  }
  else if(RandomNumber == 2){ // Just go straight
    digitalWrite(directionPin1, HIGH);
    digitalWrite(directionPin2, HIGH);
    
    //release brakes
    digitalWrite(brakePin1, LOW);
    digitalWrite(brakePin2, LOW);
  
    //set work duty for motor 
    analogWrite(pwmPin1, 110);
    analogWrite(pwmPin2, 100);
  }
  else if(RandomNumber == 0){//backup 
    backUp();
  }
  else if(RandomNumber == 3){ //turn right
    digitalWrite(brakePin1, HIGH);
    digitalWrite(brakePin2, HIGH);
    //release left brake
    delay(200);
    digitalWrite(brakePin1, LOW);
    //start turning left
    digitalWrite(directionPin1, LOW);
    //wait
    delay(300);
    //stop
    digitalWrite(brakePin1, HIGH);
    analogWrite(pwmPin1, 0);
    digitalWrite(directionPin2, HIGH);
    
    //release brakes
    digitalWrite(brakePin1, LOW);
    digitalWrite(brakePin2, LOW);
  
    //set work duty for motor 
    analogWrite(pwmPin1, 110);
    analogWrite(pwmPin2, 100); 
    delay(300);  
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
