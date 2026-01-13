/*Peter Rhoades©:
Wednesday 02/04/22:
Folder MLX90614 Transmitter RF24 Network Node04:
Transmitter RF24 Network  Node01®:
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
_______________________________________________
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
#include <Adafruit_MLX90614.h>  //MLX90614 Ambient Temperature & Object Temperature:
Adafruit_MLX90614 mlx = Adafruit_MLX90614();
RF24 radio(7,8);
RF24Network network(radio); // Include the radio in the network
const uint16_t this_node = 04; // Address of this node in Octal format
const uint16_t node00 = 00; 
float data[10]; //depending on the number of sensors you want to use

void setup()
 {
 Serial.begin(9600);
 mlx.begin();
 radio.begin();
 network.begin(90, this_node);
 }

void loop()
 {
data[6] = mlx.readAmbientTempC();
data[7] = mlx.readObjectTempC();
Serial.print('\n');
Serial.println("Transmitter Node 04: "); 
Serial.print("MLX90614 Ambient Temperature 1:  "); Serial.print(data[6]); Serial.println("°c");
Serial.print("MLX90614 Object Temperature  2:  "); Serial.print(data[7]); Serial.println("%");
RF24NetworkHeader header4(node00);
network.write(header4, &data, sizeof(data));
delay(4000);
 }
