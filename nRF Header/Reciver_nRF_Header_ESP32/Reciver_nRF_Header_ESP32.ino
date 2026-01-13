/*Peter Rhoades©:
Wednesday 02/04/22:
Folder Reciver_nRF_Header_ESP32:
Reciver nRF Data from Three Transmitters®
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
*/

#include  <SPI.h>
#include "RF24.h"
RF24 radio(4,5);//esp32
const byte address[6] = "00032";
float data[3]; //Depending on Number of Data Entry Points:

void setup()
 {
 Serial.begin(9600);
 Serial.println('\n');
 Serial.println("Reciver nRF Data from Three Transmitters");
 Serial.println('\n');
 delay(2000);
 radio.begin();
 radio.openReadingPipe(1,address);
 radio.startListening();
 }

void loop()
 {
 if ( radio.available() )
 {
 radio.read(data, sizeof(data));
 
if (data[0] == 20) //Header Transmitter 2:
 {
 Serial.print('\n');
 Serial.print("Transmitter 2 Header: "); Serial.println(data[0]);
 Serial.print("SHT31 Temperature  1: "); Serial.print(data[1]); Serial.println("°c");
 Serial.print("SHT31 Humidity     2: "); Serial.print(data[2]); Serial.println("%");
 }
if (data[0] == 15) //Header Transmitter 1:
 {
 Serial.print('\n');
 Serial.print("Transmitter 1 Header:  "); Serial.println(data[0]);
 Serial.print("Soil Moisture Sensor 1 "); Serial.println(data[1]);
 Serial.print("Soil Moisture Sensor 2 "); Serial.println(data[2]);
 }
if (data[0] == 10) //Header Transmitter 1:
 {
 Serial.print('\n');
 Serial.print("Transmitter 3 Header: "); Serial.println(data[0]);
 Serial.print("DHT22 Temperature  1: "); Serial.print(data[1]); Serial.println("°c");
 Serial.print("DHT22 Humidity     2: "); Serial.print(data[2]); Serial.println("%");
 }
}
 }
