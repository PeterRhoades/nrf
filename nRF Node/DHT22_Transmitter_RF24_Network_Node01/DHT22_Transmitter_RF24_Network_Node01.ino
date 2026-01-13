/*Peter Rhoades©:
Wednesday 02/04/22:
Folder DHT22 Transmitter RF24 Network Node01:
Transmitter RF24 Network  Node01®:
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
_________________________________________________________
Sensor           Node            Array data[10]   Header
DHT22              1               0-1               1
Soil               2               2-3
HDC1080            3               4-5
MLX906             4               6-7
CCS811             5               8-9
----------------------------------------------------------
*/

#include  <SPI.h>
#include "RF24.h"
#include <RF24Network.h>
#include "DHTesp.h"
DHTesp dht;
RF24 radio(7,8);
RF24Network network(radio); // Include the radio in the network
const uint16_t this_node = 01; // Address of this node in Octal format
const uint16_t node00 = 00; 
float data[10]; //depending on the number of sensors you want to use

void setup()
 {
 Serial.begin(9600);
 dht.setup(5, DHTesp::DHT22); // Connect DHT sensor to 5
 radio.begin();
 network.begin(90, this_node);
 }

void loop()
 {
float Temp = dht.getTemperature();
float Hum = dht.getHumidity();
data[0] = Temp;
data[1] = Hum;
Serial.print('\n');
Serial.println("Transmitter Node 01: "); 
Serial.print("DHT22 Temperature 1:  "); Serial.print(data[0]); Serial.println("°c");
Serial.print("DHT22 Humidity    2:  "); Serial.print(data[1]); Serial.println("%");
RF24NetworkHeader header1(node00);
network.write(header1, &data, sizeof(data));
delay(4000);
 }
