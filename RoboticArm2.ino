#include "HCPCA9685.h"
#define I2CAdd 0x40
HCPCA9685 HCPCA9685(I2CAdd);

const int rest_pos_L = 60;
const int rest_pos_R = 60;
const int rest_pos_E = 60;
const int rest_pos_W1 = 60;
const int rest_pos_W2 = 60;
const int rest_pos_G = 60;

int posL = rest_pos_L;
int posR = rest_pos_R;
int posE = rest_pos_E;
int posW1 = rest_pos_W1;
int posW2 = rest_pos_W2;
int posG = rest_pos_G;

int posLincr = 20;
int posRincr = 20;
int posEincr = 20;
int posW1incr = 20;
int posW2incr = 20;
int posGincr = 20;

int maxL = 180;
int minL = 10;

int maxR = 180;
int minR = 10;

int maxE = 360;
int minE = 10;

int maxW1 = 360;
int minW1 = 10;

int maxW2 = 360;
int minW2 = 10;

int maxG = 360;
int minG = 10;

int response = 3;
char val = 0;
int val_check = 0;
int start_delay = 400;

const int stepsPerRevolution = 120;
int stepDelay = 4500;
char state;

void startMotors();
void baseRotateLeft();
void baseRotateRight();
void shoulderServoForward();
void shoulderServoBackward();
void elbowServoForward();
void elbowServoBackward();
void wristServo1Backward();
void wristServo1Forward();
void wristServoCW();
void wristServoCCW();
void gripperServoBackward();
void gripperServoForward();


void setup() {
  pinMode(4,OUTPUT);
  pinMode(5,OUTPUT);
  HCPCA9685.Init(SERVO_MODE);
  Serial.begin(4800);
  delay(5000);
  startMotors();
}

void loop() {
  if(Serial.available()>0)
  {
    val = Serial.read();
    Serial.print(val);
    if (state == 'S') 
      {
        baseRotateLeft();
        delay(response);
      }
    if (state == 'O') 
      {
        baseRotateRight();
        delay(response);
      }
    if (state == 'c') 
      {
        shoulderServoForward();
        delay(response);
      }
    
    if (state == 'C') 
      {
        shoulderServoBackward();
        delay(response);
      }

    
    if (state == 'p') 
      {
        elbowServoForward();
        delay(response);
      }

    
    if (state == 'P') 
      {
        elbowServoBackward();
        delay(response);
      }


    
    if (state == 'U') 
      {
        wristServo1Backward();
        delay(response);
      }

    
    if (state == 'G') 
      {
        wristServo1Forward();
        delay(response);
      }

    if (state == 'R') 
      {
        wristServoCW();
        delay(response);
      }

    
    if (state == 'L') 
      {
        wristServoCCW();
        delay(response);
      }


    
    if (state == 'F') 
      {
        gripperServoBackward();
        delay(response);
      }

    
    if (state == 'f') 
      {
        gripperServoForward();
        delay(response);
      }

}

void baseRotateLeft() 
{
  digitalWrite(4, HIGH);
  
  for (int i = 0; i < stepsPerRevolution; i++)
  {
    digitalWrite(5, HIGH);
    delayMicroseconds(stepDelay);
    digitalWrite(5, LOW);
    delayMicroseconds(stepDelay);
  }
  delay(response); 

}
void baseRotateRight()
 {
  digitalWrite(4, LOW);
  for (int i = 0; i < stepsPerRevolution; i++)
  {
    digitalWrite(5, HIGH);
    delayMicroseconds(stepDelay);
    digitalWrite(5, LOW);
    delayMicroseconds(stepDelay);
  }
  delay(response);
}
void baseRotateRight() 
{
  digitalWrite(4, LOW);
  for (int i = 0; i < stepsPerRevolution; i++)
  {
    digitalWrite(5, HIGH);
    delayMicroseconds(stepDelay);
    digitalWrite(5, LOW);
    delayMicroseconds(stepDelay);
  }
  delay(response); 
}
void shoulderServoForward()
{
  if (posL < maxL) {
    HCPCA9685.Servo(0, posL);
    HCPCA9685.Servo(1, (maxL - posL));

    delay(response);
    Serial.println(posL);

    posL = posL + posLincr;
    posR = maxL - posL;
}

}
void shoulderServoBackward()
{
  if (posL > servo_joint_L_min_pos) {
    HCPCA9685.Servo(0, posL);
    HCPCA9685.Servo(1, (maxL - posL));

    delay(response);
    Serial.println(posL);


    posL = posL - posLincr;
    posR = maxL - posL;
}
}
void elbowServoForward()
{
  if (posE < maxE) {
    HCPCA9685.Servo(2, posE);
    delay(response);
    Serial.println(posE);

    posE = posE + posEincr;
}
}
void elbowServoBackward(){
  if (posE > servo_joint_1_min_pos) {
    HCPCA9685.Servo(2, posE);
    delay(response);
    Serial.println(posE);

    posE = posE - posEincr;

  }
}
void wristServo1Forward() {

  if (posw1 < servo_joint_2_max_pos) {
    HCPCA9685.Servo(3, posw1);
    delay(response);
    Serial.println(posw1);

    posw1 = posw1 + posw1incr;

  }


}

void wristServo1Backward() {

  if (posw1 > minW1) {
    HCPCA9685.Servo(3, posw1);
    delay(response);
    Serial.println(posw1);

    posw1 = posw1 - posw1incr;

  }

}
void wristServoCW() {

  if (posW2 > minW2) {
    HCPCA9685.Servo(4, posW2);
    delay(response);
    Serial.println(posW2);
    posW2 = posW2 - posW2incr;

  }

}

void wristServoCCW() {

  if (posW2 < maxW2) {
    HCPCA9685.Servo(4, posW2);
    delay(response);
    Serial.println(posW2);
    posW2 = posW2 + posW2incr;

  }

} 
void gripperServoForward() {

  if (posG > minG) {
    HCPCA9685.Servo(5, posG);
    delay(response); 
    Serial.println(posG);
    posG = posG - posWincr;

  }
}

void gripperServoBackward() {

  if (posG < maxG) {
    HCPCA9685.Servo(5, posG);
    delay(response);
    Serial.println(posG);
    posG = posG + posWincr;

  }

}
void startMotors() {


  if (val_check == 0) {

    delay(start_delay);

    for (Pos = 100; Pos > 10; Pos--)
    {
      HCPCA9685.Servo(3, Pos);
      delay(10);
    }

    delay(start_delay);

    //Move Wrist 1 Forward
    for (Pos = 10; Pos < 70; Pos++)
    {
      HCPCA9685.Servo(3, Pos);
      delay(10);
    }

    delay(start_delay);

    baseRotateLeft();
    delay(start_delay);


    //Move Wrist 2 Backwards
    for (Pos = 200; Pos < 380; Pos++)
    {
      HCPCA9685.Servo(4, Pos);
      delay(10);
    }

    delay(start_delay);

    val_check = 1;
  }
}
