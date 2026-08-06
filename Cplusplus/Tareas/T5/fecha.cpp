#include<iostream>
#include"fecha.hh"
using namespace std;

Fecha::Fecha(int dia, int mes, int anio){
    this->dia = dia;
    this->anio = anio;
    if(mes > 0 && mes < 12){
        this->mes= mes;
    }
    else{
        cout << endl << "Ha introducido un mes no valido: " << "( " << mes << " ) " << "se va poner el mes como el mes 1" << endl;
        this->mes = 1;
    }    
    
}

int Fecha::getDia(){
    return this-> dia;
}

int Fecha::getMes(){
    return this-> mes;
}

int Fecha::getAnio(){
    return this-> anio;
}

void Fecha::setDia(int dia){
    this->dia = dia;
}

void Fecha::setMes(int mes){
    this->mes = mes;
}

void Fecha::setAnio(int anio){
    this->anio = anio;
}

void Fecha::mostrarFecha(){
    cout << endl<< "La fecha es: " << this->dia << "/" << this->mes<< "/" << this->anio << endl;
}
