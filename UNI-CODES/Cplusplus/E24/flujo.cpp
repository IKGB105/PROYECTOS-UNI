#include<iostream>
#include"flujo.hh"
using namespace std;

Coordenada::Coordenada(int x, int y){
    this->x = x;
    this->y = y;
}

ostream &operator<<(ostream&co, const Coordenada &aux){
    co << "(" << aux.x << ", " << aux.y << ")" << endl;
    return co; 
}

istream &operator>>(istream&ci, Coordenada &aux){
    cout << endl << "Dame el valor de x: ";
    ci >> aux.x;
    cout << endl << "Dame el valor de y: ";
    ci >> aux.y;
    return ci; //Imprime en cascada
}