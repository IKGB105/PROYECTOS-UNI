#include<iostream>
#include"frecuencia.hh"
using namespace std;

FrecuenciasCardiacas::FrecuenciasCardiacas(string nombre, string apellido, int dia, int mes, int anio){
    this->dia = dia;
    this->anio = anio;
    if(mes > 0 && mes < 12){
        this->mes= mes;
    }
    else{
        cout << endl << "Ha introducido un mes no valido: " << "( " << mes << " ) " << "se va poner el mes como el mes 1" << endl;
        this->mes = 1;
    }    
    this->diaactual = diaactual;
    this->mesactual = mesactual;
    this->anioactual = anioactual;
    this->EDAD= EDAD;
    this->Esperada = Esperada;
    this->Maxima = Maxima;
    this->nombre= nombre;
    this->apellido = apellido;
    
}

int FrecuenciasCardiacas::getDia(){
    return this-> dia;
}

int FrecuenciasCardiacas::getMes(){
    return this-> mes;
}

int FrecuenciasCardiacas::getAnio(){
    return this-> anio;
}

int FrecuenciasCardiacas::getDiaactual(){
    return this-> diaactual;
}

int FrecuenciasCardiacas::getMesactual(){
    return this-> mesactual;
}

int FrecuenciasCardiacas::getAnioactual(){
    return this-> anioactual;
}

string FrecuenciasCardiacas::getNombre(){
    return this-> nombre;
}

string FrecuenciasCardiacas::getApellido(){
    return this-> apellido;
}

void FrecuenciasCardiacas::setDia(int dia){
    this->dia = dia;
}

void FrecuenciasCardiacas::setMes(int mes){
    this->mes = mes;
}

void FrecuenciasCardiacas::setAnio(int anio){
    this->anio = anio;
}

void FrecuenciasCardiacas::setDiaactual(int diaactual){
    this->diaactual = diaactual;
}

void FrecuenciasCardiacas::setMesactual(int mesactual){
    this->mesactual = mesactual;
}

void FrecuenciasCardiacas::setAnioactual(int anioactual){
    this->anioactual = anioactual;
}

void FrecuenciasCardiacas::setNombre(string nombre){
    this->nombre = nombre;
}

void FrecuenciasCardiacas::setApellido(string apellido){
    this->apellido = apellido;
}

int FrecuenciasCardiacas::obtenerEdad(){
    cout << endl << "Ingrese que la fecha actual " << endl;
    cout << endl << "Anio: ";
    cin >> this->anioactual;
    cout << endl << "Mes :";
    cin >> this->mesactual;
    cout << endl << "dia :";
    cin >> this->diaactual;

    this->EDAD = this->anioactual - anio;

    if (this->mesactual< this->mes || (this->mesactual == this->mes && this->diaactual < this->dia)) {
        this->EDAD--;
    }
    return this->EDAD;
}

void FrecuenciasCardiacas::obtenerFrecuenciaCardiacaMaxima(){
    this->Maxima = 220 - this->EDAD;
    cout << endl << "Esta es la Frecuencia Cardiaca Maxima: "<< this->Maxima << endl;
}

void FrecuenciasCardiacas::obtenerFrecuenciaCardiacaEsperada(){
    //Su frecuencia cardiaca esperada es un rango que está entre el 50 y el 85% de su frecuencia cardiaca máxima. // VOY A USAR 70%
    this->Esperada = this->Maxima * 0.70;
    cout << endl << "Esta es la Frecuencia Cardiaca Esperada: " << this->Esperada << endl;
}