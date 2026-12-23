/*##############################################
| #21.cpp
| Proposito
| Fecha Nombre Revisiones
|-----------------------------------------------
| 11/04/2024 IKGB
##############################################*/
#include<iostream>
using namespace std;

int suma(int, int);
float suma(float, float);
//int suma(int, int, int); Esto tambien es valido

int main(){
    
    cout << endl << "Dame dos valores enteros; ";
    int num1, num2;
    cin >> num1 >> num2;
    cout << endl << "Dame dos valores flotantes; ";
    float num3, num4;
    cin >> num3 >> num4;

    cout << endl << "La suma entera es: " << suma(num1, num2);
    cout << endl << "La suma flotante es: " << suma(num3, num4);

    cin.get();
    return 0;
}

int suma(int a, int b){
    return(a + b);
}

float suma(float a, float b){
    return(a + b);
}