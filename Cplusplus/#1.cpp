/*##############################################
| 1 Nombre del programa
| Proposito
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 06/02/2024 IKGB
##############################################*/
//Librerias
#include<iostream>

//Prototipado
double pow(float, float);

// Cuerpo del main
int main(){
    std::cout << "Ingresa un numero entero: ";
    float a,b;
    double res;
    std::cin >> a;
    std::cout << "\n";
    std::cout << "A que potencia quieres elevar ese numero: ";
    std::cin >> b;
    std::cout << "\n";
    res = pow(a,b);
    std::cout << "El resultado es: " << res;
    std::cout << "\n";

    return 0;
}

//Implementacion de la funcion
double pow(float num, float pot){
    double res = 1;
    for(int i = 0; i < pot; i++){
        res = (num*res);
    }
    return res; 
}