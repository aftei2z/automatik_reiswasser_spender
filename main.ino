#include "HX711.h"

HX711 scale;

// Load Cell Pins
#define DOUT  A2
#define CLK   A3
#define RELAY_PIN A0

float target_kg = 1.0;
float calibration_factor = 420.0;


void setup() {
  Serial.begin(9600);
  // setup cell load
  Serial.println("Initializing the scale");
  scale.begin(DOUT, CLK);
  scale.set_scale(calibration_factor);

  // setup relay
  digitalWrite(RELAY_PIN, HIGH);
}

void loop() {
  if (scale.is_ready()) {
    long reading = scale.read();
    float current_weight = scale.get_units(10); 
    Serial.print("Weight: ");
    Serial.print(current_weight, 2); // Print with 3 decimal places
    Serial.println(" kg");
    if(current_weight > 0.3 && current_weight < target_kg){
      digitalWrite(RELAY_PIN, LOW); // Turn Relay ON (assuming Active LOW)
      Serial.println("Relay: ACTIVE (Filling...)");
      delay(100);
    }else{
      digitalWrite(RELAY_PIN, HIGH);
      Serial.println("RELAY NOT ACTIVE");
      delay(1000);
    }
  } else {
    Serial.println("HX711 not found.");
    delay(1000);
  }
}
