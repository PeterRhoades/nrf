/*Peter Rhoades©:
Wednesday 02/05/22:
Folder Reciver_RF24 Network Node00 ESP32 ThingSpeak:
Reciver RF24 Network Node00 Data from Three Transmitters ESP32 ThinkSpeak®
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
& https://how2electronics.com/stm32-nrf24l01-node-with-esp32-nrf24l01-gateway/
________________________________________________________
Sensor           Node            Array data[10]   Header
DHT22              1               0-1               1
Soil               2               2-3               2
HDC1080            3               4-5               3
MLX906             4               6-7               4
CCS811             5               8-9               5
---------------------------------------------------------
*/
// Node00
#include <RF24.h>
#include <RF24Network.h>
#include <SPI.h>
#include <Wire.h>
#include <WiFi.h>
#include "ThingSpeak.h"
RF24 radio(4,5);//ESP32 nRF24 Connections
RF24Network network(radio); // Include the radio in the network
  const uint16_t this_node = 00; // Address of our node in Octal format
  float data[12]; // number of sensors
  const char* ssid = "VM6535101";   // your network SSID (name) 
  const char* password = "pzpt3DvVssfj";   // your network password
WiFiClient  client;
  unsigned long myChannelNumber = 1696082;
  const char * myWriteAPIKey = "7RT5K2HX7CV76MOI";
  const long sendTime = 8000;// Send to ThingSpeak:
  long rememberTime=0;

float hdc1080T;
float hdc1080H;
float SHT31T;
float SHT31H;
float dht22T;
float dht22H;
float mlx90614A;
float mlx90614O;
float ccs811co2;
float ccs811tvoc;
int DL = 1000;

void setup()
 {
 Serial.begin(9600);
   WiFi.mode(WIFI_STA);   
   ThingSpeak.begin(client);
   SPI.begin(); 
 radio.begin();
 network.begin(90, this_node);
 wificonnect();
 }

void wificonnect()
 {
  WiFi.begin("VM6535101", "pzpt3DvVssfj");
  Serial.println(".....Conneting to Home WiFi.....");
  Serial.println();
  while(WiFi.status() != WL_CONNECTED){
  Serial.print("...");
  delay(500);  
 }
    Serial.println(".....Connected to Home WiFi.....");  //Serial.println ("[VM6535101]--[pzpt3DvVssfj]");// This line will execute if your device is connected to Access Pass
    Serial.println();
    Serial.print("ESP32 IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.println();
 }

void loop()
 {
  static int count = 1;
  static int sent = 1;
network.update();
while ( network.available() ) // Is there any incoming data?
{ 
RF24NetworkHeader header;
network.read(header, &data, sizeof(data)); // Read the incoming data
 
if (header.from_node == 01) //Header Transmitter 1:
{
 Serial.print('\n');
 Serial.print("Count = ");  
 Serial.println(count);
 count++; 
    dht22T = data[0];
    dht22H = data[1];
 Serial.print('\n');
 Serial.println("Received From Transmitter Node 01: ");
 Serial.print("DHT22 Temperature  1: "); Serial.print(data[0]); Serial.println("°c");
 Serial.print("DHT22 Humidity     2: "); Serial.print(data[1]); Serial.println("%");
   
 }
if (header.from_node == 02) //Header Transmitter 2:
 {
 Serial.print('\n');
 Serial.print("Count = ");  
 Serial.println(count);
 count++; 
 SHT31T = data[2];
 SHT31T = data[3];
 Serial.print('\n');
 Serial.println("Received From Transmitter Node 02: "); 
 Serial.print("SHT 31 Temperature 1: "); Serial.println(data[2]);
 Serial.print("SHT 31 Humidity    2: "); Serial.println(data[3]);
    
 }  
if (header.from_node == 03) //Header Transmitter 3:
 {
 Serial.print('\n');
 Serial.print("Count = ");  
 Serial.println(count);
 count++; 
 hdc1080T = data[4];
 hdc1080H = data[5];
 Serial.print('\n');
 Serial.println("Received From Transmitter Node 03: ");
 Serial.print("HDC1080 Temperature  1: "); Serial.print(data[4]); Serial.println("°c");
 Serial.print("HDC1080 Humidity     2: "); Serial.print(data[5]); Serial.println("%");
    
 }
 if (header.from_node == 04) //Header Transmitter 4:
 {
 Serial.print('\n');
 Serial.print("Count = ");  
 Serial.println(count);
 count++; 
 mlx90614A = data[6];
 mlx90614O = data[7];
 Serial.print('\n');
 Serial.println("Received From Transmitter Node 04: ");
 Serial.print("MLX90614 Ambient Temperature  1: "); Serial.print(data[6]); Serial.println("°c");
 Serial.print("MLX90614 Object Temperature   2: "); Serial.print(data[7]); Serial.println("°c");
    
 }
 if (header.from_node == 05) //Header Transmitter 5:
 {
 Serial.print('\n');
 Serial.print("Count = ");  
 Serial.println(count);
 count++; 
 ccs811co2 = data[8];
 ccs811tvoc = data[9];
 Serial.print('\n');
 Serial.println("Received From Transmitter Node 05: ");
 Serial.print("CCS811 CO2    1: "); Serial.print(data[8]); Serial.println("ppm");
 Serial.print("CCS811 TVOC   2: "); Serial.println(data[9]); 
    
 }
 if (header.from_node == 06) //Header Transmitter 5:
 {
 Serial.print('\n');
 Serial.print("Count = ");  
 Serial.println(count);
 count++; 
 data[10];
 data[11];
 Serial.print('\n');
 Serial.println("Received From Transmitter Node 06: ");
 Serial.print("Test    1: "); Serial.print(data[10]); Serial.println("ppm");
 Serial.print("Test    2: "); Serial.println(data[11]); 
    
 }
if( (millis()- rememberTime) >= sendTime)
 {   
 Serial.print('\n');
 Serial.println("...........................................");
 Serial.print("Send data Counter = "); Serial.println(sent);
 sent++; 
 ThingSpeak.setField(1, hdc1080T);
 ThingSpeak.setField(2, hdc1080H);
 ThingSpeak.setField(3, dht22T);
 ThingSpeak.setField(4, dht22H);
 ThingSpeak.setField(5, ccs811co2);
 ThingSpeak.setField(6, ccs811tvoc);
 ThingSpeak.setField(7, mlx90614A);
 ThingSpeak.setField(8, mlx90614O);
 int http = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

 if(http == 200)
 {
 Serial.print("Return Code = ");
 Serial.print(http);
 Serial.println(" Channel Data Successfully Sent");
 Serial.println("...........................................\n");
 }else{
 Serial.println("Problem updating channel. HTTP error code " + String(http));
 }
  rememberTime=millis();// remember Current millis() time
 } 
}
}

 
