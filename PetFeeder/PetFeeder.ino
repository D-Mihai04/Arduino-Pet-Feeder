#include "HX711.h"
#include <Servo.h> 

const int dataPin = A3;
const int clockPin = A2;

int servoPin = 9;
int servoPin2 = 11;
int touchPin = 10; 
int buzzerPin = 8;



bool playedSuccess = true;
bool fillingMode = false;
bool initRun = true;
bool feedingDone = false;

Servo myServo;
Servo myServo2;
HX711 scale;

long raw_value = 0;
long tare_offset = 0;
float calibration_factor = 748.5; 

void setup() {
  Serial.begin(9600);
  
  myServo.attach(servoPin);
  myServo2.attach(servoPin2);
 
  scale.begin(dataPin, clockPin);
  pinMode(touchPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.println("Empty the scale to set Zero/Tare...");
  delay(2000);
  
  long sum = 0;
  for(int i=0; i<10; i++) {
    sum += scale.read();
    delay(10);
  }
  tare_offset = sum / 10;
  Serial.println("Ready! Touch sensor to start filling.");
}

void playSuccessTone() {
  int melody[] = {1047, 1319, 1568, 2093};
  for (int i = 0; i < 4; i++) {
    tone(buzzerPin, melody[i], 60);
    delay(70); 
  }
}

void loop() {

  if(initRun == true){
      myServo.write(98); 
      delay(500);
    myServo2.write(90); 
  initRun = false;
  }
 
  if(digitalRead(touchPin) == HIGH) {
    if(!fillingMode) {
       Serial.println("Touch Detected: FILL MODE ENABLED");
       fillingMode = true; 
    }
  }


  if (scale.is_ready()) {
    raw_value = scale.read();
    float weight = (raw_value - tare_offset) / calibration_factor;
    

    if (fillingMode == true && weight < 30) {
       
       Serial.print("Filling... Current: ");
       Serial.println(weight);

       myServo.write(180);
       delay(500);
       

       myServo2.write(100);
       delay(200);
       myServo2.write(45);
       delay(200);
 
       playedSuccess = 1;
    } 

    else {
       
       if(fillingMode == true) {

          Serial.println("Target reached");
          fillingMode = false;
          myServo.write(98); 
          delay(100);
          myServo2.write(90); 

          if(playedSuccess == true){
            playSuccessTone();
            playedSuccess = false;
          }
       }

    }
    
    Serial.print("Weight: "); Serial.println(weight);
  } 
}