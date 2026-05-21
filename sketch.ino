#include <Wire.h>
#include <Servo.h>
#include <MPU6050.h>

// Create Servo objects for each servo motor
Servo servoX;  // For X-axis (Accelerometer X)
Servo servoY;  // For Y-axis (Accelerometer Y)
Servo servoZ;  // For Z-axis (Accelerometer Z)

// MPU6050 object
MPU6050 mpu;

// Define LED pins for each axis
const int ledXPin = 3;  // LED for X-axis movement
const int ledYPin = 4;  // LED for Y-axis movement
const int ledZPin = 5;  // LED for Z-axis movement

// Variables to store the previous accelerometer values
int16_t prevAx = 0, prevAy = 0, prevAz = 0;

void setup() {
  // Attach each servo to a PWM pin
  servoX.attach(9);   // Servo for X-axis attached to pin 9
  servoY.attach(10);  // Servo for Y-axis attached to pin 10
  servoZ.attach(11);  // Servo for Z-axis attached to pin 11

  // Set LED pins as output
  pinMode(ledXPin, OUTPUT);
  pinMode(ledYPin, OUTPUT);
  pinMode(ledZPin, OUTPUT);

  // Initialize the serial monitor for debugging
  Serial.begin(9600);

  // Initialize MPU6050
  Wire.begin();
  mpu.initialize();

  // Check MPU6050 connection
  if (!mpu.testConnection()) {  
    Serial.println("MPU6050 connection failed");
    while (1);
  }
  Serial.println("MPU6050 connected!");
}

void loop() {
  // Get raw data from the MPU6050
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Map accelerometer values (ax, ay, az) to servo positions (0 to 180 degrees)
  int servoXPos = map(ax, -32768, 32767, 0, 180);  // X-axis to servoX
  int servoYPos = map(ay, -32768, 32767, 0, 180);  // Y-axis to servoY
  int servoZPos = map(az, -32768, 32767, 0, 180);  // Z-axis to servoZ

  // Set servo positions
  servoX.write(servoXPos);
  servoY.write(servoYPos);
  servoZ.write(servoZPos);

  // Check for movement and turn on/off LEDs based on movement in each axis
  if (ax != prevAx) {
    digitalWrite(ledXPin, HIGH);  // Turn on LED for X-axis
  } else {
    digitalWrite(ledXPin, LOW);   // Turn off LED for X-axis
  }

  if (ay != prevAy) {
    digitalWrite(ledYPin, HIGH);  // Turn on LED for Y-axis
  } else {
    digitalWrite(ledYPin, LOW);   // Turn off LED for Y-axis
  }

  if (az != prevAz) {
    digitalWrite(ledZPin, HIGH);  // Turn on LED for Z-axis
  } else {
    digitalWrite(ledZPin, LOW);   // Turn off LED for Z-axis
  }

  // Store the current accelerometer values for the next comparison
  prevAx = ax;
  prevAy = ay;
  prevAz = az;

  // Debug output to serial monitor
  Serial.print("Accel X: ");
  Serial.print(ax);
  Serial.print(" Accel Y: ");
  Serial.print(ay);
  Serial.print(" Accel Z: ");
  Serial.println(az);

  // Small delay before the next loop iteration
  delay(200);  // ~50Hz loop rate
}

