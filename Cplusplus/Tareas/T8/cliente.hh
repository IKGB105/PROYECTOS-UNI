#ifndef CLIENTE_HH
#define CLIENTE_HH
#include <iostream>
#include <cstring>
using namespace std;

class Cliente{
    int cuenta;
    char name[40];
    float monto;

public:
    Cliente(int cuenta, char* nombre, float monto); 
    int getNumCuenta();  
    float getMonto();  
    void imprimir();  
    char* getNomCliente();  
    void setCliente(int cuenta,char* nombre, float monto);
};
#endif
