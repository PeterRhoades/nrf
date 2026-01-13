/*                          
NANO_Truck_Motor_Transmitter_Ver1_1:
Folder NANO_Truck_Motor_Transmitter_Ver1_1:
                             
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

#include <Wire.h>
#include  <SPI.h>
#include "RF24.h"
const byte address[6] = "00092";
float data[4] = {0, 0, 0, 0};
RF24 radio(7,8);
int SWL = 4;
const float ver = 1.1; //Version Number Variable:


void setup() {
  Serial.begin(9600);
  Serial.println("In Setup");
  Wire.begin();
  radio.begin();
  radio.openWritingPipe(address);
  pinMode(SWL, INPUT_PULLUP);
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
  Serial.println("A0 Foward=0 Center=512 Back=1023\n");
  Serial.print("NANO Truck Motor Transmitter Ver:"); Serial.print (ver, 1); Serial.println("\n");
 }
 
void loop() 
 {
  delay(50);
 
 if (analogRead(A0) <450) //Joystick forward:
  {
  int forward = (analogRead(A0));
  data[0] = 15; //Code to Identify the data[?] = 15: 
  Serial.print(data[0]);
  data[1] = map(analogRead(A0), 450, 0, 0, 255); 
   radio.write( data, sizeof(data) );
   Serial.print ("  A0 MSG = "); Serial.print (forward); Serial.print ("  Mapped MSG= "); Serial.print (data[1]);
   Serial.println("  Sent");
  }
 if (analogRead(A0) > 585) //Joystick Reverse: 
  {
  int reverse = (analogRead(A0));
  data[0] = 20; //Code to Identify the data[?] = 20: 
  Serial.print(data[0]);
  data[1] = map(analogRead(A0), 585, 1024, 0, 255);
   radio.write( data, sizeof(data) );
   Serial.print ("  A0 MSG = "); Serial.print (reverse); Serial.print ("  Mapped MSG= "); Serial.print(data[2]);
   Serial.println("  Sent");
  }
 if (digitalRead(SWL) == LOW) //Top Button Clossed Serial.print(digitalRead(SW_pin))
  {
 data[0] = 7;
 data[1] = 7; 
 data[2] = 7;
  radio.write( data, sizeof(data) );
   Serial.print(data[1]);Serial.print(" ");
    Serial.print(data[2]);Serial.print(" ");
   Serial.print (" = Button Left "); Serial.print (digitalRead(SWL));
  Serial.println("  Sent");
 }
}
