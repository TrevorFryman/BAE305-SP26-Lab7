//the right motor will be controlled by the motor A pins on the motor driver
const int AIN1 = 13;           //control pin 1 on the motor driver for the right motor
const int AIN2 = 12;            //control pin 2 on the motor driver for the right motor
const int PWMA = 11;            //speed control pin on the motor driver for the right motor
//the left motor will be controlled by the motor B pins on the motor driver
const int PWMB = 10;           //speed control pin on the motor driver for the left motor
const int BIN2 = 9;           //control pin 2 on the motor driver for the left motor
const int BIN1 = 8;           //control pin 1 on the motor driver for the left motor

const int driveTime = 20;      //this is the number of milliseconds that it takes the robot to drive 1 inch
const int turnTime = 8;        //this is the number of milliseconds that it takes to turn the robot 1 degree

String botDirection;           //the direction that the robot will drive in (this change which direction the two motors spin in)
String speed;               //the speed to travel in each directionconst int speedlow = 30;

const int trigPin = 6; // Pin that the trig is connected to.
const int echoPin = 7; // Pin that the echo is connected to.
float duration, D; // Duration: Length of soundwave, D: How far object is.
// float creates inputs for later on.

/********************************************************************************/

void setup()
{
  //set the motor control pins as outputs
  pinMode(AIN1, OUTPUT); //set right motor output to pin 13 on arduino 
  pinMode(AIN2, OUTPUT); //set right motor output to pin 12 on arduino 
  pinMode(PWMA, OUTPUT); //set right motor speed output to pin 11 on arduino 

  pinMode(BIN1, OUTPUT); //set left motor output to pin 10 on arduino 
  pinMode(BIN2, OUTPUT); //set left motor output to pin 9 on arduino 
  pinMode(PWMB, OUTPUT); //set left motor speed output to pin 8 on arduino 

  pinMode(trigPin, OUTPUT); //set ultrasonic sensor trig output to pin 6
  pinMode(echoPin, INPUT); //set ultrasonic sensor echo input to pin 7

  Serial.begin(9600);   //begin serial communication with the computer

  
  //prompt the user to enter a command
  Serial.println("Enter a direction followed by a speed."); //print what to imput
  Serial.println("f = forward, b = backward, r = turn right, l = turn left"); //print options for directions
  Serial.println("low = low speed, med = medium speed, high = high speed"); //print options for speed
  Serial.println("Example command: f low "); //provide an example of an input
}

/********************************************************************************/
void loop()
{
  int x; //establish "x" as an integer

  digitalWrite(trigPin, LOW); //pin 6 voltage off
  delayMicroseconds(2); //wait 2 microseconds
  digitalWrite(trigPin, HIGH); //pin 6 voltage on
  delayMicroseconds(10); //wait 10 microseconds
  digitalWrite(trigPin, HIGH); //pin 6 voltage on
  duration = pulseIn(echoPin, HIGH); //establish variable "duration" from pin 7 received data
  D = (duration*.0343)/2; //calculate the distance in centimeters from input of pin 7
  delay(5000); //wait 5 seconds 
  Serial.println(D); //used to see if distance is printed correctly
  if (D > 10) // if under 10 cm stop motors

  {                                                    
    if (Serial.available() > 0) //if the user has sent a command to the RedBoard
    {
      botDirection = Serial.readStringUntil(' '); //read the characters in the command until you reach the first space
      speed = Serial.readStringUntil(' '); //read the characters in the command until you reach the second space
      Serial.print(speed); //send input data to arduino for speed
      Serial.print(botDirection); //send input data to arduino for direction
      Serial.println(" "); //send output data from arduino to computer to display direction and speed
      
      if (speed == "low"){ //if speed input is "low" set x value to 70
        x = 100;
        Serial.println(x); //print value of speed
        Serial.println(speed);
     } else if (speed == "med"){ //if speed input is "med" set x value to 175
         x = 175;
         Serial.println(x); //print value of speed
        Serial.println(speed);
     } else if (speed == "high"){ //if speed input is "high" set x value to 255
        x = 255;
        Serial.println(x); //print value of speed
        Serial.println(speed);
      }
      
      if (botDirection == "f")  //if the entered direction is forward
      {
        rightMotor(x);   //drive the right wheel forward
        leftMotor(x);    //drive the left wheel forward    
      }
      else if (botDirection == "b")  //if the entered direction is backward
      {
        rightMotor(-x);   //drive the right wheel forward
        leftMotor(-x);    //drive the left wheel forward     
      }
      else if (botDirection == "r")  //if the entered direction is right
      {
        rightMotor(-x); //drive the right wheel forward
        leftMotor(x);   //drive the left wheel forward       
      }
      else if (botDirection == "l") //if the entered direction is left
      {
        rightMotor(x); //drive the right wheel forward
        leftMotor(-x); //drive the left wheel forward
      }
      else if (botDirection == "stop") //if user input is stop
      {
        rightMotor(0); //turn off motor
        leftMotor(0); //turn off motor
      }  
    }
  }
  
  else
  {
    rightMotor(0); //turn the right motor off if no user input
    leftMotor(0); //turn the left motor off if no user input
  }
}
/********************************************************************************/
void rightMotor(int motorSpeed)  //function for driving the right motor
{
  if (motorSpeed > 0)           //if the motor should drive forward (positive speed)
  {
    digitalWrite(AIN1, HIGH);   //set pin 13 voltage to on
    digitalWrite(AIN2, LOW);    //set pin 12 voltage to off
  }
  else if (motorSpeed < 0)     //if the motor should drive backward (negative speed)
  {
    digitalWrite(AIN1, LOW);    //set pin 13 voltage to off
    digitalWrite(AIN2, HIGH);   //set pin 12 voltage to on
  }
  else                       //if the motor should stop
  {
    digitalWrite(AIN1, LOW);  //set pin 13 voltage to off
    digitalWrite(AIN2, LOW);  //set pin 12 voltage to off
  }
  analogWrite(PWMA, abs(motorSpeed)); //now that the motor direction is set, drive it at the entered speed
}

/********************************************************************************/
void leftMotor(int motorSpeed) //function for driving the left motor
{
  if (motorSpeed > 0)        //if the motor should drive forward (positive speed)
  {
    digitalWrite(BIN1, HIGH); //set pin 8 voltage to on
    digitalWrite(BIN2, LOW);  //set pin 9 voltage to off
  }
  else if (motorSpeed < 0)   //if the motor should drive backward (negative speed)
  {
    digitalWrite(BIN1, LOW);  //set pin 8 voltage to off
    digitalWrite(BIN2, HIGH); //set pin 9 voltage to on
  }
  else                         //if the motor should stop
  {
    digitalWrite(BIN1, LOW);  //set pin 8 voltage to off
    digitalWrite(BIN2, LOW);  //set pin 9 voltage to off
  }
  analogWrite(PWMB, abs(motorSpeed));  //now that the motor direction is set, drive it at the entered speed
}
