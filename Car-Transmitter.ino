#include <Wire.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <MPU6050.h>

// Define the radio module's pins
RF24 radio(9, 10); // CE, CSN pins for NRF24L01
MPU6050 mpu;

// Define the address for communication
const byte address[6] = "00001";

// Define the threshold for gesture detection
#define THRESHOLD 5000 // Adjust this threshold for better sensitivity

struct Command {
  bool forward;
  bool backward;
  bool left;
  bool right;
};

void setup() {
  Serial.begin(9600);
  Serial.println("Transmitter ready.");

  // Initialize the radio module
  if (!radio.begin()) {
    Serial.println("NRF24L01 initialization failed!");
    while (1); // Stop here if initialization fails
  }

  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_HIGH);

  // Initialize MPU6050
  Wire.begin();
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed!");
    while (1); // Stop if the MPU6050 is not connected
  }

  Serial.println("MPU6050 initialized.");
}

void loop() {
  Command cmd;
  cmd.forward = false;
  cmd.backward = false;
  cmd.left = false;
  cmd.right = false;

  // Read the accelerometer values
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  // Check gestures based on accelerometer values
  if (ay > THRESHOLD) {  // Forward gesture (tilting forward)
    cmd.forward = true;
    Serial.println("Forward command detected.");
  }
  else if (ay < -THRESHOLD) {  // Backward gesture (tilting backward)
    cmd.backward = true;
    Serial.println("Backward command detected.");
  }
  else if (ax > THRESHOLD) {  // Left gesture (tilting left)
    cmd.left = true;
    Serial.println("Left command detected.");
  }
  else if (ax < -THRESHOLD) {  // Right gesture (tilting right)
    cmd.right = true;
    Serial.println("Right command detected.");
  }

  // Send the command to the receiver
  radio.write(&cmd, sizeof(cmd));

  delay(200);  // Delay for gesture detection stability
}
