#include <Wire.h> // I2C communication for EEPROM
#include <Keypad.h> // Keypad handling library
#include <LiquidCrystal.h> // LCD control library
#include <Servo.h> // Servo motor control

#define EEPROM_ADDR 0x50 // 24C256 base I2C address
#define PASSWORD_LENGTH 4 // Passwords are 4 characters long
#define NUM_PASSWORDS 5 // Total number of stored passwords

const uint8_t ledPin = PC13; // On-board LED pin
const uint8_t servoPin = PA8; // Servo control pin
const uint8_t buzzerPin = PA9; // Buzzer pin
const int trigPin = PB13; // Ultrasonic sensor trigger pin
const int echoPin = PB12; // Ultrasonic sensor echo pin

LiquidCrystal lcd(PB4, PB11, PB0, PB8, PB9, PB10); // LCD pin setup
Servo myServo; // Servo motor object

const byte ROWS = 4; // 4 rows on keypad
const byte COLS = 4; // 4 columns on keypad

char keys[ROWS][COLS] = { // Keypad key map - it works upside down for some reason
  {'D','#','0','*'},
  {'C','9','8','7'},
  {'B','6','5','4'},
  {'A','3','2','1'}
};

byte rowPins[ROWS] = {PA4, PA5, PA6, PA7}; // STM32 pin connections for keypad rows
byte colPins[COLS] = {PA0, PA1, PA2, PA3}; // STM32 pin connections for keypad columns

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS); // Keypad object

String inputBuffer = ""; // Stores entered key sequence
long duration; // For ultrasonic pulse duration
int distance; // Measured distance in cm
const int threshold = 20; // Distance threshold to trigger backlight
const unsigned long cooldownTime = 5000; // Time to turn off backlight (ms)
unsigned long lastSeenTime = 0; // Last time motion detected
int lockstate = 0; // 0 = locked, 1 = unlocked
bool keypadEnabled = true; // Enables or disables input (except * and #)
int matchedIndex = -1; // Index of matched password slot
const int irPin = PB1; // IR input pin
const int backlightControlPin = PB5; // Pin to control LCD backlight transistor


// Write password and Read password EEPROM functions I really dont know how they work. I took a code that works in Arduino Nano and pasted it here and saw that it works.
// Write password to EEPROM only if changed
void writePasswordToEEPROM(int index, const String& password) {
  String existing = readPasswordFromEEPROM(index); // Read existing password
  if (existing == password) return; // Avoid overwriting same data as EEPROM has limited writes, close to 10000

  int addr = index * PASSWORD_LENGTH; // EEPROM address offset
  Wire.beginTransmission(EEPROM_ADDR);
  Wire.write((int)(addr >> 8)); // Send MSB
  Wire.write((int)(addr & 0xFF)); // Send LSB
  for (int i = 0; i < PASSWORD_LENGTH; i++) {
    Wire.write(password[i]); // Write each character
  }
  Wire.endTransmission();
  delay(5); // EEPROM write delay
}

// Read password from EEPROM at given index
String readPasswordFromEEPROM(int index) {
  int addr = index * PASSWORD_LENGTH; // Address offset
  char result[PASSWORD_LENGTH + 1] = {0}; // Buffer to store result

  Wire.beginTransmission(EEPROM_ADDR);
  Wire.write((int)(addr >> 8)); // MSB
  Wire.write((int)(addr & 0xFF)); // LSB
  Wire.endTransmission();

  Wire.requestFrom(EEPROM_ADDR, PASSWORD_LENGTH); // Request characters
  int i = 0;
  while (Wire.available() && i < PASSWORD_LENGTH) {
    result[i++] = Wire.read(); // Read into buffer
  }
  return String(result); // Convert to String and return
}

// Play short beep
void beep() {
  tone(buzzerPin, 3100, 200); // 3.1 kHz, 200 ms
}

// Move servo to specified angle
void rotateServo(int angle) {
  myServo.write(angle); // Set servo angle
}

// Turn LCD backlight ON
void turnBacklightOn() {
  digitalWrite(backlightControlPin, HIGH); // Enable transistor
}

// Turn LCD backlight OFF
void turnBacklightOff() {
  digitalWrite(backlightControlPin, LOW); // Disable transistor
}

// Check distance using ultrasonic sensor and control backlight
void checkDistance() {
  digitalWrite(trigPin, LOW); // Clear trigger
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); // Send trigger pulse
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW); // Stop pulse

  duration = pulseIn(echoPin, HIGH, 30000); // Wait for echo (max 30 ms)
  distance = duration * 0.017; // Convert to cm

  if (distance > 0 && distance < threshold) {
    lastSeenTime = millis(); // Update motion time
    turnBacklightOn(); // Turn backlight ON
  } else if (millis() - lastSeenTime > cooldownTime) {
    turnBacklightOff(); // Turn backlight OFF after timeout
  }
}

// ----------- SETUP SECTION -----------
void setup() {
  Wire.setSDA(PB7); // SDA pin setup
  Wire.setSCL(PB6); // SCL pin setup
  Wire.begin(); // Start I2C - a data communication method that can be done using just 2 wires.

  pinMode(backlightControlPin, OUTPUT); // Backlight control
  digitalWrite(backlightControlPin, HIGH); // Turn on backlight

  lcd.setCursor(0, 0); //An LCD screen has 16 x 2 blocks. When Cursor is set to 0,0, the first row and first block is selected

  pinMode(trigPin, OUTPUT); // Ultrasonic trigger
  pinMode(echoPin, INPUT); // Ultrasonic echo

  pinMode(irPin, INPUT); // IR sensor
  pinMode(buzzerPin, OUTPUT); digitalWrite(buzzerPin, HIGH); // Buzzer
  pinMode(ledPin, OUTPUT); digitalWrite(ledPin, HIGH); // LED
  pinMode(servoPin, OUTPUT); // Servo control

  lcd.begin(16, 2); // Init LCD
  //intro(); // Show welcome message
  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");

  myServo.attach(PA8); // Attach servo to pin
  myServo.write(0); // Default locked - the device will stay locked when turned on
}

// Show startup messages
void intro(){
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("Welcome to STM32");
  lcd.setCursor(0, 1); lcd.print("  Keypad Lock!");
  delay(5000);

  lcd.clear(); lcd.setCursor(0, 0); lcd.print("Halimatus Sadia");
  lcd.setCursor(0, 1); lcd.print("   2131989642");
  delay(2500);

  lcd.clear(); lcd.setCursor(0, 0); lcd.print("  Aciea Begum");
  lcd.setCursor(0, 1); lcd.print("   2132408642");
  delay(2500);

  lcd.clear(); lcd.setCursor(0, 0); lcd.print("Nafis Alam Khan");
  lcd.setCursor(0, 1); lcd.print("   2132356642");
  delay(2500);

  lcd.clear(); lcd.setCursor(0, 0); lcd.print("Mostakim Hossain");
  lcd.setCursor(0, 1); lcd.print("   2131545042");
  delay(2500);
}

// Long beep for errors
void longBeep(){
  tone(buzzerPin, 3100, 2000); // 2 second beep
}

// Two short beeps for success
void doubleBeep() {
  tone(buzzerPin, 3100, 200); delay(250);
  tone(buzzerPin, 3100, 200); // Two beeps with pause
}

bool checkIRActivity() {
  if (analogRead(irPin) <= 600) {
    if (lockstate == 1) { // If already unlocked
      rotateServo(0); // Lock
      lockstate = 0;
      inputBuffer = "";
      keypadEnabled = true;
      lcd.clear(); lcd.setCursor(0, 0);
      lcd.print("Locked (IR)");
    } else { // If locked, unlock
      rotateServo(180);
      lockstate = 1;
      keypadEnabled = false;
      lcd.clear(); lcd.setCursor(0, 0);
      lcd.print("Unlocked (IR)");
    }

    delay(500); // debounce
    return true; // signal: IR triggered, skip rest
  }

  return false; // No IR event
}

// ----------- MAIN LOOP -----------
void loop() {

  if (checkIRActivity()) return;

  // KeypadEnabled variable importance. When device unlocks after user enters correct password, the user is shown "# to change password" and "press * to lock".
  // The user should not be allowed to press something else besides * and # so keypadEnabled is set to false. 


  checkDistance(); // Check if motion detected

  if (inputBuffer.length() == 0 && lockstate == 0) {
    lcd.clear(); lcd.setCursor(0, 0);
    lcd.print("Enter Password:");
    lcd.setCursor(0, 1); // Show prompt only once
  }

  // if (analogRead(irPin) <= 600) { // Manual toggle lock with IR
  //   if (lockstate == 1) {
  //     rotateServo(0); lockstate = 0; // Lock
  //   } else {
  //     rotateServo(180); lockstate = 1; // Unlock
  //   }
  //   delay(200); // Debounce
  // }

  char key = keypad.getKey(); // Get key press

  if (key) {
    beep(); // Sound feedback when button is pressed

    if (key == '*') { // Lock and reset
      rotateServo(0); lockstate = 0;
      keypadEnabled = true;
      lcd.clear(); lcd.setCursor(0, 0); lcd.print("Locked");
      delay(1000); inputBuffer = "";
    } 
    else if (key == '#') {
      if (inputBuffer == "ABCD") { // Special admin code to display all passwords
        lcd.clear(); lcd.setCursor(0, 0); lcd.print("Showing Passcodes");
        delay(1000);
        for (int i = 0; i < NUM_PASSWORDS; i++) {
          String p = readPasswordFromEEPROM(i); // will read specific index from eeprom
          lcd.clear(); lcd.setCursor(0, 0); lcd.print("Slot "); lcd.print(i + 1);
          lcd.setCursor(0, 1); lcd.print(p); //prints the value stored in specific index
          delay(2000);
        }
        lcd.clear(); lcd.setCursor(0, 0); lcd.print("Enter Password:");
        inputBuffer = ""; return;
      }

      if (lockstate == 1 && inputBuffer.length() == 0) { // Change password mode
        keypadEnabled = true; lcd.clear(); lcd.setCursor(0, 0); lcd.print("Change to:");
        inputBuffer = "";
        while (inputBuffer.length() < 4) { // < 4 because our passwords are 4 digit for now. We can change this value to increase password digits if needed.
          char newKey = keypad.getKey();
          if (newKey && ((newKey >= '0' && newKey <= '9') || (newKey >= 'A' && newKey <= 'D'))) {
            inputBuffer += newKey;
            lcd.setCursor(inputBuffer.length() - 1, 1);
            lcd.print(newKey);
            beep(); delay(250);
          }
        }

        writePasswordToEEPROM(matchedIndex, inputBuffer); // Update EEPROM
        lcd.clear(); lcd.print("Updated!"); delay(2000);
        inputBuffer = ""; keypadEnabled = false;
        lcd.clear(); lcd.setCursor(0, 0); lcd.print("'#' change pass");
        lcd.setCursor(0, 1); lcd.print("Press * to lock");
      } 
      else if (inputBuffer.length() >= 4) { // Check entered password
        matchedIndex = -1;
        for (int i = 0; i < NUM_PASSWORDS; i++) {
          if (inputBuffer == readPasswordFromEEPROM(i)) {
            matchedIndex = i; break;
          }
        }

        lcd.clear(); lcd.setCursor(0, 0);
        if (matchedIndex != -1) {
          lcd.print("Access Granted"); doubleBeep();
          rotateServo(180); lockstate = 1;
          keypadEnabled = false; delay(1000);
          lcd.clear(); lcd.setCursor(0, 0); lcd.print("'#' change pass");
          lcd.setCursor(0, 1); lcd.print("Press * to lock");
        } else {
          lcd.print("Incorrect"); longBeep(); delay(2000);
        }

        inputBuffer = "";
      }
    }
    else if (keypadEnabled && ((key >= '0' && key <= '9') || (key >= 'A' && key <= 'D'))) {
      inputBuffer += key; // Add to buffer
      lcd.setCursor(0, 1); lcd.print(inputBuffer); // Display input
    }
  }

  delay(100); // Small delay for stability
}
