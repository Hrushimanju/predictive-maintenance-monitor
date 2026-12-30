#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize LCD (Address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int MPU = 0x68; // MPU6050 I2C address

// Motor Driver Pins (L9110S)
const int motorPWM = 5; // Controls speed
const int motorDIR = 6; // Controls direction

// Vibration Analysis Variables
float baselineVibration = 0;
bool isCalibrating = true;
int sampleCount = 0;
const int calibrationSamples = 100;

// The "Anomaly" trigger point. Adjust this up or down later!
float threshold = 0.50; 

void setup() {
  Serial.begin(115200);
  Wire.begin();
  
  // 1. Setup LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Booting..");

  // 2. Wake up MPU6050 Sensor
  Wire.beginTransmission(MPU);
  Wire.write(0x6B); // Power management register
  Wire.write(0);    // Set to 0 to wake it up
  Wire.endTransmission(true);

  // 3. Setup Motor
  pinMode(motorPWM, OUTPUT);
  pinMode(motorDIR, OUTPUT);
  
  // Start the motor at medium speed (150 out of 255)
  digitalWrite(motorDIR, LOW);
  analogWrite(motorPWM, 255); 
  
  delay(1500);
  lcd.clear();
  lcd.print("Calibrating...");
}

void loop() {
  // Request Accelerometer data from MPU6050
  Wire.beginTransmission(MPU);
  Wire.write(0x3B); // Starting register
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 6, true);
  
  // Read X, Y, Z raw data
  int16_t AcX = Wire.read() << 8 | Wire.read();
  int16_t AcY = Wire.read() << 8 | Wire.read();
  int16_t AcZ = Wire.read() << 8 | Wire.read();
  
  // Convert raw data to approximate G-Force
  float gX = AcX / 16384.0;
  float gY = AcY / 16384.0;
  float gZ = AcZ / 16384.0;
  
  // Calculate total vibration magnitude
  float currentVibration = sqrt(sq(gX) + sq(gY) + sq(gZ));
  
  // Calibration Phase: Learn what "normal" feels like
  if (isCalibrating) {
    baselineVibration += currentVibration;
    sampleCount++;
    if (sampleCount >= calibrationSamples) {
      baselineVibration /= calibrationSamples; // Find the average
      isCalibrating = false;
      lcd.clear();
    }
    delay(50);
    return; // Skip the rest of the loop until calibrated
  }
  
  // Calculate how far current vibration deviates from the baseline
  float deviation = abs(currentVibration - baselineVibration);
  
  // Print to Serial (Formatted for Python/Serial Plotter)
  Serial.print(deviation);
  Serial.print(",");
  Serial.println(threshold);
  
  // Anomaly Detection Logic
  if (deviation > threshold) {
    lcd.setCursor(0, 0);
    lcd.print("Status: ANOMALY!");
    lcd.setCursor(0, 1);
    lcd.print("Dev: ");
    lcd.print(deviation);
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Status: NORMAL  ");
    lcd.setCursor(0, 1);
    lcd.print("Dev: ");
    lcd.print(deviation);
  }
  
  delay(50); // Small delay to stabilize the data stream
}