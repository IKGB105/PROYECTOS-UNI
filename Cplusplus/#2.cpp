/*##############################################
| #2.cpp
| Proposito: Realizar una conversion de bases de decimal a binario
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 07/02/2024 IKGB
##############################################*/

#include<iostream>
// Esta linea me sirve apra ya no colocar el std en cada funcion de iostream (ciono cout, etc..)
using namespace std;

//Prototipo de nuestra funcion
void conversion(unsigned long);

int main(){
    cout << "Dame un numero entero para convertirlo en binario: ";
    unsigned long numero;
    cin >> numero;
    conversion(numero);
    cin.get();
    return 0;
}

//Implementacion de mi funcion
void conversion(unsigned long numero){
    unsigned short aux; // Es lo mismo que aux[]
    unsigned short bin[64];
    unsigned short i = 0;
    do{
        aux = (numero/2);
        bin[i] = numero%2;
        if (aux != 0)
            i++;    
        numero = aux;

    }while(aux);
    
    for(int j = i; j >=0; j--)
        cout << bin[j] << " ";
}