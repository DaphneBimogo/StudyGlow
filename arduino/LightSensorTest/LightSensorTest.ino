int lightPin = A0;

void setup() {
  Serial.begin(9600);

}

void loop() {
  int lightValue = analogRead(lightPin);

  float lightPercent = (lightValue / 1023.0) * 100;

  Serial.print("Raw value: ");
  Serial.print(lightValue);

  Serial.print(" | Light percentage: ");
  Serial.print(lightPercent);
  Serial.println("%"); 

  delay(1000);

}
