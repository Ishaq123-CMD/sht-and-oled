#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_SHT31.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// OLED SPI Pins
int dinPin = 11;
int clkPin = 12;
int csPin = 10;
int dcPin = 9;
int resPin = 8;

// SHT3x I2C Pins
int sdaPin = 4;
int sclPin = 5;

Adafruit_SH1106G display(128, 64, &SPI, dcPin, resPin, csPin);
Adafruit_SHT31 sht31 = Adafruit_SHT31();

void setup() {
  Serial.begin(115200);

  // 1. Initialize I2C on custom pins (4 & 5)
  Wire.begin(sdaPin, sclPin);

  // 2. Initialize SPI for OLED
  SPI.begin(clkPin, -1, dinPin, csPin);

  // Start OLED
  if(!display.begin(0x3C, true)) { 
    Serial.println(F("OLED failed"));
    for(;;);
  }

  // Start SHT3x (Default address is 0x44; use 0x45 if ADDR pin is pulled HIGH)
  if (!sht31.begin(0x44)) {   
    Serial.println(F("Couldn't find SHT31"));
    for(;;);
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0,0);
  display.println("Ready!");
  display.display();
  delay(1000);
}

void loop() {
  float t = sht31.readTemperature();
  float h = sht31.readHumidity();

  display.clearDisplay();
  display.setCursor(0, 0);

  // Check if readings are valid and display them
  if (!isnan(t) && !isnan(h)) {
    display.print("T: "); 
    display.print(t, 1); 
    display.println(" C");

    display.print("H: "); 
    display.print(h, 1); 
    display.println(" %");

    Serial.print("Temp: "); Serial.print(t);
    Serial.print(" C, Hum: "); Serial.println(h);
  } else {
    display.println("Sensor Err");
    Serial.println("Failed to read from SHT31");
  }

  display.display();
  delay(2000); // Wait 2 seconds between readings
}