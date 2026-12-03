int redPin = 3;
int greenPin = 5;
int bluePin = 6;

void setup() {
  Serial.begin(9600);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

}

void setColor(int red, int green, int blue) {
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

void loop() {
  Serial.println("25% brightness");
  setColor(64, 0, 0);
  delay(3000);

  Serial.println("50% brightness");
  setColor(128, 0, 0);
  delay(3000);

  Serial.println("75% brightness");
  setColor(191, 0, 0);
  delay(3000);

  Serial.println("100% brightness");
  setColor(255, 0, 0);
  delay(3000);

  Serial.println("Off");
  setColor(0, 0, 0);
  delay(3000);
  
}
