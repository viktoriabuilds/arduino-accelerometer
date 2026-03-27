/*
 * GY-61 ADXL335 Accelerometer
 * Read X, Y, Z axes and convert to g-force
 */

// Analog input pins
const int xPin = A0;  // X-axis
const int yPin = A1;  // Y-axis
const int zPin = A2;  // Z-axis

// ADXL335 parameters
const float vRef = 3.3;        
const int adcRes = 1023;       // ADC resolution (10-bit)
const float sensitivity = 0.33; // mV/g (330mV/g, datasheet)

// Calibration offsets (adjust these with your readings at rest)
float xOffset = 0.0;
float yOffset = 0.0;
float zOffset = 0.0;

void setup() {
  Serial.begin(9600);
  delay(2000); // Wait for serial monitor to open
  
  Serial.println("GY-61 ADXL335 Accelerometer");
  Serial.println("============================");
  Serial.println("Reading X, Y, Z axes...\n");
  
  // Calibrate at startup (sensor at rest)
  calibrate();
}

void loop() {
  // Read raw analog values
  int xRaw = analogRead(xPin);
  int yRaw = analogRead(yPin);
  int zRaw = analogRead(zPin);
  
  // Convert to voltage (0-5V range)
  float xVolt = (xRaw / (float)adcRes) * vRef;
  float yVolt = (yRaw / (float)adcRes) * vRef;
  float zVolt = (zRaw / (float)adcRes) * vRef;
  
  // Convert voltage to g-force
  // Center voltage is 1.65V (Vref/2), sensitivity is 330mV/g
  float xG = (xVolt - 1.65) / sensitivity;
  float yG = (yVolt - 1.65) / sensitivity;
  float zG = (zVolt - 1.65) / sensitivity;
  
  // Apply calibration offsets
  xG -= xOffset;
  yG -= yOffset;
  zG -= zOffset;
  
  // Calculate total acceleration magnitude
  float totalG = sqrt(xG*xG + yG*yG + zG*zG);
  
  // Display results
  Serial.print("X: ");
  Serial.print(xG, 2);
  Serial.print(" g  |  Y: ");
  Serial.print(yG, 2);
  Serial.print(" g  |  Z: ");
  Serial.print(zG, 2);
  Serial.print(" g  |  Total: ");
  Serial.print(totalG, 2);
  Serial.println(" g");
  
  delay(200); // 5 Hz update rate
}

void calibrate() {
  Serial.println("Calibrating... Keep sensor still!");
  delay(2000);
  
  float xSum = 0, ySum = 0, zSum = 0;
  int samples = 50;
  
  for (int i = 0; i < samples; i++) {
    int xRaw = analogRead(xPin);
    int yRaw = analogRead(yPin);
    int zRaw = analogRead(zPin);
    
    float xVolt = (xRaw / (float)adcRes) * vRef;
    float yVolt = (yRaw / (float)adcRes) * vRef;
    float zVolt = (zRaw / (float)adcRes) * vRef;
    
    xSum += (xVolt - 1.65) / sensitivity;
    ySum += (yVolt - 1.65) / sensitivity;
    zSum += (zVolt - 1.65) / sensitivity;
    
    delay(50);
  }
  
  xOffset = xSum / samples;
  yOffset = ySum / samples;
  zOffset = (zSum / samples) - 1.0; // Z should read ~1g when at rest
  
  Serial.print("Calibration complete. Offsets - X: ");
  Serial.print(xOffset, 3);
  Serial.print(", Y: ");
  Serial.print(yOffset, 3);
  Serial.print(", Z: ");
  Serial.println(zOffset, 3);
  Serial.println();
}

