/*                          
NANONANO_Boat_Motor_Transmitter_No_Printer_Ver1_2:
Folder NANO_Boat_Motor_Transmitter_No_Printer_Ver1_2:
                             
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

int Magbutton = 6;// connect output to push button
int val = 0; // push value from pin 6
int MagOn = 0;//Magnet ON
int Magpush = 0;//push status pushed

const float ver = 1.2; //Version Number Variable:


void setup() {
  Serial.begin(9600);
  //Serial.println("In Setup");
  Wire.begin();
  radio.begin();
  radio.openWritingPipe(address);
  pinMode(SWL, INPUT_PULLUP);
  pinMode(Magbutton, INPUT_PULLUP); //pbuttonPin
  }

void loop() 
 {
  delay(50); //Changed 50 to 200
 
 if (analogRead(A0) <450) //Joystick forward:
  {
  int forward = (analogRead(A0));
  data[0] = 15; //Code to Identify the data[?] = 15: 
  //Serial.print(data[0]);
  data[1] = map(analogRead(A0), 450, 70, 0, 265); 
   if (data[1] > 255)
   {
    data[1] = 255;
   }
   radio.write( data, sizeof(data) );
   }
 if (analogRead(A0) > 585) //Joystick Reverse: 
  {
  int reverse = (analogRead(A0));
  data[0] = 20; //Code to Identify the data[?] = 20: 
  data[1] = map(analogRead(A0), 585, 1024, 0, 265);
   if (data[1] > 255)
   {
    data[1] = 255;
   }
   radio.write( data, sizeof(data) );
   }
 if (digitalRead(SWL) == LOW) //Top Button Clossed Serial.print(digitalRead(SW_pin))
  {
 data[0] = 7;
 data[1] = 0; 
 radio.write( data, sizeof(data) );
  }

 val = digitalRead(Magbutton);// read the push button value
 
 if(val == HIGH && MagOn == LOW){
  Magpush = 1-Magpush;
   //delay(100);
    }    
MagOn = val;
 if(Magpush == HIGH){
  data[0] = 12; //Code to Identify the data[?] = 11:
  radio.write( data, sizeof(data) );
  }else{
  data[0] = 11; //Code to Identify the data[?] = 12:
  radio.write( data, sizeof(data) );
 }     
//delay(100);
}
