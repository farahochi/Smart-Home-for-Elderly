#define BLYNK_TEMPLATE_ID "TMPL_REMPLACER"
#define BLYNK_TEMPLATE_NAME "Smart Home Elderly"
#define BLYNK_AUTH_TOKEN "REMPLACER"
#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <math.h>

const int PIR=27, GREEN=18, RED=19, BUZZER=23;
const unsigned long INACTIVITY=30000; // demonstration: 30 s
DHT dht(4,DHT22);
Adafruit_MPU6050 mpu;
bool mpuOK=false, fall=false, motion=false, climate=false, dhtOK=false;
float temp=NAN, hum=NAN, acceleration=0;
unsigned long lastMotion=0, lastDht=0, lastMpu=0, lastReport=0, lastConnect=0;
int previousAlert=-1;

void setup(){
  Serial.begin(115200);
  pinMode(PIR,INPUT); pinMode(GREEN,OUTPUT); pinMode(RED,OUTPUT); pinMode(BUZZER,OUTPUT);
  Wire.begin(21,22); dht.begin();
  mpuOK=mpu.begin();
  if(mpuOK) mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  else Serial.println("MPU6050 indisponible");
  if(String(BLYNK_AUTH_TOKEN)!="REMPLACER"){
    WiFi.begin("Wokwi-GUEST", "", 6);
    Blynk.config(BLYNK_AUTH_TOKEN);
  }
  lastMotion=millis();
  Serial.println("Smart Home Elderly - R pour reinitialiser la chute");
}

void loop(){
  unsigned long now=millis();
  if(Serial.available() && (Serial.read()=='R')) fall=false;
  motion=digitalRead(PIR)==HIGH;
  if(motion) lastMotion=now;
  if(mpuOK && now-lastMpu>=50){
    lastMpu=now;
    sensors_event_t a,g,t; mpu.getEvent(&a,&g,&t);
    acceleration=sqrt(a.acceleration.x*a.acceleration.x+a.acceleration.y*a.acceleration.y+a.acceleration.z*a.acceleration.z)/9.80665f;
    if(acceleration>=2.5f) fall=true; // choc potentiel, pas un diagnostic
  }
  if(now-lastDht>=2000){
    lastDht=now; temp=dht.readTemperature(); hum=dht.readHumidity();
    dhtOK=!isnan(temp)&&!isnan(hum);
    climate=dhtOK && (temp<18 || temp>30 || hum<30 || hum>70);
  }
  bool inactive=now-lastMotion>=INACTIVITY;
  bool fault=!mpuOK || (!dhtOK && now>=4000);
  int alert=(fall?1:0)|(inactive?2:0)|(climate?4:0)|(fault?8:0);
  digitalWrite(GREEN,alert==0); digitalWrite(RED,alert!=0);
  if(alert!=0) tone(BUZZER,1000); else noTone(BUZZER);
  if(alert!=previousAlert || now-lastReport>=2000){
    lastReport=now;
    Serial.printf("T=%.1f C H=%.1f %% Acc=%.2f g PIR=%d Chute=%d Inactivite=%d Climat=%d Panne=%d\n",temp,hum,acceleration,motion,fall,inactive,climate,fault);
    previousAlert=alert;
    if(Blynk.connected()){
      if(dhtOK){ Blynk.virtualWrite(V0,temp); Blynk.virtualWrite(V1,hum); }
      Blynk.virtualWrite(V2,(int)motion); Blynk.virtualWrite(V3,(int)fall);
      Blynk.virtualWrite(V4,(int)inactive); Blynk.virtualWrite(V5,(int)(alert!=0));
    }
  }
  if(WiFi.status()==WL_CONNECTED){
    if(!Blynk.connected() && now-lastConnect>=10000){lastConnect=now; Blynk.connect(100);}
    if(Blynk.connected()) Blynk.run();
  }
  delay(10);
}

