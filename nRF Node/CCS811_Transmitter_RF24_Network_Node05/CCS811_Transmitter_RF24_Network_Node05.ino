/*Peter Rhoades©:
Wednesday 02/04/22:
Folder CCS811 Transmitter RF24 Network Node05:
Transmitter RF24 Network  Node05®:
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
#include "Adafruit_CCS811.h"
Adafruit_CCS811 ccs;
RF24 radio(7,8);
RF24Network network(radio); // Include the radio in the network
const uint16_t this_node = 05; // Address of this node in Octal format
const uint16_t node00 = 00; 
float data[10]; //depending on the number of sensors you want to use

void setup()
 {
 Serial.begin(9600);
  ccs.begin();
  delay (1000);
 radio.begin();
 network.begin(90, this_node);
 }

void loop()
 {
  if(ccs.available())
 {
ccs.readData();
data[8] = ccs.geteCO2();
data[9] = ccs.getTVOC();
Serial.print('\n');
Serial.println("Transmitter Node 05: "); 
Serial.print("CCS811 CO2     1: "); Serial.print(data[8]); Serial.println("ppm");
Serial.print("CCS811 TVOC    2: "); Serial.println(data[9]); 
RF24NetworkHeader header5(node00);
network.write(header5, &data, sizeof(data));
delay(4000);
 }
}
