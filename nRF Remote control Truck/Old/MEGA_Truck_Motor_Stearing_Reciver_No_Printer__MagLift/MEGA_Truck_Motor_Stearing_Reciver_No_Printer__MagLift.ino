/*  UNO_Boat_Motor_Stearing_Reciver_No_Printer
 *   
  nRF Tranciver 
  1 = GRN  Black   
  2 = 3.3v Red
  3 = CE   Pin 7  Blue
  4 = CSN  Pin 8  Breen
  5 = SCK  Pin 13 Yellow
  6 = MOSI Pin 11 White
  7 = MISO Pin 12 Orange
   _______________________
  | 1 | 2 |              |
  | 3 | 4 |              | 
  | 5 | 6 |              |
  |_7_|___|______________|
*/


#include <Servo.h> //Servo library: 
#include  <SPI.h>
#include "RF24.h"
#include <Wire.h>
Servo myservo;
float data[4] = {0, 0, 0, 0}; //[0]=Foward, Reverse, Stop [1]=PWM Foward & Reverse [2]=Rudder Left-Right-90°:
RF24 radio(7,8);               
const byte address[6] = "00092"; //Pipe Number same as nRF Sender:
int servoPin = 9; //Servo Pin:
int i = 90; //Servos Variable Center Position -> 90°:
int d = 15; //Servos Move  (d°) Number of Deg:
// Motor Control Pins:
int enA = 3;
int in1 = 5;
int in2 = 6;
int maGpin = 11;

void setup(){
Serial.begin(9600);
 radio.begin();
  radio.openReadingPipe(1,address);
   radio.startListening();
    Wire.begin();
pinMode(enA, OUTPUT); //Set All Motor Control Pins OUTPUT:
 pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
   digitalWrite(in1, LOW); //Turn Off Motors (Initial State):
    digitalWrite(in2, LOW);
myservo.attach(servoPin, 570, 2540);
 myservo.write(i); //Move Servos to Center Position -> 90° 
pinMode (maGpin, OUTPUT);
digitalWrite(maGpin, LOW);
}
 
void loop()
{
 if ( radio.available()) //Wait For Radio
 {
 radio.read(data, sizeof(data));
 
if (data[0] == 15) //Data Header Forward:
{
analogWrite(enA, data[1]); //data[1] = PWM to Motor:
 digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
}

if (data[0] == 20) //Data Header Reverse:
{
 analogWrite(enA, data[1]); //data[2] = PWM to Motor:
  digitalWrite(in1, LOW);
   digitalWrite(in2, HIGH);
}

if (data[0] == 7) //Safety STOP!!!!!
{
 digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
}

if (data[2] == 25) //Data Header Left:
 {
  i = i - d; //Subtract d° from Servo:
if (i < 15) //Servo Rudder Maximum Left Rudder:
 {
  i = 15; //Limit Servo Rudder:
 }
 myservo.write(i); //Move Servo Rudder d° Left:
}

if (data[2] == 30) //Data Header Right:
 {
  i = i + d; //Add d° to Servo:
if (i > 170) //Servo Rudder Maximum Deg Right Rudder:
 {
  i = 170; //Limit Servo Rudder:
  }
 myservo.write(i); //Move Servo Rudder d° Right:
}

if (data[2] == 3) //Data Header 90°:
 {  
  i = 90;
  myservo.write(i); //Move Servo Rudder 90°:
  digitalWrite(maGpin, LOW);
  }
  
if (data[0] == 11) //Data Header Forward:
 {
  digitalWrite(maGpin, HIGH);
 }

if (data[0] == 12) //Data Header Forward:
 {
  digitalWrite(maGpin, LOW);
  }
 }
}

 
