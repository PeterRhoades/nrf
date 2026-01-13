/*
MEGA_Truck_Motor_Stearing_Reciver_Ver1_0:
Folder MEGA_Truck_Motor_Stearing_Reciver_Ver1_0:
Nano Board to nRF Transceiver, Connected to L298N Motor Drive.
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
#include <Servo.h>
 Servo myservo;
#include  <SPI.h>
#include "RF24.h"
#include <Wire.h>
float data[4] = {0, 0, 0, 0}; //[0] = Foward, Reverse, Stop:
RF24 radio(7,8);               //[1] = PWM Foward & Reverse:
const byte address[6] = "00092"; //Pipe Number same as nRF Sender:
const float ver = 1.0; //Version Number Variable:
 int i = 90; //Servos Variable Center Position -> 90°:
 int servoPin = 9; //Boat & Truck:
// Motor A Right connections
int enA = 3;
int in1 = 5;
int in2 = 6;

void setup()
{
  Serial.begin(9600);
  Serial.println("In Setup");
 radio.begin();
 radio.openReadingPipe(1,address);
 radio.startListening();
  Wire.begin();
 pinMode(enA, OUTPUT); //Set all the motor control pins to outputs:
 pinMode(in1, OUTPUT);
 pinMode(in2, OUTPUT);
  digitalWrite(in1, LOW); //Turn off motors - Initial State:
  digitalWrite(in2, LOW);
    myservo.attach(servoPin, 570, 2540);
    myservo.write(i); //Move Servos to Center Position -> 90°:
  nRF24();
  }
 void nRF24()
 {
  Serial.println("nRF Tranciver to MEGA"); 
  Serial.println("1 = GRN  Black");   
  Serial.println("2 = 3.3v Red");
  Serial.println("3 = CE   Pin 7  Blue");
  Serial.println("4 = CSN  Pin 8  Breen");
  Serial.println("5 = SCK  Pin 52 Yellow");
  Serial.println("6 = MOSI Pin 51 White");
  Serial.println("7 = MISO Pin 50 Orange");
  Serial.println(" _______________________");
  Serial.println("| 1 | 2 |              |");
  Serial.println("| 3 | 4 |              |");
  Serial.println("| 5 | 6 |              |");
  Serial.println("|_7_|___|______________|");
  Serial.println("A0 Foward=0 Center=512 Back=1023\n");
  Serial.print("MEGA Truck Motor & Stearing Reciver Ver:"); Serial.print (ver, 1); Serial.println("\n");
 }

void loop()
{
 if ( radio.available() )
 {
 radio.read(data, sizeof(data));
 
if (data[0] == 15) //Data Header Forward Direction:
  {
   Serial.print(data[0]);
   Serial.print(" Forward = ");
   Serial.print(data[1]); //Speed PWM Motor, data[1] = 0 to 255:
   Serial.println(" Received");
   analogWrite(enA, data[1]); //Send Speed data[1] PWM to Motor:
 digitalWrite(in1, HIGH);
 digitalWrite(in2, LOW);
  }
if (data[0] == 20) //Reverse:
  {
   Serial.print(data[0]);
   Serial.print("  Reverse ");
   Serial.print(data[1]); //Speed PWM Motor, data[2] = 0 to 255:
   Serial.println(" Received");
   analogWrite(enA, data[1]); //Send Speed data[2] PWM to Motor:
 digitalWrite(in1, LOW);
 digitalWrite(in2, HIGH);
  }
if (data[0] == 7)////STOP!!!!!
  {
   analogWrite(enA, data[1]);
   digitalWrite(in1, LOW);
   digitalWrite(in2, LOW);
   Serial.print(data[0]);
   Serial.print(" Stop ");
   Serial.print(data[1]);
   Serial.println (" Received"); 
 }
if (data[2] == 25)
 {
  Serial.print(data[2]);
   i = i - 25;
    if (i < 15) //(i < 40) = 40 Boat Rudder:||(i < 15) = 15 Truck
     {
      i = 20;
      }
     Serial.print("  ");
    Serial.print(i); Serial.print("°");
    myservo.write(i);
   Serial.print(" Left ");
  Serial.println("Received  ");
 }
if (data[2] == 30)
{
  Serial.print(data[2]);
    i = i + 25;
     if (i > 170) //(i > 145) = 145 Boat Rudder:||(i > 170) = 170 Truck
      {
       i = 170;
      }
     Serial.print("  ");
    Serial.print(i); Serial.print("°");
    myservo.write(i);
   Serial.print(" Right ");
  Serial.println("Received  ");
}
if (data[2] == 3)
 {  
  Serial.print(data[2]);
   i = 90;
     Serial.print("  ");
      Serial.print(i);
      myservo.write(i);
     Serial.print("°");
    Serial.println(" Center Stearing Received");
 }
 }
}
