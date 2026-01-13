/*Peter Rhoades©:
Wednesday 02/04/22:
Folder Transmitter_1_Header_15:
Transmitter 1  Header 15®:
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
*/

#include  <SPI.h>
#include "RF24.h"
RF24 radio(7,8);
const byte address[6] = "00032";
float data[3] = {15, 0, 0};// depending on the number of sensors you want to use: 4 to 3
int sensorPin = A0; 
int sensorPin1 = A1; 

void setup()
 {
 Serial.begin(9600);
 radio.begin();
 radio.openWritingPipe(address);
 }

void loop()
 {
data[0]; //Code to Identify the Transmitter 434: 
data[1] = analogRead(sensorPin); 
data[2] = analogRead(sensorPin1); 
Serial.println('\n');
Serial.print("Array [0] Transmitter 1 Header "); Serial.println(data[0]);
Serial.print("Soil Moisture Sensor 1 : "); Serial.println(data[1]);
Serial.print("Soil Moisture Sensor 2 : "); Serial.println(data[2]);
radio.write( data, sizeof(data) );
delay(60000);
 }
