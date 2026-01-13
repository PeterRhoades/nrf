/*Peter Rhoades©:
Wednesday 02/04/22:
Folder Soil Transmitter RF24 Network  Node02:
Soil Transmitter RF24 Network  Node02®:
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
________________________________________________________
Sensor           Node            Array data[10]   Header
DHT22              1               0-1               1
Soil               2               2-3               2
HDC1080            3               4-5               3
MLX906             4               6-7               4
CCS811             5               8-9               5
---------------------------------------------------------
*/
#include  <SPI.h>
#include "RF24.h"
#include <RF24Network.h>
RF24 radio(7,8);
RF24Network network(radio); // Include the radio in the network
const uint16_t this_node = 02; // Address of this node in Octal format
const uint16_t node00 = 00; 
float data[10]; //depending on the number of sensors you want to use
int sensorPin = A0; 
int sensorPin1 = A1; 

void setup()
 {
 Serial.begin(9600);
 radio.begin();
 network.begin(90, this_node);
 }

void loop()
 {
data[2] = analogRead(sensorPin); 
data[3] = analogRead(sensorPin1); 
Serial.println('\n');
Serial.println("Transmitter Node 02: ");
Serial.print("Soil Moisture Sensor 1 : "); Serial.println(data[2]);
Serial.print("Soil Moisture Sensor 2 : "); Serial.println(data[3]);
RF24NetworkHeader header2(node00);
network.write(header2, &data, sizeof(data));
delay(4000);
 }
