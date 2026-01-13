/*Peter Rhoades©:
Wednesday 02/04/22:
Folder Transmitter 3 Header 10:
Transmitter 1  Header 10®:
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
*/

#include  <SPI.h>
#include "RF24.h"
#include "DHTesp.h"
DHTesp dht;
RF24 radio(7,8);
const byte address[6] = "00032";
float data[3] = {10, 0, 0}; // depending on the number of sensors you want to use

void setup()
 {
 Serial.begin(9600);
 dht.setup(5, DHTesp::DHT22); // Connect DHT sensor to 5
 radio.begin();
 radio.openWritingPipe(address);
 }

void loop()
 {
data[0];  // code to identify the transmitter. 
data[1] = dht.getTemperature();
data[2] = dht.getHumidity();
Serial.print('\n');
Serial.print("Transmitter 3 Header: "); Serial.println(data[0]);
Serial.print("DHT22 Temperature 1:  "); Serial.print(data[1]); Serial.println("°c");
Serial.print("DHT22 Humidity    2:  "); Serial.print(data[2]); Serial.println("%");
radio.write( data, sizeof(data) );
delay(4000);
 }
