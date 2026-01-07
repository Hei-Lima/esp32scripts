void setup() {
  pinMode(1, INPUT_PULLUP);
  pinMode(2, OUTPUT);
}

void loop() {
  int state = digitalRead(1);

  if (state == LOW) {
    digitalWrite(2, HIGH);
  }
  else {
    digitalWrite(2, LOW);
  }
}