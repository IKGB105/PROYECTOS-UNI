#ifndef BANCO_HH
#define BANCO_HH
#include <iostream>
#include <fstream>
#include "cliente.hh"
using namespace std;

class Banco{
private:
    int capturarCuenta();
    void creaEstructura();
    fstream base_de_Datos;

public:
    Banco();
    ~Banco();
    int menu();
    void registrarCliente();
    void leerCliente();
    void mostrarCliente();
    void borrarCliente();
};

#endif
