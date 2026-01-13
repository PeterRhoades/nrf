/*
NANO Boat Servo Reciver Ver1.1:
Folder NANO_Boat_Servo_Reciver_Ver6.1:
Nano Board to nRF Transceiver, Connected Servo:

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
  Pin 2&6 Avalible
*/
#include <Servo.h>
 Servo myservo;
  #include  <SPI.h>
   #include "RF24.h"
    #include <Wire.h>
     float data[4] = {0, 0, 0, 0}; //Data Array to be Sent:
    RF24 radio(7,8);
   const byte address[6] = "00192";
  int i = 90; //Servos Variable Center Position -> 90°:
 int servoPin = 3; 
const float ver = 7; //Version Number Variable:

void setup()
{
 Serial.begin(9600);
  Serial.println("In Setup");
   radio.begin();
    radio.openReadingPipe(1,address);
     radio.startListening();
    Wire.begin();
   myservo.attach(servoPin, 570, 2540);
  myservo.write(i); //Move Servos to Center Position -> 90°:
 nRF24();
  }
 void nRF24()
 {
  Serial.println("nRF Tranciver"); 
  Serial.println("1 = GRN  Black");   
  Serial.println("2 = 3.3v Red");
  Serial.println("3 = CE   Pin 7  Blue");
  Serial.println("4 = CSN  Pin 8  Breen");
  Serial.println("5 = SCK  Pin 13 Yellow");
  Serial.println("6 = MOSI Pin 11 White");
  Serial.println("7 = MISO Pin 12 Orange");
  Serial.println(" _______________________");
  Serial.println("| 1 | 2 |              |");
  Serial.println("| 3 | 4 |              |");
  Serial.println("| 5 | 6 |              |");
  Serial.println("|_7_|___|______________|");
  Serial.println("A0  Right=0 Center=505 Left=1027\n");
  Serial.print("NANO Boat Rudder Reciver Ver:"); Serial.print (ver, 1); Serial.println("\n");
 }

void loop()
 {
 if ( radio.available() )
 {
 radio.read(data, sizeof(data));
 
if (data[0] == 30) 
 {
   Serial.print(data[0]);
    i = i + 10;
     if (i > 165)
      {
       i = 165;
      }
     Serial.print("  ");
    Serial.print(i);
    myservo.write(i);
   Serial.print(" Right ");
  Serial.println("Reciver  ");
 }
if (data[0] == 25) 
 {
  Serial.print(data[0]);
   i = i - 10;
    if (i < 30)
     {
      i = 30;
      }
     Serial.print("  ");
    Serial.print(i);
    myservo.write(i);
   Serial.print(" Left ");
  Serial.println("Reciver  ");
 }
  if (data[0] == 3)
 {  
  Serial.print(data[0]);
   i = 90;
     Serial.print("  ");
      Serial.print(i);
      myservo.write(i);
     Serial.print(" 90°");
    Serial.println(" Center Rudder Reciver");
   }
  }
 }

 
 
