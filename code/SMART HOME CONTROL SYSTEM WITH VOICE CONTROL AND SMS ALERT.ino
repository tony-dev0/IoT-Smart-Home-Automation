// SMART HOME CONTROL SYSTEM WITH VOICE CONTROL AND SMS ALERT
// BY MAC ANTHONY
// ELECTRICAL AND ELECTRONICS ENGINEERING
// FEDERAL UNIVERSITY OF TECHNOLOGY OWERRI

#define BLYNK_TEMPLATE_ID "TMPL2Q3Fqwzmt"
#define BLYNK_TEMPLATE_NAME "IOT Smart Home Automation"
#define BLYNK_AUTH_TOKEN "Yv0GyO7AQFORDd2o_w7100BE2M1jxnlE"
#define MINUTE 60000 // for converting milliseconds to a minute
#define SECOND 1000 // for converting milliseconds to a second

#include <WiFi.h>
#include <wiFiClient.h>
#include <ESP32Servo.h> 
#include <BlynkSimpleEsp32.h>

const int LED1 = 15;  // LED Room Light
const int LED2 = 16;  // LED Light to monitor movement
const int servoPin = 14; //red 5v, orange pwm[pin(18)], brown (ground)
const int gasSensor = 34; 
const int gasThreshold = 50;
const int FlameSensor = 36;
const int Flamethreshold = 50;
const int rainSensor = 39; 
const int rainThreshold = 50;
const int motionSensor = 32;

int motionSensorValue;     
int rainSensorValue;
int gasSensorValue;
int flameSensorValue;
int lastmotionSensorValue = LOW;  // the last value of the PIR sensor
unsigned long myTime;     // number of milliseconds passed since the Arduino started running the code itself    
char printBuffer[128];  
Servo myservo;  // servo object to control a servo motor

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Redmi Note 11";
char pass[] = "12345###";

void setup() {
 Serial.begin(9600);
 pinMode(LED1, OUTPUT);
 pinMode(LED2, OUTPUT);
 pinMode(FlameSensor, INPUT);
 pinMode(gasSensor, INPUT);
 pinMode(rainSensor, INPUT);
 pinMode(motionSensor, INPUT);
 digitalWrite(LED1,LOW);
 digitalWrite(LED2,LOW);
 myservo.attach(servoPin); 
 Blynk.begin(auth, ssid, pass);
}

void loop() {
Blynk.run();

gasSensorValue = analogRead(gasSensor);
Serial.print(gasSensorValue);
Serial.print(" ");
gasSensorValue = map(gasSensorValue, 700, 4095, 0, 100);
Serial.println(gasSensorValue);


flameSensorValue = analogRead(FlameSensor);
Serial.print(flameSensorValue); 
Serial.print(" (flame) "); 
flameSensorValue = map(flameSensorValue, 4095, 0, 100, 0);
Serial.println(flameSensorValue); 

rainSensorValue = analogRead(rainSensor);
Serial.print(rainSensorValue);
Serial.print(" (rain) "); 
rainSensorValue = map(rainSensorValue, 4095, 0, 100, 0);
Serial.println(rainSensorValue); 

//motionSensorValue = digitalRead(motionSensor);  // read current input value

Blynk.virtualWrite(V36,flameSensorValue);
if (flameSensorValue < Flamethreshold) {
  Serial.println("serious fire detected evacuate building");
  Blynk.logEvent("fire_detection");
  delay(2000);
 } 

Blynk.virtualWrite(V34,gasSensorValue);
 if (gasSensorValue < gasThreshold) {
  Serial.println("Gas detected in the building");
  Blynk.logEvent("gas_detection");
  delay(2000);
 } 

Blynk.virtualWrite(V39,rainSensorValue);
 if (rainSensorValue < rainThreshold) {
  Serial.println("Heavy Rain is falling");
  Blynk.logEvent("rain_detection");
  delay(2000);
 } 
delay(2000);
  if (motionSensorValue == HIGH) {
     // movement detected  
    digitalWrite(LED2, HIGH);  // turn motion LED on
    Blynk.virtualWrite(V16,1);
    
    if (lastmotionSensorValue == LOW) { 
      // if there was NO movement before
      myTime = millis();
      sprintf(printBuffer, "%lu min %lu sec: Motion detected!", myTime/MINUTE, myTime%MINUTE/SECOND); 
      Serial.println(printBuffer);
      lastmotionSensorValue = HIGH;
    }
  }
  else { 
    // no movement detected
    digitalWrite(LED2, LOW); // turn motion LED off
    Blynk.virtualWrite(V16,0);
    if (lastmotionSensorValue == HIGH){ // if there was a movement before
      myTime = millis();
      sprintf(printBuffer, "%lu min %lu sec: Motion ended!", myTime/MINUTE, myTime%MINUTE/SECOND); 
      Serial.println(printBuffer);
      lastmotionSensorValue = LOW;
    }
  }
}

}

void openGate() {
 for(int pos = 0; pos <= 180; pos += 1) { 
  // goes from 0 degrees to 180 degrees (in steps of 1 degree)
    myservo.write(pos);  // tell servo to go to position in variable 'pos'
    delay(15);          // waits 15ms for the servo to reach the position
  }
}

void closeGate() {
  for(int pos = 180; pos>= 0; pos -= 1) { 
    // goes from 180 degrees to 0 degrees
    myservo.write(pos);  // tell servo to go to position in variable 'pos'
    delay(15);          // waits 15ms for the servo to reach the position
  }
}

BLYNK_WRITE(V15){
 int pinValue15 = param.asInt(); // Assigning incoming value from pin V15 to a variable
 if (pinValue15 == 1) {
    digitalWrite(LED1, HIGH); 
  } else {
    digitalWrite(LED1, LOW); 
 }
}

BLYNK_WRITE(V14){
 int pinValue14 = param.asInt(); // Assigning incoming value from pin V14 to a variable
 if (pinValue14 == 1) {
    openGate();
  } else {
   closeGate();
 }
}

 