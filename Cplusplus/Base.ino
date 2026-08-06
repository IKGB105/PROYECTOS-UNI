const int numLeds = 8;
int leds[numLeds] = {9, 8, 7, 6, 5, 4, 3, 2}; // Definición de los pines de los LEDs

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < numLeds; i++) { 
    pinMode(leds[i], OUTPUT); // Configura los pines de los LEDs como salidas
  }
}

void loop() {
  if (Serial.available() > 0) { // Verifica si hay datos disponibles en el puerto serial
    String output = Serial.readString(); // Lee la entrada del usuario desde el puerto serial
    output.trim(); // Elimina espacios en blanco al principio y al final
    long number = strtol(output.c_str(), NULL, 16); // Convierte el valor hexadecimal a un número entero

    Serial.print("El valor decimal es: "); // Imprime el valor decimal
    Serial.println(number);
    Serial.print("El valor binario es: "); // Imprime el valor binario
    imprimirBinario(number);
    Serial.println();

    controlarLeds(number); // Controla los LEDs basándose en el valor binario
  }
}

void imprimirBinario(long num) {
  char binario[65]; 
  itoa(num, binario, 2); // Convierte el número entero a su representación binaria
  Serial.print(binario); // Imprime la representación binaria
}

void controlarLeds(long num) {
  for (int i = 0; i < numLeds; i++) {
    if (num & (1 << i)) { // Verifica si el bit correspondiente está encendido
      digitalWrite(leds[i], HIGH); // Enciende el LED correspondiente
    } else {
      digitalWrite(leds[i], LOW); // Apaga el LED correspondiente
    }
  }
}
