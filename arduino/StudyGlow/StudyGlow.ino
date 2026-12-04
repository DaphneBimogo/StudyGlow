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
  int light = readLightLevel();

  Serial.print("Light level: ");
  Serial.println(light);

  delay(500);

}
// Reads the ambient light level
int readLightLevel() {
  int lightValue = analogRead(ldrPin);
  return lightValue;
}
