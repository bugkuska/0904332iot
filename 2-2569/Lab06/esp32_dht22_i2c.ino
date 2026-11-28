
#include <Wire.h>
#include <DHTesp.h>
#include <LiquidCrystal_I2C.h>

const int DHT_PIN = 19;

DHTesp dht;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  // Initialize DHT22
  dht.setup(DHT_PIN, DHTesp::DHT22);

  // Initialize I2C
  Wire.begin(21, 22);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("IoT Monitoring");

  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  delay(2500);
  lcd.clear();
}

void loop() {

  // Read temperature and humidity
  TempAndHumidity data = dht.getTempAndHumidity();

  float temperature = data.temperature;
  float humidity = data.humidity;

  // Check sensor error
  if (isnan(temperature) || isnan(humidity)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error    ");
    lcd.setCursor(0, 1);
    lcd.print("                ");

    Serial.println("Sensor Error");

    delay(2500);
    return;
  }

  // Display temperature
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.write(223);
  lcd.print("C   ");

  // Display humidity
  lcd.setCursor(0, 1);
  lcd.print("Hum : ");
  lcd.print(humidity, 1);
  lcd.print("%    ");

  // Serial Monitor
  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity, 1);
  Serial.println(" %RH");

  Serial.println("----------------");

  delay(2500);
}
