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
  Serial.println("Red");
  setColor(255, 0, 0);
  delay(2000);

  Serial.println("Green");
  setColor(0, 255, 0);
  delay(2000);

  Serial.println("Blue");
  setColor(0, 0, 255);
  delay(2000);

  Serial.println("Yellow");
  setColor(255, 255, 0);
  delay(2000);

  Serial.println("Purple");
  setColor(255, 0, 255);
  delay(2000);

  Serial.println("Cyan");
  setColor(0, 255, 255);
  delay(2000);

  Serial.println("White");
  setColor(255, 255, 255);
  delay(2000);

  Serial.println("Off");
  setColor(0, 0, 0);
  delay(2000);
 
}
