int xPin = A1;
int yPin = A2;
int buttonPin = 2;

void setup() {
  Serial.begin(9600);

  pinMode(buttonPin, INPUT_PULLUP);

}

void loop() {
  int xValue = analogRead(xPin);
  int yValue = analogRead(yPin);
  int buttonValue = digitalRead(buttonPin);

  Serial.print("X: ");
  Serial.print(xValue);

  Serial.print(" | Y: ");
  Serial.print(yValue);

  Serial.print(" | Button: ");
  Serial.println(buttonValue);

  delay(500);

}
