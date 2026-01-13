/*Peter Rhoades©:
Wednesday 02/05/22:
Folder Reciver_nRF_Header_ESP32_ThinkSpeak:
Reciver nRF Data from Three Transmitters ESP32 ThinkSpeak®
Code Adapted from https://www.electroniclinic.com/nrf24l01-multiple-transmitters-and-single-receiver-for-sensor-monitoring-using-arduino/
& https://how2electronics.com/stm32-nrf24l01-node-with-esp32-nrf24l01-gateway/
*/

#include <WiFi.h>
#include "ThingSpeak.h"
#include  <SPI.h>
#include "RF24.h"
RF24 radio(4,5);//ESP32
const byte address[6] = "00032";
float data[3]; //Depending on Number of Data Entry Points:
  const char* ssid = "VM6535101";   // your network SSID (name) 
  const char* password = "pzpt3DvVssfj";   // your network password
  WiFiClient  client;
  unsigned long myChannelNumber = 1696082;
  const char * myWriteAPIKey = "7RT5K2HX7CV76MOI";
  const long onDuration = 4000;// ON time for LED
  long rememberTime=0;
int sht31T;
int sht31H;
int soilA;
int soilB;
int dht22T;
int dht22H;

void setup()
 {
 Serial.begin(9600);
   WiFi.mode(WIFI_STA);   
   ThingSpeak.begin(client); 
 radio.begin();
 radio.openReadingPipe(1,address);
 radio.startListening();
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
 if ( radio.available() )
 {
 radio.read(data, sizeof(data));
 
if (data[0] == 20) //Header Transmitter 2:
 {
 Serial.print('\n');
 Serial.print("Transmitter 2 Header: "); Serial.println(data[0]);
 Serial.print("SHT31 Temperature  1: "); Serial.print(data[1]); Serial.println("°c");
 Serial.print("SHT31 Humidity     2: "); Serial.print(data[2]); Serial.println("%");
    sht31T = data[1];
    sht31H = data[2];
 }
if (data[0] == 15) //Header Transmitter 1:
 {
 Serial.print('\n');
 Serial.print("Transmitter 1 Header:  "); Serial.println(data[0]);
 Serial.print("Soil Moisture Sensor 1 "); Serial.println(data[1]);
 Serial.print("Soil Moisture Sensor 2 "); Serial.println(data[2]);
    soilA = data[1];
    soilB = data[2];
 }  
if (data[0] == 10) //Header Transmitter 3:
 {
 Serial.print('\n');
 Serial.print("Transmitter 3 Header: "); Serial.println(data[0]);
 Serial.print("DHT22 Temperature  1: "); Serial.print(data[1]); Serial.println("°c");
 Serial.print("DHT22 Humidity     2: "); Serial.print(data[2]); Serial.println("%");
    dht22T = data[1];
    dht22H = data[2];
 }
if( (millis()- rememberTime) >= onDuration)
 {   
 Serial.print('\n');
 Serial.println("Send data");
 ThingSpeak.setField(1, sht31T);
 ThingSpeak.setField(2, sht31H);
 ThingSpeak.setField(3, dht22T);
 ThingSpeak.setField(4, dht22H);
 ThingSpeak.setField(5, soilA);
 ThingSpeak.setField(6, soilB);
 int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

 if(x == 200)
 {
 Serial.println("Channel update successful.");
 }else{
 Serial.println("Problem updating channel. HTTP error code " + String(x));
 }
  rememberTime=millis();// remember Current millis() time
 } 
}
}

 
