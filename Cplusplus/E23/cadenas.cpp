#include<iostream>
#include"cadenas.hh"
using namespace std;

cadena::cadena(string cad){
    this->cad = cad;
}

string cadena::getCad(){
    return this->cad;
}
        
cadena cadena::operator+(cadena &aux){
    cadena aux2;
    aux2.cad = this->cad + aux.cad;
    return aux2;
}

cadena cadena::operator+=(cadena &aux){
    this->cad = this->cad + aux.cad;
    return *this; //this->cad
}

bool cadena::operator!=(cadena &aux){
    bool aux2;
    this->cad != aux.cad ? aux2 = true : false;//Operador ternario es como un if
    return aux2;
}