#define TEMP_SENSOR_PIN A0      // Pin for the temperature sensor
#define SOIL_SENSOR_PIN A1      // Pin for the soil moisture sensor
#define WATER_LEVEL_SENSOR_PIN A3 // Pin for the water level sensor
#define RELAY_FAN_PIN 7         // Pin to control the fan relay (IN1)
#define RELAY_PUMP_PIN 2        // Pin to control the water pump relay (IN2)
#define BUZZER_PIN A5         // Pin to control the buzzer

#define SERIES_RESISTOR 10000   // 10kΩ pull-down resistor for the thermistor
#define NOMINAL_RESISTANCE 10000 // 10kΩ at 25°C
#define NOMINAL_TEMPERATURE 25  // 25°C nominal temperature
#define B_COEFFICIENT 3950      // Beta coefficient for the thermistor (adjust if needed)
#define SOIL_MOISTURE_THRESHOLD 600  // Threshold value for soil moisture sensor (indicating dryness)
#define TEMP_THRESHOLD 20.0    // Temperature threshold to control the fan (24°C)
#define WATER_LEVEL_THRESHOLD 410 // Adjust this threshold value based on your water level sensor range


void setup() {
  Serial.begin(9600);  // Initialize Serial Monitor for debugging
  pinMode(RELAY_FAN_PIN, OUTPUT);  // Set the fan relay control pin as output
  pinMode(RELAY_PUMP_PIN, OUTPUT);  // Set the water pump relay control pin as output
  pinMode(WATER_LEVEL_SENSOR_PIN, INPUT); // Set the water level sensor pin as input
  digitalWrite(RELAY_FAN_PIN, LOW); // Ensure fan is off initially
  digitalWrite(RELAY_PUMP_PIN, LOW); // Ensure pump is off initially
  digitalWrite(BUZZER_PIN,HIGH);
}

// Function to get stable ADC readings by averaging multiple samples
float getStableReading(int pin) {
  int numSamples = 10;  // Number of samples for averaging
  float total = 0;

  for (int i = 0; i < numSamples; i++) {
    total += analogRead(pin);
    delay(10);  // Small delay between readings to reduce noise
  }

  return total / numSamples;  // Return the average reading
}

void loop() {
  // Read temperature from the sensor
  float sensorValue = getStableReading(TEMP_SENSOR_PIN);
  
  // Convert ADC value to voltage (Arduino uses a 5V reference, 10-bit ADC)
  float voltage = sensorValue * (5.0 / 1023.0);

  // Calculate thermistor resistance
  float resistance = SERIES_RESISTOR * (5.0 / voltage - 1);

  // Apply Steinhart-Hart equation for temperature calculation
  float temperature = log(resistance / NOMINAL_RESISTANCE);   
  temperature /= B_COEFFICIENT;                              
  temperature += 1.0 / (NOMINAL_TEMPERATURE + 273.15);       
  temperature = 1.0 / temperature;                            
  temperature -= 273.15;                                    
  temperature = -temperature;

  // Read soil moisture from the sensor
  int soilMoistureValue = getStableReading(SOIL_SENSOR_PIN);

  // Read water level from the sensor (A3)
  int waterLevelValue = getStableReading(WATER_LEVEL_SENSOR_PIN);

  // Print temperature, soil moisture, and water level values to Serial Monitor for debugging
  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.print(" °C, ");
  Serial.print("Soil Moisture: ");
  Serial.print(soilMoistureValue);
  Serial.print(", Water Level: ");
  Serial.println(waterLevelValue);

  // Check if temperature exceeds threshold
  if (temperature > TEMP_THRESHOLD) {
    Serial.println("Fan ON");
    digitalWrite(RELAY_FAN_PIN, LOW);  // Turn on the fan if temperature exceeds threshold
  } else {
    Serial.println("Fan OFF");
    digitalWrite(RELAY_FAN_PIN, HIGH);   // Turn off the fan if temperature is below threshold
  }

  // Control the water pump based on soil moisture
  if (soilMoistureValue > SOIL_MOISTURE_THRESHOLD) {
    Serial.println("Pump ON");
    digitalWrite(RELAY_PUMP_PIN, LOW);  // Turn on the water pump if soil is dry
  } else {
    Serial.println("Pump OFF");
    digitalWrite(RELAY_PUMP_PIN, HIGH);   // Turn off the water pump if soil is wet
  }

  // Check the water level sensor
  if (waterLevelValue > WATER_LEVEL_THRESHOLD) {
    Serial.println("Water Level: OK");
    analogWrite(BUZZER_PIN,0);
  } else {
    Serial.println("Water Level: LOW");
    analogWrite(BUZZER_PIN,255);
  }

  delay(1000);  // Wait 1 second before the next reading
}
