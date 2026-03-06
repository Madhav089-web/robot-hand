#include <Servo.h>

// Configuration
const int EMG_PIN = A0;      // Pin connected to EMG sensor signal
const int THRESHOLD = 300;   // Sensitivity trigger (Adjust based on your muscle strength)

// Create Servo objects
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
  // Read the electrical activity of the muscle (0 to 1023)
  int muscleSignal = analogRead(EMG_PIN);
  
  // Debugging: View your muscle signal in the Serial Plotter
  Serial.println(muscleSignal);

  if (muscleSignal > THRESHOLD) {
    closeHand();
  } else {
    openHand();
  }
  
  delay(50); // Small delay for stability
}

void openHand() {
  thumb.write(0);
  index.write(0);
  middle.write(0);
  ring.write(0);
  pinky.write(0);
}

void closeHand() {
  // Move servos to 180 degrees to pull strings/tendons
  thumb.write(180);
  index.write(180);
  middle.write(180);
  ring.write(180);
  pinky.write(180);
}