/*Peter Rhoades©:
Wednesday 02/04/22:
Folder Soil Transmitter RF24 Network  Node02:
Soil Transmitter RF24 Network  Node02®:
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
________________________________________________________
Sensor           Node            Array data[10]   Header
DHT22              1               0-1               1
SHT31              2               2-3               2
HDC1080            3               4-5               3
MLX906             4               6-7               4
CCS811             5               8-9               5
---------------------------------------------------------
*/
#include  <SPI.h>
#include "RF24.h"
#include <RF24Network.h>
#include <Wire.h>
#include "Adafruit_SHT31.h"
bool enableHeater = false;
uint8_t loopCnt = 0;
Adafruit_SHT31 sht31 = Adafruit_SHT31();
RF24 radio(4,5);
RF24Network network(radio); // Include the radio in the network
const uint16_t this_node = 02; // Address of this node in Octal format
const uint16_t node00 = 00; 
float data[10]; //depending on the number of sensors you want to use

void setup()
 {
 Serial.begin(9600);
 sht31.begin(0x44); // Set to 0x45 for alternate i2c addr
  Serial.print("Heater Enabled State: ");
  if (sht31.isHeaterEnabled())
    Serial.println("ENABLED");
  else
    Serial.println("DISABLED");
 radio.begin();
 network.begin(90, this_node);
 }

void loop()
 {
//loopCnt++;
data[2] = sht31.readTemperature(); 
data[3] = sht31.readHumidity();
Serial.println('\n');
Serial.println("Transmitter Node 02: ");
Serial.print("SHT31 Temperature 1 : "); Serial.println(data[2]);
Serial.print("SHT31 Humidity    2 : "); Serial.println(data[3]);
Serial.print("loopCnt: "); Serial.println(loopCnt);
RF24NetworkHeader header2(node00);
network.write(header2, &data, sizeof(data));
delay(2000);
 if (++loopCnt == 30) 
 {
    enableHeater = !enableHeater;
    sht31.heater(enableHeater);
    Serial.print("Heater Enabled State: ");
    if (sht31.isHeaterEnabled())
      Serial.println("ENABLED");
    else
      Serial.println("DISABLED");
    loopCnt = 0;
  }
}
