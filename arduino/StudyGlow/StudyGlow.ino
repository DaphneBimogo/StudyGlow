// StudyGlow - Smart Moodlight

// Light sensor 
const int ldrPin = A0;

// Ultrasonic sensor
const int trigPin = 9;
const int echoPin = 10;

// Joystick
const int joystickX = A1;
const int joystickY = A2;
const int joystickButton = 2;

// RGB LED
const int redPin = 3;
const int greenPin = 5;
const int bluePin = 6;

// StudyGlow thresholds
int lightThreshold = 60; // if the LDR reading is below 60 StudyGlow considers the environment relatively dark
float distanceThreshold = 30.0; // if a valid distance measurement is below 30cm, StudyGlow triggers a proximity alert
int highLightThreshold =400; // if the LDR reading is above 400 StudyGLow consideres the environment to be too bright

// StudyGlow operating mode
bool automaticMode = true;
bool previousButtonState = false;

// Joystick movement thresholds
const int joystickLowThreshold = 200;
const int joystickHighThreshold = 800;

// Current LED colour
String currentColor = "OFF"; // This variable allows Arduino to remember the current LED colour and communicate it to Node-RED

void setup() {
  Serial.begin(9600);

  pinMode(ldrPin, INPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(joystickX, INPUT);
  pinMode(joystickY, INPUT);
  pinMode(joystickButton, INPUT_PULLUP);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

}

void loop() {

  receiveCommands();
  
  int light = readLightLevel();
  float distance = readDistance();

  int x = readJoystickX();
  int y = readJoystickY();

  bool pressed = isButtonPressed();
  updateMode(pressed);

  // Controls the LED depending on the operating mode
  if (automaticMode) {
    updateMoodlight(light, distance);
  }
  else {
    updateManualColor(x, y);
  }

  // Sends measurements to Node-RED
  sendData(light, distance, x, y, pressed);

  delay(500);
}
// Reads the ambient light level
int readLightLevel() {
  int lightValue = analogRead(ldrPin);
  return lightValue;
}
// Measures the distance of an object
float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }
  
  float distance = duration * 0.0343 / 2;

  return distance;
}
//Read the joystick X-axis
int readJoystickX() {
  return analogRead(joystickX);
}

// Reads the joystick Y-axis
int readJoystickY() {
  return analogRead(joystickY);
}

// Checks if the joystick button is pressed
bool isButtonPressed() {
  return digitalRead(joystickButton) == LOW;
}
// Controls the RGB LED colour
void setColor(int red, int green, int blue) {
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);

  if (red == 255 && green == 0 && blue == 0) {
    currentColor = "RED";
  }
  else if (red == 255 && green == 255 && blue == 0) {
    currentColor = "YELLOW";
  }
  else if (red == 0 && green == 0 && blue == 255) {
    currentColor = "BLUE";
  }
  else if (red == 0 && green == 255 && blue == 0) {
    currentColor = "GREEN";
  }
  else if (red == 255 && green == 0 && blue == 255) {
    currentColor = "PURPLE";
  }
  else {
    currentColor = "UNKNOWN";
  }
}
// Updates the moodlight based on sensor measurements
void updateMoodlight(int light, float distance) {

  // Checks if an object is too close
  if (distance > 0 && distance < distanceThreshold) {
    setColor(255, 0, 0);
  }
  // Checks if the environment is too dark
  else if (light < lightThreshold) {
    setColor(255, 255, 0);
  }
  // Checks if the environment is too bright
  else if (light > highLightThreshold) {
    setColor(0, 0, 255);
  }
  // Displays green when no alert condition is detected
  else {
    setColor(0, 255, 0);
  }
}
// Switches between automatic and manual modes
void updateMode(bool pressed) {

  if (pressed && !previousButtonState) {
    automaticMode = !automaticMode;
  }

  previousButtonState = pressed;
}
// Controls the LED colour using the joystick
void updateManualColor(int x, int y) {

  // Up - Red
  if (x > joystickHighThreshold) {
    setColor(255, 0, 0);
  }
  // Down - Blue
  else if (x < joystickLowThreshold) {
    setColor(0, 0, 255);
  }
  // Left - Green
  else if (y < joystickLowThreshold) {
    setColor(0, 255, 0);
  }
  // Right - Purple
  else if (y > joystickHighThreshold) {
    setColor(255, 0, 255);
  }
}
// Sends StudyGlow data to Node-RED in JSON format
void sendData(int light, float distance, int x, int y, bool pressed) {

  Serial.print("{\"light\":");
  Serial.print(light);

  Serial.print(",\"distance\":");
  Serial.print(distance);

  Serial.print(",\"joystickX\":");
  Serial.print(x);

  Serial.print(",\"joystickY\":");
  Serial.print(y);

  Serial.print(",\"button\":");
  Serial.print(pressed);

  Serial.print(",\"mode\":\"");

  if (automaticMode) {
    Serial.print("AUTO");
  }
  else {
    Serial.print("MANUAL");
  }

  Serial.print("\",\"colour\":\"");
  Serial.print(currentColor);

  // Send the current light threshold
  Serial.print("\",\"lightThreshold\":");
  Serial.print(lightThreshold);

  // Send the current distance threshold
  Serial.print(",\"distanceThreshold\":");
  Serial.print(distanceThreshold);

  // Close the JSON object and start a new line
  Serial.println("}");
}
// Receives commands from Node-RED
void receiveCommands() {

  if (Serial.available() > 0) {

    String command = Serial.readStringUntil('\n');
    command.trim();

    if (command.startsWith("LIGHT:")) {
      int newThreshold = command.substring(6).toInt();

      if (newThreshold > 0 && newThreshold < highLightThreshold) {
        lightThreshold = newThreshold;
      }
    }

    else if (command.startsWith("DISTANCE:")) {
      float newThreshold = command.substring(9).toFloat();

      if (newThreshold >= 2 && newThreshold <= 400) {
        distanceThreshold = newThreshold;
      }
    }
  }
}
