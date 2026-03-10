# Hand Gesture Controlled RC Car

A project that allows you to control an RC car using hand gestures through Arduino and wireless communication.

## Components

- Arduino-based transmitter (hand controller)
- Arduino-based receiver (RC car)
- Wireless communication modules
- Gesture detection sensors

## Files

- `Car-Transmitter.ino` - Code for the hand gesture transmitter
- `Car-receiver.ino` - Code for the RC car receiver
- `Schematic_Hand+Gesture+Car+Tx_2021-04-17.pdf` - Transmitter circuit schematic
- `Schematic_Hand+Gesture+Car+Rx_2021-04-17.pdf` - Receiver circuit schematic

## How it Works

1. The hand controller detects gestures using sensors
2. Gesture data is transmitted wirelessly to the RC car
3. The receiver processes the commands and controls the motors

## Demo

See the demonstration video for the project in action.

## Requirements

- Arduino IDE
- Required Arduino libraries
- Hardware components as specified in schematics

## Setup

1. Assemble the circuits according to the provided schematics
2. Upload the transmitter code to the hand controller Arduino
3. Upload the receiver code to the RC car Arduino
4. Power on both devices and test gesture controls
