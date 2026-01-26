#define TEMP_SENSOR_PIN A0      
#define SOIL_SENSOR_PIN A1     
#define WATER_LEVEL_SENSOR_PIN A3
#define RELAY_FAN_PIN 7         
#define RELAY_PUMP_PIN 2       
#define BUZZER_PIN A5        

#define SERIES_RESISTOR 10000   
#define NOMINAL_RESISTANCE 10000 
#define NOMINAL_TEMPERATURE 25  
#define B_COEFFICIENT 3950      
#define SOIL_MOISTURE_THRESHOLD 600  
#define TEMP_THRESHOLD 20.0   
#define WATER_LEVEL_THRESHOLD 410 

void setup() {
  Serial.begin(9600);  
  pinMode(RELAY_FAN_PIN, OUTPUT);  
  pinMode(RELAY_PUMP_PIN, OUTPUT);  
  pinMode(WATER_LEVEL_SENSOR_PIN, INPUT); 
  digitalWrite(RELAY_FAN_PIN, LOW); 
  digitalWrite(RELAY_PUMP_PIN, LOW); 
  digitalWrite(BUZZER_PIN,HIGH);
}

float getStableReading(int pin) {
  int numSamples = 10;
  float total = 0;

  for (int i = 0; i < numSamples; i++) {
    total += analogRead(pin);
    delay(10);
  }

  return total / numSamples;
}

void loop() {
  float sensorValue = getStableReading(TEMP_SENSOR_PIN);
  float voltage = sensorValue * (5.0 / 1023.0);
  float resistance = SERIES_RESISTOR * (5.0 / voltage - 1);
  float temperature = log(resistance / NOMINAL_RESISTANCE);   
  temperature /= B_COEFFICIENT;                              
  temperature += 1.0 / (NOMINAL_TEMPERATURE + 273.15);       
  temperature = 1.0 / temperature;                            
  temperature -= 273.15;                                    
  temperature = -temperature;

  int soilMoistureValue = getStableReading(SOIL_SENSOR_PIN);
  int waterLevelValue = getStableReading(WATER_LEVEL_SENSOR_PIN);

  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.print(" °C, ");
  Serial.print("Soil Moisture: ");
  Serial.print(soilMoistureValue);
  Serial.print(", Water Level: ");
  Serial.println(waterLevelValue);

  if (temperature > TEMP_THRESHOLD) {
    Serial.println("Fan ON");
    digitalWrite(RELAY_FAN_PIN, LOW);
  } else {
    Serial.println("Fan OFF");
    digitalWrite(RELAY_FAN_PIN, HIGH);
  }

  if (soilMoistureValue > SOIL_MOISTURE_THRESHOLD) {
    Serial.println("Pump ON");
    digitalWrite(RELAY_PUMP_PIN, LOW);
  } else {
    Serial.println("Pump OFF");
    digitalWrite(RELAY_PUMP_PIN, HIGH);
  }

  if (waterLevelValue > WATER_LEVEL_THRESHOLD) {
    Serial.println("Water Level: OK");
    analogWrite(BUZZER_PIN,0);
  } else {
    Serial.println("Water Level: LOW");
    analogWrite(BUZZER_PIN,255);
  }

  delay(1000);
}
