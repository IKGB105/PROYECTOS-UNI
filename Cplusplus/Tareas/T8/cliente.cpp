#include "cliente.hh"

Cliente::Cliente(int cuenta,char* nombre, float monto){
    this->cuenta = cuenta;
    this->monto = monto;
    this->name[sizeof(this->name) - 1] = '\0'; 
    strncpy(this->name, nombre, sizeof(this->name) - 1);
}

int Cliente::getNumCuenta(){
    return this->cuenta;
}

char* Cliente::getNomCliente(){
    return this->name;
}

float Cliente::getMonto(){
    return this->monto;
}

void Cliente::imprimir(){
    cout << endl << "Cuenta: " << cuenta << endl;
    cout << endl << "Nombre: " << name << endl;
    cout << endl << "Monto: " << monto << endl;
}

void Cliente::setCliente(int cuenta,char* nombre, float monto){
    this->cuenta = cuenta;
    strncpy(this->name, nombre, sizeof(this->name) - 1);
    this->name[sizeof(this->name) - 1] = '\0'; 
    this->monto = monto;
}