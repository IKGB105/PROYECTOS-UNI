// sudo chmod a+rw /dev/ttyACM0                       
int AO;
float valor, volts;

void setup() {
  pinMode(A0, INPUT);
  Serial.begin(9600);
}

void loop() {
  valor = analogRead(AO);     
  volts = (valor*5)/1023;
  Serial.print("Potenciometro: ");
  Serial.println(valor);
  Serial.print("Volts: ");
  Serial.println(volts);
  delay(1000);
}