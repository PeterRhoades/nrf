/*Peter Rhoades©:
Wednesday 02/04/22:
Folder HDC1080 Transmitter RF24 Network Node03:
Transmitter RF24 Network  Node01®:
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
#include "ClosedCube_HDC1080.h" //HDC1080 Temperature & Humidity:
ClosedCube_HDC1080 hdc1080;
RF24 radio(7,8);
RF24Network network(radio); // Include the radio in the network
const uint16_t this_node = 03; // Address of this node in Octal format
const uint16_t node00 = 00; 
float data[10]; //depending on the number of sensors you want to use

void setup()
 {
 Serial.begin(9600);
 hdc1080.begin(0x40);
 radio.begin();
 network.begin(90, this_node);
 }

void loop()
 {
data[4] = hdc1080.readTemperature();
data[5] = hdc1080.readHumidity();
Serial.print('\n');
Serial.println("Transmitter Node 03: "); 
Serial.print("HDC1080 Temperature 1:  "); Serial.print(data[4]); Serial.println("°c");
Serial.print("HDC1080 Humidity    2:  "); Serial.print(data[5]); Serial.println("%");
RF24NetworkHeader header3(node00);
network.write(header3, &data, sizeof(data));
delay(4000);
 }
