#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// Define the radio module's pins
RF24 radio(9, 10); // CE, CSN pins for NRF24L01

// Define the address for communication
const byte address[6] = "00001";

// Motor control pins (adjust these according to your motor driver)
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5

struct Command {
  bool forward;
  bool backward;
  bool left;
  bool right;
};

void setup() {
  Serial.begin(9600);
  Serial.println("Receiver ready.");

  // Initialize the radio module
  if (!radio.begin()) {
    Serial.println("NRF24L01 initialization failed!");
    while (1); // Stop here if initialization fails
  }

  radio.openReadingPipe(1, address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.startListening();

  // Set motor control pins as OUTPUT
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Initialize motors to stop
  stopMotors();
}

void loop() {
  Command cmd;

  if (radio.available()) {
    radio.read(&cmd, sizeof(cmd)); // Read the received command

    // Print received data for debugging
    Serial.print("Received command: ");
    Serial.print("Forward: ");
    Serial.print(cmd.forward);
    Serial.print(", Backward: ");
    Serial.print(cmd.backward);
    Serial.print(", Left: ");
    Serial.print(cmd.left);
    Serial.print(", Right: ");
    Serial.println(cmd.right);

    // Control the motors based on the received command
    if (cmd.forward) {
      moveForward();
    } else if (cmd.backward) {
      moveBackward();
    } else if (cmd.left) {
      turnLeft();
    } else if (cmd.right) {
      turnRight();
    } else {
      stopMotors();
    }
  }
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  Serial.println("Moving forward...");
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  Serial.println("Moving backward...");
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  Serial.println("Turning left...");
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  Serial.println("Turning right...");
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("Motors stopped...");
}
