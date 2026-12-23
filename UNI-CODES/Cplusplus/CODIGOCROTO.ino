const int numLeds = 8;
int leds[numLeds] = {9, 8, 7, 6, 5, 4, 3, 2};

class Mascaras {
    short int mask;

public:
    Mascaras(short int mask = 0);
    short int getMask();
    void onMask(short int);
    void offMask(short int);
    void controlarLeds(long);
};

Mascaras::Mascaras(short int mask) {
    this->mask = mask;
}

void Mascaras::onMask(short int aux) {
    this->mask |= aux; 
}

void Mascaras::offMask(short int aux) {
    this->mask &= aux; 
}

short int Mascaras::getMask() {
    return this->mask;
}

void Mascaras::controlarLeds(long num) {
  for (int i = 0; i< numLeds; i++) {
    if (num & (1 << i)) { 
      digitalWrite(leds[i], HIGH); 
      } else {
      digitalWrite(leds[i], LOW);
    }
  }
}

Mascaras obj;

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < numLeds; i++) { 
    pinMode(leds[i], OUTPUT); 
  }
}

void loop() {
  Serial.println("¿Que desea hacer?: 1) Prender leds\t\t2) Apagar Leds ");
  int valor;
  while (!Serial.available()) {}
  valor = Serial.read();

  Serial.println("Introdusa el numero hex:");
  while (!Serial.available()) {}
  String output = Serial.readString(); 
  output.trim(); 
  long numero = strtol(output.c_str(), NULL, 16);

  if (valor == 49){
    obj.onMask(numero);
    valor = 0;
    }

  else if (valor == 50){
    obj.offMask(numero);
    valor = 0;
  }
  obj.controlarLeds(obj.getMask());
}