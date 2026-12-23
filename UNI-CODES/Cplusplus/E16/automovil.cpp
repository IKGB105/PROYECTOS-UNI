#include<iostream>
#include"automovil.hpp"
using namespace std;

//Implementacion 
Automovil::Automovil(string marca, string modelo, int year, string color, double precio, string trans){
    this-> marca = marca;
    this-> modelo = modelo;
    this-> color = color;
    this-> year = year;
    this-> precio = precio;
    this-> trans = trans;
}

void Automovil::setColor(string color){
    this-> color = color;
}

void Automovil::setModelo(string modelo){
    this-> modelo = modelo;
}

void Automovil::setMarca(string marca){
    this-> marca = marca;
}

void Automovil::setTrans(string trans){
    this-> trans = trans;
}

void Automovil::SetYear(int year){
    this-> year = year;
}

void Automovil::SetPrecio(double precio){
    this-> precio = precio;
}

inline string Automovil::getColor(){
    return this-> color;
}

inline string Automovil::getModelo(){
    return this-> modelo;
}

inline string Automovil::getMarca(){
    return this-> marca;
}

inline string Automovil::getTrans(){
    return this-> trans;
}

inline int Automovil::getYear(){
    return this-> year;
}

inline double Automovil::getPrecio(){
    return this-> precio;
}

void Automovil::imprimirAuto(){
    cout << endl << "Marca: " << this-> marca;
    cout << endl << "Modelo: " << this-> modelo;
    cout << endl << "Year: " << this-> year;
    cout << endl << "Color: " << this-> color;
    cout << endl << "Precio: " << this-> precio;
    cout << endl << "Transmision: " << this-> trans;
}