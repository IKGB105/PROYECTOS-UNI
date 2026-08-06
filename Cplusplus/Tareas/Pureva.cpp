// Negro = 538 || 507
// Cafe = 367 || 399
// Rojo = 410 || 442
// Naranja = 699 || 731
// Amarillo = 817 || 849
// Verde = 502 || 534
// Azul = 412 || 444
// Violeta = 724 || 756
// Gris = 405 || 437
// Blanco = 591 || 623
// Dorado = 601 || 633
// Plata = 498 || 530


#include<iostream>
#include<string>
#include<math.h>
using namespace std;
#include <iostream>
#include <string>

int main() {
    std::string texto = "plata";
    int sumaAscii = 0;

    // Iterar sobre cada carácter en la cadena
    for (char caracter : texto) {
        // Sumar el valor ASCII de cada carácter
        sumaAscii += static_cast<int>(caracter);
    }

    // Imprimir la nueva cadena
    std::cout << "Nuevo valor de la cadena: " << sumaAscii << std::endl;

    return 0;
}
