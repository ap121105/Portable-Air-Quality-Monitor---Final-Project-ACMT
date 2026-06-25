// LCD I2C Display (address etc.)
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 4);

//DHT 22 sensor
#include <DHT.h>
#include <DHT_U.h>
#include "DHT.h"

#define DHTPIN 5
#define DHTTYPE DHT22   
DHT dht(DHTPIN, DHTTYPE);

// Pin Definitions for MQ-2, MQ-7, MQ-135, buzzer and LED's
int mq2Pin = A0;
int mq7Pin = A1;
int mq135Pin = A2;
int buzzer = 4;
int redLED = 2;
int greenLED = 3;

//Threshold limits for gases measuring
int CO_LIMIT = 100; // CO Threshold (ppm)
int VOC_CO2_LIMIT = 2000; // CO2 Threshold (ppm)
int FG_LIMIT = 400; // Flammable gases concentration Threshold (ppm)
int D_dens_LIMIT = 200; // Dust density Threshold (μg/m³)

//GP2Y1010UOF Dust Sensor
int measurePin = A3;
int LedPower = 6;

int samplingTime = 280;
int deltaTime = 40;
int sleepTime = 9860;

float voMeasured = 0;
float calcVoltage = 0;
float dustDensity = 0;

void setup() {
  Serial.begin(9600);
  //LCD I2C Display
  lcd.init();
  lcd.backlight();

  lcd.setCursor(2, 0);
  lcd.print("PORTABLE AIR");
  lcd.setCursor(0, 1);
  lcd.print("QUALITY MONITOR");
  lcd.setCursor(-4, 2);
  lcd.print("By Adithya");
   lcd.setCursor(-4, 3);
  lcd.print("Pilapitiya");
  delay(8000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Warming Up");
  lcd.setCursor(0, 1);
  lcd.print("MQ Sensors");
  lcd.setCursor(-4, 2);
  lcd.print("60 seconds");
  delay(60000);//To warm up the MQ sensors
  lcd.clear();

  //DHT 22
  dht.begin();

  //Buzzer and LED's
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  //GP2Y1010UOF Dust Sensor
  pinMode(LedPower,OUTPUT);


}

void loop() {
  delay(1000);

  int mq2Value = analogRead(mq2Pin);//Flammable Gases value
  int mq7Value = analogRead(mq7Pin);//CO value
  int mq135Value = analogRead(mq135Pin);//VOC and CO2 value (VOC-Volatile Organic Compounds)
  
  //GP2Y1010UOF Dust Sensor
  digitalWrite(LedPower,0);
  delayMicroseconds(samplingTime);

  voMeasured = analogRead(measurePin);

  delayMicroseconds(deltaTime);
  digitalWrite(LedPower,1);
  delayMicroseconds(sleepTime);

  float calcVoltage = voMeasured * (5/1024);
  float dustDensity = 170 * calcVoltage - 0.1;

  //DHT 22
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);

  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  float hif = dht.computeHeatIndex(f, h);
  float hic = dht.computeHeatIndex(t, h, false);
  
  //Displaying sensor different sensor readings on Air quality

  //MQ-2
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Flammable Gases:");
  lcd.setCursor(0, 1);
  lcd.print(mq2Value);
  lcd.print("ppm");
  //MQ-7
  lcd.setCursor(-4, 2);
  lcd.print("CO Gas Level:");
  lcd.setCursor(-4, 3);
  lcd.print(mq7Value);
  lcd.print("ppm");
  delay(3500);
  lcd.clear();

  //MQ-135
  lcd.setCursor(0, 0);
  lcd.print("VOC's & CO2:");
  lcd.setCursor(0, 1);
  lcd.print(mq135Value);
  lcd.print("ppm");
  //GP2Y1010UOF Dust Sensor
  lcd.setCursor(-4, 2);
  lcd.print("Dust Density:");
  lcd.setCursor(-4, 3);
  lcd.print(dustDensity);
  lcd.print("μg/m³");
  delay(3500);
  lcd.clear();

  //DHT 22
  lcd.setCursor(0, 0);
  lcd.print("Humidity: ");
  lcd.print(h);
  lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("Temperature: ");
  lcd.setCursor(-4, 2);
  lcd.print(t);
  lcd.print("°C");
  delay(3500);

  //Measuring whether the surrounding air quality is good or bad
  if(mq2Value > FG_LIMIT){
    digitalWrite(buzzer, HIGH);
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("STATUS: DANGER ");
    lcd.setCursor(0, 1);
    lcd.print("POOR AIR QUALITY");
    lcd.setCursor(-4, 2);
    lcd.print("Flammable Gases:");
    lcd.setCursor(-4, 3);
    lcd.print(mq2Value);
    lcd.print("ppm");
  }
  else if(mq7Value > CO_LIMIT){
    digitalWrite(buzzer, HIGH);
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("STATUS: DANGER ");
    lcd.setCursor(0, 1);
    lcd.print("POOR AIR QUALITY");
    lcd.setCursor(-4, 2);
    lcd.print("CO Gas Level:");
    lcd.setCursor(-4, 3);
    lcd.print(mq7Value);
    lcd.print("ppm"); 
  }
  else if(mq135Value > VOC_CO2_LIMIT){
    digitalWrite(buzzer, HIGH);
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("STATUS: DANGER ");
    lcd.setCursor(0, 1);
    lcd.print("POOR AIR QUALITY");
    lcd.setCursor(-4, 2);
    lcd.print("VOC's & CO2:");
    lcd.setCursor(-4, 3);
    lcd.print(mq135Value);
    lcd.print("ppm");
  }
  else if(dustDensity > D_dens_LIMIT){
    digitalWrite(buzzer, HIGH);
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("STATUS: DANGER ");
    lcd.setCursor(0, 1);
    lcd.print("POOR AIR QUALITY");
    lcd.setCursor(-4, 2);
    lcd.print("Dust Density:");
    lcd.setCursor(-4, 3);
    lcd.print(dustDensity);
    lcd.print("μg/m³");
  }
  else{
    digitalWrite(buzzer, LOW);
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("STATUS: SAFE   ");
    lcd.setCursor(0, 1);
    lcd.print("GOOD AIR QUALITY");
  }
 
}
