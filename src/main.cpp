#include <Arduino.h>
#include <DHT.h>

#define DHTPIN D2
#define DHTTYPE DHT11

#define RED_LED   D5
#define GREEN_LED D6

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  delay(2000);      // สำคัญมาก
  dht.begin();
  Serial.println("DHT11 Ready");
}

void loop() {
  delay(1000);      // DHT11 ต้องรออย่างน้อย 1 วินาที

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT11!");
    return;
  }

  Serial.print("Humidity: ");
  Serial.print(h, 1);
  Serial.print("% | Temperature: ");
  Serial.print(t, 2);
  Serial.println("°C");

  // ===== เงื่อนไขควบคุม LED =====
  if (t < 28.0) {
    digitalWrite(GREEN_LED, HIGH);     // อุณหภูมิต่ำกว่า 28 → เขียวติด
    digitalWrite(RED_LED, LOW);
  } else {
    digitalWrite(RED_LED, HIGH);       // อุณหภูมิ >= 28 → แดงติด
    digitalWrite(GREEN_LED, LOW);  
  }
}
