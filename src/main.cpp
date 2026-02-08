#include <Arduino.h>

#define LED_PIN 2
unsigned long startTime = 0;
const unsigned long RUN_DURATION = 60000; // 60 seconds (1 minute)
bool programRunning = true;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  
  startTime = millis();
  
  Serial.println("\n\n=== ESP32 Timed Test ===");
  Serial.println("Program will run for 60 seconds");
  Serial.printf("Start time: %lu ms\n\n", startTime);
}

void loop() {
  unsigned long currentTime = millis();
  unsigned long elapsed = currentTime - startTime;
  
  // Check if 1 minute has passed
  if (elapsed >= RUN_DURATION && programRunning) {
    programRunning = false;
    digitalWrite(LED_PIN, LOW); // Turn off LED
    Serial.println("\n\n╔════════════════════════════════════╗");
    Serial.println("║   1 MINUTE COMPLETE - STOPPED!    ║");
    Serial.println("╚════════════════════════════════════╝");
    Serial.printf("Total runtime: %lu seconds\n", elapsed / 1000);
    Serial.println("Program ended. Reset ESP32 to run again.");
    
    // Stop the program
    while(true) {
      delay(1000); // Infinite loop - program stops here
    }
  }
  
  // Only run if still within 1 minute
  if (programRunning) {
    // Blink LED
    digitalWrite(LED_PIN, HIGH);
    Serial.printf("LED ON  | Time: %2lu sec | Remaining: %2lu sec\n", 
                  elapsed / 1000, (RUN_DURATION - elapsed) / 1000);
    delay(500);
    
    digitalWrite(LED_PIN, LOW);
    Serial.printf("LED OFF | Time: %2lu sec | Remaining: %2lu sec\n", 
                  elapsed / 1000, (RUN_DURATION - elapsed) / 1000);
    delay(500);
  }
}