#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Mine";
const char * password = "0987654321";

int green = 17;
int yellow = 0;
int red = 4;
float sensorvalue;
int soil = 32;
int relay = 5;

HTTPClient http;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(green, OUTPUT);
  pinMode(yellow,OUTPUT);
  pinMode(red,OUTPUT);
  pinMode(relay, OUTPUT);
  pinMode(soil,INPUT);

WiFi.begin(ssid,password);

while(WiFi.status() != WL_CONNECTED){
  
  
  Serial.println("connecting to wifi");
  Serial.println(ssid);
  Serial.println(".");  

  delay(500);
  }
  
  Serial.println();
  Serial.println("WIFI CONNECTED");
  Serial.println("ip address");
  Serial.println(WiFi.localIP());
  

}

void loop() {
  // put your main code here, to run repeatedly:
sensorvalue = analogRead(soil);
Serial.print(sensorvalue);
Serial.println(" is the value from sensor");

  


if(sensorvalue >= 0 && sensorvalue <=1500){
  
  Serial.println("The soil moisture is wet");
  digitalWrite(green,HIGH);
  digitalWrite(relay,LOW);
  digitalWrite(yellow,LOW);
  digitalWrite(red,LOW);
  
  
  }
  else if(sensorvalue > 1500 && sensorvalue <= 3000){

  Serial.println("The soil moisture is moderate");  
  digitalWrite(yellow ,HIGH);  
  digitalWrite(relay,HIGH);
  delay(400);
  digitalWrite(relay,LOW);
  delay(300);

  digitalWrite(green,LOW);
  digitalWrite(red,LOW);

  
    }
  
  else{
    
   Serial.println("The soil is too dry Needs water"); 
   digitalWrite(red,HIGH);
   digitalWrite(green,LOW);
   digitalWrite(yellow,LOW);
   digitalWrite(relay,HIGH);
   delay(3000);
   digitalWrite(relay,LOW);
   delay(200);

   
    }


    if (WiFi.status() == WL_CONNECTED) {

  String pumpStatus;

  if(sensorvalue <= 1500){
    pumpStatus = "OFF";
  }
  else{
    pumpStatus = "ON";
  }

  
  String url = "http://192.168.8.70/htdocs/TASK/savedata.php?moisture_level=" + String(sensorvalue) + "&pump_status=" + pumpStatus;
  
  
  Serial.println("URL being requested:");
  Serial.println(url);
  http.begin(url);
  int httpCode = http.GET();

  Serial.print("HTTP Code: ");
  Serial.println(httpCode);

  if(httpCode > 0){
    
    Serial.println("Data sent");
  } else {
    
    Serial.println("Error sending");
  }

  http.end();
}
    
  delay(5000);

}
