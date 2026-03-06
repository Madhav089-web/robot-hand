#include <Servo.h>

// Define pins
const int EMG_PIN = A0;      // EMG Sensor connected to Analog A0
const int THRESHOLD = 400;   // Adjust this based on your muscle strength

// Create servo objects
Servo thumb, index, middle, ring, pinky;

void setup() {
  Serial.begin(9600);
  
  // Attach servos to digital pins
  thumb.attach(3);
  index.attach(5);
  middle.attach(6);
  ring.attach(9);
  pinky.attach(10);
  
  // Initialize hand to open position (0 degrees)
  openHand();
}

void loop() {
  int sensorValue = analogRead(EMG_PIN); // Read muscle activity
  
  // Optional: Debugging via Serial Plotter
  Serial.println(sensorValue);

  if (sensorValue > THRESHOLD) {
    closeHand();
    delay(500); // Hold the grip
  } else {
    openHand();
  }
  
  delay(50); // Small stability delay
}

void openHand() {
  thumb.write(0);
  index.write(0);
  middle.write(0);
  ring.write(0);
  pinky.write(0);
}

void closeHand() {
  // Move servos to 150-180 degrees to pull tendons
  thumb.write(150);
  index.write(150);
  middle.write(150);
  ring.write(150);
  pinky.write(150);
}