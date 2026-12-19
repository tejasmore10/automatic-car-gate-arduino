/*
 * Automatic Car Gate
 * ------------------
 * Measures distance with an ultrasonic sensor (trigger/echo type). When an
 * object is detected closer than 20 cm, a servo-driven gate opens for
 * 3 seconds and then closes again.
 *
 * Originally stored as car_gets_open/car_gets_open.ino; renamed to match the
 * sketch folder (required by the Arduino IDE). Logic is unchanged - only
 * comments were added.
 *
 * Board : not recorded in the original files
 * Libs  : Servo (bundled with the Arduino IDE)
 */

#include <Servo.h>

Servo gateServo;

const int trigPin = 9;    // ultrasonic sensor trigger
const int echoPin = 10;   // ultrasonic sensor echo

long duration;            // echo pulse length in microseconds
int distance;             // calculated distance in cm

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  gateServo.attach(3);  // Servo connected to pin 3
  gateServo.write(0);   // Gate closed initially
  
  Serial.begin(9600);   // distance readings are printed here
}

void loop() {
  // Send ultrasonic pulse (10 us HIGH on the trigger pin)
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read echo: time the echo pin stays HIGH (default pulseIn timeout, 1 s)
  duration = pulseIn(echoPin, HIGH);
  
  // Calculate distance: speed of sound ~0.034 cm/us, halved for the round trip
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  // If car detected (closer than 20 cm; 0 means no echo was received)
  if (distance > 0 && distance < 20) {
    gateServo.write(90);  // Open gate
    delay(3000);          // Keep open for 3 seconds
    gateServo.write(0);   // Close gate
  }

  delay(500);
}
