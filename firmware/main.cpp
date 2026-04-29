/*
 * ================================================
 *    SMART PLANT MONITORING SYSTEM v1.0
 * ================================================
 * 
 * Automatic plant watering system with soil moisture
 * monitoring and relay control.
 * 
 * ================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ==================== PIN DEFINITIONS ====================
#define DHTPIN 2
#define DHTTYPE DHT11
#define SOIL_SENSOR_PIN A0
#define RELAY_PIN 7
#define BUZZER_PIN 11
#define LED_PIN 13

// ==================== SYSTEM PARAMETERS ====================
const unsigned long SENSOR_INTERVAL = 2000;
const unsigned long LCD_INTERVAL = 2000;
const unsigned long SERIAL_INTERVAL = 10000;

// ==================== SOIL THRESHOLDS ====================
const int SOIL_DRY_THRESHOLD = 650;
const int SOIL_WET_THRESHOLD_MIN = 400;
const int SOIL_WET_THRESHOLD_MAX = 450;

// ==================== GLOBAL VARIABLES ====================
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastSensorRead = 0;
unsigned long lastLCDUpdate = 0;
unsigned long lastSerialLog = 0;
unsigned long wateringStartTime = 0;

bool pumpRunning = false;
bool sensorError = false;

float temperature = 0;
float humidity = 0;
int soilMoisture = 0;
int filteredSoilMoisture = 0;

unsigned long totalWateringCycles = 0;
unsigned long totalPumpRunTime = 0;

// ==================== SYSTEM INITIALIZATION ====================
void setup() {
  Serial.begin(9600);
  
  // Initialize hardware pins
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  
  // Set initial states
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  
  // Initialize sensors
  dht.begin();
  lcd.init();
  lcd.backlight();
  
  // Display startup sequence
  lcd.setCursor(0, 0);
  lcd.print("Smart Plant");
  lcd.setCursor(0, 1);
  lcd.print("Monitor v1.0");
  delay(2000);
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Initializing");
  lcd.setCursor(0, 1);
  for(int i = 0; i < 8; i++) {
    lcd.print(".");
    delay(200);
  }
  
  delay(500);
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring");
  delay(1500);
  lcd.clear();
  
  // Startup indicator
  tone(BUZZER_PIN, 1000, 200);
  delay(300);
  tone(BUZZER_PIN, 1500, 200);
  
  Serial.println(F("\n========================================"));
  Serial.println(F("   SMART PLANT MONITORING SYSTEM"));
  Serial.println(F("========================================\n"));
  Serial.println(F("[STATUS] System online\n"));
}

// ==================== MAIN CONTROL LOOP ====================
void loop() {
  unsigned long currentMillis = millis();
  
  // Sensor reading routine
  if (currentMillis - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = currentMillis;
    readSensors();
    updateRelayControl();
  }
  
  // Display update routine
  if (currentMillis - lastLCDUpdate >= LCD_INTERVAL) {
    lastLCDUpdate = currentMillis;
    updateDisplay();
  }
  
  // Data logging routine
  if (currentMillis - lastSerialLog >= SERIAL_INTERVAL) {
    lastSerialLog = currentMillis;
    logSystemData();
  }
  
  // Status indicator
  updateStatusLED();
  
  delay(50);
}

// ==================== SENSOR DATA ACQUISITION ====================
void readSensors() {
  // Temperature and humidity reading
  float newTemp = dht.readTemperature();
  float newHum = dht.readHumidity();
  
  if (isnan(newTemp) || isnan(newHum)) {
    sensorError = true;
    Serial.println(F("[ERROR] Sensor failure"));
    return;
  }
  
  temperature = newTemp;
  humidity = newHum;
  sensorError = false;
  
  // Soil moisture reading with averaging
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(SOIL_SENSOR_PIN);
    delay(5);
  }
  soilMoisture = sum / 10;
  
  // Noise filtering
  filteredSoilMoisture = (filteredSoilMoisture * 0.7) + (soilMoisture * 0.3);
}

// ==================== RELAY CONTROL LOGIC ====================
void updateRelayControl() {
  bool isWetCondition = (filteredSoilMoisture >= SOIL_WET_THRESHOLD_MIN && 
                         filteredSoilMoisture <= SOIL_WET_THRESHOLD_MAX);
  bool isDryCondition = (filteredSoilMoisture > SOIL_DRY_THRESHOLD);
  
  if (pumpRunning && isWetCondition) {
    deactivatePump();
  }
  else if (!pumpRunning && isDryCondition) {
    activatePump();
  }
}

// ==================== PUMP CONTROL FUNCTIONS ====================
void activatePump() {
  digitalWrite(RELAY_PIN, HIGH);
  pumpRunning = true;
  wateringStartTime = millis();
  totalWateringCycles++;
  
  digitalWrite(LED_PIN, HIGH);
  tone(BUZZER_PIN, 2000, 200);
  
  Serial.println(F("\n[PUMP] Activated"));
  Serial.print(F("[PUMP] Soil: "));
  Serial.println(filteredSoilMoisture);
}

void deactivatePump() {
  unsigned long runTime = millis() - wateringStartTime;
  totalPumpRunTime += runTime;
  pumpRunning = false;
  digitalWrite(RELAY_PIN, LOW);
  
  digitalWrite(LED_PIN, LOW);
  tone(BUZZER_PIN, 1500, 150);
  delay(150);
  tone(BUZZER_PIN, 1500, 150);
  
  Serial.println(F("\n[PUMP] Deactivated"));
  Serial.print(F("[PUMP] Runtime: "));
  Serial.print(runTime / 1000);
  Serial.println(F(" seconds"));
  Serial.print(F("[PUMP] Soil: "));
  Serial.println(filteredSoilMoisture);
}

// ==================== LCD DISPLAY MANAGEMENT ====================
void updateDisplay() {
  static int displayPage = 0;
  static unsigned long lastPageSwitch = 0;
  
  if (millis() - lastPageSwitch >= 6000) {
    lastPageSwitch = millis();
    displayPage = (displayPage + 1) % 3;
  }
  
  lcd.clear();
  
  switch(displayPage) {
    case 0:
      lcd.setCursor(0, 0);
      lcd.print("T:");
      lcd.print(temperature, 1);
      lcd.print("C H:");
      lcd.print(humidity, 0);
      lcd.print("%");
      
      lcd.setCursor(0, 1);
      lcd.print("Soil:");
      lcd.print(filteredSoilMoisture);
      
      if (pumpRunning) {
        lcd.setCursor(13, 1);
        lcd.print("PUMP");
      }
      break;
      
    case 1:
      lcd.setCursor(0, 0);
      lcd.print("System Status");
      
      lcd.setCursor(0, 1);
      if (filteredSoilMoisture > SOIL_DRY_THRESHOLD) {
        lcd.print("Condition: DRY");
      } else if (filteredSoilMoisture >= SOIL_WET_THRESHOLD_MIN && 
                 filteredSoilMoisture <= SOIL_WET_THRESHOLD_MAX) {
        lcd.print("Condition: GOOD");
      } else {
        lcd.print("Condition: MOIST");
      }
      break;
      
    case 2:
      lcd.setCursor(0, 0);
      lcd.print("System Stats");
      
      lcd.setCursor(0, 1);
      lcd.print("Cycle: ");
      lcd.print(totalWateringCycles);
      break;
  }
}

// ==================== STATUS INDICATOR ====================
void updateStatusLED() {
  static unsigned long lastBlink = 0;
  static bool ledState = false;
  unsigned long currentMillis = millis();
  
  if (pumpRunning) {
    digitalWrite(LED_PIN, HIGH);
  }
  else if (sensorError) {
    if (currentMillis - lastBlink >= 250) {
      lastBlink = currentMillis;
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }
  }
  else if (filteredSoilMoisture > SOIL_DRY_THRESHOLD) {
    if (currentMillis - lastBlink >= 1000) {
      lastBlink = currentMillis;
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }
  }
  else {
    if (currentMillis - lastBlink >= 5000) {
      lastBlink = currentMillis;
      digitalWrite(LED_PIN, HIGH);
      delay(100);
      digitalWrite(LED_PIN, LOW);
    }
  }
}

// ==================== SYSTEM DATA LOGGING ====================
void logSystemData() {
  Serial.println(F("\n========================================"));
  Serial.print(F("Runtime: "));
  Serial.print(millis() / 1000);
  Serial.println(F(" seconds"));
  Serial.println(F("----------------------------------------"));
  Serial.print(F("Temperature: "));
  Serial.print(temperature);
  Serial.println(F(" C"));
  Serial.print(F("Humidity: "));
  Serial.print(humidity);
  Serial.println(F(" %"));
  Serial.print(F("Soil Moisture: "));
  Serial.println(filteredSoilMoisture);
  Serial.print(F("Pump Status: "));
  Serial.println(pumpRunning ? "ACTIVE" : "STANDBY");
  Serial.print(F("Watering Cycles: "));
  Serial.println(totalWateringCycles);
  Serial.print(F("Total Runtime: "));
  Serial.print(totalPumpRunTime / 1000);
  Serial.println(F(" seconds"));
  Serial.println(F("========================================\n"));
}