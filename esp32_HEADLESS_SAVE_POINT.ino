#include <WiFi.h>
#define wf WiFi
#define wfc WiFiClient
#define wfs WiFiServer
//raboti samo na lokalna mrezha
String command = "", currentLine = "";
char c;
int RELAY1 = 13, RELAY2 = 12;
bool relay1State = true, relay2State = true;

wfs server(80);
unsigned long CT = millis();
unsigned long PT = 0;
const long timeout = 2000;

void setup() {
  Serial.begin(115200);
  pinMode(RELAY1, OUTPUT);
  digitalWrite(RELAY1, relay1State);                   //go gasi prvoto rele
  pinMode(RELAY2, OUTPUT);
  digitalWrite(RELAY2, relay2State);                   //go gasi vtoroto rele

  wf.begin("Kolja", "honda123");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("Connected as: ");
  Serial.println(wf.localIP()); 
  server.begin();
}

void loop(){
  wfc client = server.available();
  if(client){
    CT = millis();
    PT = CT;
    Serial.println("New client");
    // String request = client.readStringUntil('\r');
    // Serial.println("request: " + request);
    while(client.connected() && (CT - PT <= timeout)){                                              //ova go komentirav ama ne testirav
      CT = millis();
      if(client.available()){
        c = client.read();
        currentLine += c;
        if(c == '\n'){
          currentLine.trim();
          Serial.println("Received " + currentLine);
          // break;

        // if(c != '\r'){
        //   currentLine += c;
        // }
          if(currentLine == "REBOOT"){
            client.write("Rebooting\n");
            client.stop();
            delay(500);
            ESP.restart();
          }
          if(currentLine == "PALI_1"){                                                                    // PAZI NOVO E OVA USHTE NE E SIGURNO
            relay1State = false;
            digitalWrite(RELAY1, relay1State);
          }
          if(currentLine == "GASI_1"){
            relay1State = true;
            digitalWrite(RELAY1, relay1State);
          }
          if(currentLine == "PALI_2"){
            digitalWrite(RELAY2, LOW);
          }
          if(currentLine == "GASI_2"){
            digitalWrite(RELAY2, HIGH);
          }
          if(currentLine == "PALI_A"){
            digitalWrite(RELAY1, LOW);
            delay(10);
            digitalWrite(RELAY2, LOW);
          }
          if(currentLine == "GASI_A"){
            digitalWrite(RELAY1, HIGH);
            delay(10);
            digitalWrite(RELAY2, HIGH);
          }
          if(currentLine == "STATUS"){
            client.print("Relay1 = ");
            client.print(!relay1State);
            client.print(", Relay2 = ");
            client.println(!relay2State);
          }
        }
      }
    }

    currentLine = "";
    c = '\0';
    client.write("HTTP/1.1 200 OK\r\nContent-type:text/plain\r\n\r\n");
    client.write("Message recieved\n");
    client.stop();
    Serial.println("Client disconnected");
  }
}