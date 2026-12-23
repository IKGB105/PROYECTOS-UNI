#include<iostream>
#include"complejo.hh"
using namespace std;

//Implementacion 
complejo::complejo(double real, double imaginario){
    this->real = real;
    this->imaginario = imaginario;
}

double complejo::getReal(){
    return this-> real;
}

double complejo::getImaginario(){
    return this-> imaginario;
}

void complejo::setReal(double){
    this-> real = real;
}

void complejo::setImaginario(double){
    this-> imaginario = imaginario;
}

complejo* complejo::sumar(complejo*num){
    double Real = this->real + num->getReal();
    double Imaginador = this->imaginario + num->getImaginario();
    complejo* resultado = new complejo(Real, Imaginador);
    return resultado;
}

complejo* complejo::restar(complejo*num){
    double Real = this->real - num->getReal();
    double Imaginador = this->imaginario - num->getImaginario();
    complejo* resultado = new complejo(Real, Imaginador);
    return resultado;
}

complejo* complejo::multiplicar(complejo*num){
    double Real = (this->real* num->getReal()) - (this->imaginario * num->getImaginario());
    double Imaginador =  (this->real* num->getImaginario()) + (this->imaginario * num->getReal());
    complejo* resultado = new complejo(Real, Imaginador);
    return resultado;
}

complejo* complejo::multiplicar(double num){
    double Real = this->real * num;
    double Imaginador = this->imaginario *num;
    complejo* resultado = new complejo(Real, Imaginador);
    return resultado;
}

complejo* complejo::dividir(complejo*num){
    double Real = ((this->real* num->getReal()) + (this->imaginario * num->getImaginario()))/
    ((num->getReal()*num->getReal())+(num->getImaginario()*num->getImaginario()));
    
    double Imaginador = ((this->imaginario * num->getReal()) - (this->real* num->getImaginario()))/
    ((num->getReal()*num->getReal())+(num->getImaginario()*num->getImaginario()));
    
    complejo* resultado = new complejo(Real, Imaginador);
    return resultado;
}

bool complejo::equals(complejo*num){
    return (this->real==num->getReal() && this->imaginario==num->getImaginario()); 
}

void complejo::toString(){
    cout << endl << "(" << this->real << ", " << this->imaginario << ")" ;
}

