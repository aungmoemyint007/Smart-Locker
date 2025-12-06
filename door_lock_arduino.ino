
#include <Keypad.h>
#include <Servo.h>

// Define the keypad
const byte ROW_NUM    = 4; // four rows
const byte COLUMN_NUM = 4; // four columns

char keys[ROW_NUM][COLUMN_NUM] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte pin_rows[ROW_NUM] = {9, 8, 7, 6};  // Connect to the row pinouts of the keypad
byte pin_column[COLUMN_NUM] = {5, 4, 3, 2};  // Connect to the column pinouts of the keypad

Keypad keypad = Keypad( makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM );

// Define the servo motor
Servo doorLock;

// Set passcode
String passcode = "1234"; // The passcode to unlock the door
String enteredCode = "";

// Define servo positions
int lockPosition = 0;   // Lock position (servo at 0 degrees)
int unlockPosition = 90; // Unlock position (servo at 90 degrees)

void setup() {
  // Start serial monitor for debugging
  Serial.begin(9600);

  // Attach the servo motor to pin 9
  doorLock.attach(9);

  // Set the initial servo position to locked
  doorLock.write(lockPosition);
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    // Display key pressed on Serial Monitor
    Serial.println(key);

    // If '*' is pressed, clear the entered code
    if (key == '*') {
      enteredCode = "";
    }
    // If '#' is pressed, check the entered code
    else if (key == '#') {
      if (enteredCode == passcode) {
        Serial.println("Access Granted");
        doorLock.write(unlockPosition);  // Unlock the door
        delay(5000);  // Wait for 5 seconds
        doorLock.write(lockPosition);    // Lock the door again after 5 seconds
      } else {
        Serial.println("Access Denied");
      }
      enteredCode = "";  // Clear entered code after check
    } else {
      // Add the key to the entered code
      enteredCode += key;
    }
  }
}
