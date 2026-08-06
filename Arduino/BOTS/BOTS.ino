int DelayLeds = 100;
int Leds[8] = {2, 3, 4, 5, 6, 7, 8, 9};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 8; i++) {
    pinMode(Leds[i], OUTPUT);
  }

  pinMode(10, INPUT_PULLUP);
  pinMode(11, INPUT_PULLUP);
}

void loop() {
  /*if(Serial.available() != 0){
    Serial = Serial.read();
    DelayLeds = DelayLeds + Serial 
  }*/

  for (int i = 0; i < 8; i++) {
    digitalWrite(Leds[i], HIGH);
    delay(DelayLeds);
    digitalWrite(Leds[i], LOW);
    
    if (digitalRead(10) == LOW && DelayLeds >= 100) {
      DelayLeds -= 100;
      Serial.print("DelayLeds: ");
      Serial.println(DelayLeds);
  }

    if (digitalRead(11) == LOW && DelayLeds <= 10000) {
      DelayLeds += 100;
      Serial.print("DelayLeds: ");
      Serial.println(DelayLeds);
  }

  }

  for (int i = 8; i >= 0; i--) {
    digitalWrite(Leds[i], HIGH);
    delay(DelayLeds);
    digitalWrite(Leds[i], LOW);

    if (digitalRead(10) == LOW && DelayLeds >= 100) {
      DelayLeds -= 100;
      Serial.print("DelayLeds: ");
      Serial.println(DelayLeds);
      }

    if (digitalRead(11) == LOW && DelayLeds <= 10000) {
      DelayLeds += 100;
      Serial.print("DelayLeds: ");
      Serial.println(DelayLeds);
      }

  }

}
