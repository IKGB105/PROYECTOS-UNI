/*##############################################
| T1.cpp
| Proposito: Realizar una conversion de bases de decimal a binario con numeros decimales
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 10/02/2024 IKGB
##############################################*/

#include<iostream>
using namespace std;

//Prototipo de nuestra funcion
void conversion(float);

int main(){
    cout << "Dame un numero decinal para convertirlo en binario: Ejp: 0.20, 0.280:  ";
    float numero;
    cin >> numero;
    if (numero < 1){
        conversion(numero);
    }else{
        cout << "Usted ingreso un numero que no es permitido";
    }
    cin.get();
    return 0;
}

//Implementacion de mi funcion
void conversion(float numero){
    float aux; // Es lo mismo que aux[]
    float bin[64];
    int i = 0;
    do{
        aux = (numero*2);
        if (aux >= 1){
            aux = aux - 1;
            bin[i] = 1;
        }else{
            bin[i]=0;
        }
            i++;    
        numero = aux;

    }while(i < 32);
    cout << "El valor en binario es 0.";
    for(int j = 0; j <= 32; j++)
        if (bin[j] == 0 || bin[j] == 1){
            cout << bin[j] << " ";
        }
        
}