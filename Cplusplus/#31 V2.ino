const int numLeds = 8;
int leds[numLeds] = {9, 8, 7, 6, 5, 4, 3, 2}; // Definición de los pines de los LEDs

class Mascaras {
    // Atributos privados
    short int mask;

public:
    Mascaras(short int mask = 0);
    short int getMask();
    void onMask(short int);
    void offMask(short int);
    void controlarLeds(long);
    void imprimirBinario(long);
    String StringInt(long);
};

Mascaras::Mascaras(short int mask) {
    this->mask = mask;
}

void Mascaras::onMask(short int aux) {
    this->mask |= ~aux; 
}

void Mascaras::offMask(short int aux) {
    this->mask &= aux; 
}

short int Mascaras::getMask() {
    return this->mask;
}

void Mascaras::controlarLeds(long num) {
  for (int i = 0; i< numLeds; i++) {
    if (num & (1 << i)) { // Verifica si el bit correspondiente está encendido
      digitalWrite(leds[i], HIGH); // Enciende el LED correspondiente
      } else {
      digitalWrite(leds[i], LOW); // Apaga el LED correspondiente
    }
  }
}

void Mascaras::imprimirBinario(long num) {
  char binario[65]; 
  itoa(num, binario, 2); // Convierte el número entero a su representación binaria
  Serial.print(binario); // Imprime la representación binaria
}

Mascaras obj;

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < numLeds; i++) { 
    pinMode(leds[i], OUTPUT); // Configura los pines de los LEDs como salidas
  }
}

void loop() {
  Serial.println("¿Que desea hacer?: 1) Prender leds\t\t2) Apagar Leds ");
  int valor;
  while (!Serial.available()) {}
  valor = Serial.read();

  Serial.println("Introdusa el numero hex:");
  while (!Serial.available()) {}
  String output = Serial.readString(); // Lee la entrada del usuario desde el puerto serial
  output.trim(); // Elimina espacios en blanco al principio y al final
  long numero = strtol(output.c_str(), NULL, 16); // Convierte el valor hexadecimal a un número entero
  Serial.print(obj.getMask(), HEX);
  Serial.println();

  if (valor == 49){
    obj.onMask(numero);
    Serial.print("On Mask:"); 
    Serial.print(obj.getMask());
    Serial.println();
    valor = 0;
    }

  else if (valor == 50){
    obj.offMask(numero);
    Serial.print("valor 2"); 
    Serial.print("Off Mask:"); 
    Serial.print(obj.getMask());
    Serial.println();
    valor = 0;
  }

  Serial.print("El valor decimal es: "); // Imprime el valor decimal
  Serial.println(numero);
  Serial.print("El valor binario es: "); // Imprime el valor binario
  obj.imprimirBinario(numero);

  Serial.println();
  obj.controlarLeds(numero);
}
