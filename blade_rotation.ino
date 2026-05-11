/*
 * Rotating Blade Controller
 * 
 * This project uses an Arduino to control a DC motor (rotating blade) 
 * via a relay module. A push button is used to toggle the blade ON and OFF.
 * 
 * Components:
 * - Arduino (Uno/Nano/Mega)
 * - 1-Channel Relay Module
 * - DC Motor (with blade)
 * - Push Button
 * - External Power Supply for the Motor
 * 
 * Connections:
 * - Relay IN pin  -> Arduino Digital Pin 8
 * - Button pin    -> Arduino Digital Pin 2 (connect other side to GND)
 * - Motor         -> Connected through the Relay's Normally Open (NO) contacts
 */

const int RELAY_PIN = 8;     // Pin connected to the Relay's signal pin
const int BUTTON_PIN = 2;    // Pin connected to the push button

// Variables to keep track of state
int bladeState = LOW;         // Current state of the blade (LOW = OFF, HIGH = ON)
int lastButtonState = HIGH;   // Previous state of the button (Internal Pullup makes it HIGH when unpressed)
int currentButtonState;       // Current state of the button

// Variables for switch debouncing
unsigned long lastDebounceTime = 0;  
unsigned long debounceDelay = 50;    

void setup() {
  // Initialize serial communication for debugging purposes
  Serial.begin(9600);
  Serial.println("Rotating Blade Project Initialized.");

  // Configure the relay pin as an output
  pinMode(RELAY_PIN, OUTPUT);
  
  // Configure the button pin as an input with an internal pull-up resistor.
  // This means the pin reads HIGH when the button is not pressed, and LOW when pressed.
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  // Ensure the relay (and thus the blade) is initially OFF
  // Note: Some relay modules are Active LOW (meaning LOW turns them ON). 
  // If your relay turns on immediately, change this to HIGH and invert the logic in the loop.
  digitalWrite(RELAY_PIN, LOW);
}

void loop() {
  // Read the state of the switch into a local variable
  int reading = digitalRead(BUTTON_PIN);

  // Check to see if you just pressed the button
  // (i.e. the input went from HIGH to LOW), and you've waited long enough
  // since the last press to ignore any noise (debounce):

  if (reading != lastButtonState) {
    // Reset the debouncing timer
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // Whatever the reading is at, it's been there for longer than the debounce
    // delay, so take it as the actual current state:

    // If the button state has changed:
    if (reading != currentButtonState) {
      currentButtonState = reading;

      // Only toggle the blade if the new button state is LOW (button is pressed)
      if (currentButtonState == LOW) {
        bladeState = !bladeState;
        
        // Output the new state to the relay
        digitalWrite(RELAY_PIN, bladeState);
        
        // Print the status to the Serial Monitor
        if (bladeState == HIGH) {
          Serial.println("Blade turned ON");
        } else {
          Serial.println("Blade turned OFF");
        }
      }
    }
  }

  // Save the reading. Next time through the loop, it'll be the lastButtonState:
  lastButtonState = reading;
}
