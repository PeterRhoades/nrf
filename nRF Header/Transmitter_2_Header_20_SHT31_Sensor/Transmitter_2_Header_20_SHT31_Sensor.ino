/*Peter Rhoades©:
Wednesday 02/04/22:
Folder Transmitter_2_Header_20:
Transmitter 1  Header 20®:
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
*/

#include  <SPI.h>
#include "RF24.h"
#include <Arduino.h>
#include <Wire.h>
#include "Adafruit_SHT31.h"
RF24 radio(7,8);
const byte address[6] = "00032";
float data[3] = {20, 0, 0}; // depending on the number of sensors you want to use
Adafruit_SHT31 sht31 = Adafruit_SHT31();


void setup()
 {
 Serial.begin(9600);
 Serial.println("SHT31 test");
 sht31.begin(0x44);
 radio.begin();
 radio.openWritingPipe(address);
 }

void loop()
 {
data[0];  //Code to Identify the Transmitter 231: 
data[1] = sht31.readTemperature();;
data[2] = sht31.readHumidity();;
Serial.print('\n');
Serial.print("Transmitter 2 Header: "); Serial.println(data[0]);
Serial.print("SHT31 Temperature  1: "); Serial.print(data[1]); Serial.println("°c");
Serial.print("SHT31 Humidity     2: "); Serial.print(data[2]); Serial.println("%");
radio.write( data, sizeof(data) );
delay(2000);
 }
