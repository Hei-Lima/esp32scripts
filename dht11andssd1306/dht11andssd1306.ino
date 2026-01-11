#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define DHTPIN 4    // pin connected to the DHT sensor
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 

#define SDA 6 // SDA pin
#define SCL 5 // SCL pin (DUH)

#define SCREEN_ADDRESS 0x3C 
#define OLED_RESET     -1 // same as my ESP32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);

  Wire.begin(SDA, SCL);

  dht.begin();

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  
  Serial.print("Oll Korrect!");
  display.println("Starting,,,");
  display.display();
  delay(2000);
}

void loop() {
  show_temp();
  delay(5000);
  show_humidity();
  delay(5000);
}

void show_temp() {
  float temp = dht.readTemperature();

  display.clearDisplay();
  display.setCursor(0, 0);
  
  display.setTextSize(1);
  display.println(F("TEMPERATURE"));
  display.drawFastHLine(0, 12, 128, SSD1306_WHITE);
  
  display.setTextSize(2);
  display.setCursor(0, 30);
  
  if (isnan(temp)) {
    display.print(F("ERROR"));
  } else {
    display.print(temp, 1);
    display.setTextSize(1);
    display.print(F(" o"));
    display.setTextSize(2);
    display.print(F("C"));
  }
  
  display.display();
}

void show_humidity() {
  float hum = dht.readHumidity();

  display.clearDisplay();
  display.setCursor(0, 0);
  
  display.setTextSize(1);
  display.println(F("HUMIDITY"));
  display.drawFastHLine(0, 12, 128, SSD1306_WHITE);
  
  display.setTextSize(2);
  display.setCursor(0, 30);
  
  if (isnan(hum)) {
    display.print(F("ERROR"));
  } else {
    display.print(hum, 1);
    display.print(F(" %"));
  }
  
  display.display();
}