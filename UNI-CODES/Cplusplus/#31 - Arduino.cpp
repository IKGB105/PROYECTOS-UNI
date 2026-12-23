/*##############################################
| #31 - Arduino.cpp
| Proposito: Manejo de mascaras 
| Fecha Nombre
| 29/05/2024 IKGB
##############################################*/

#include<iostream>
#include<string>
#include<fstream>
using namespace std;

class Mascaras{
    //Atributos privados
    short int mask;

    public:
        Mascaras(short int mask = 0);
        short int getMask(); 
        void onMask(short int);
        void offMask(short int);
};

Mascaras::Mascaras(short int mask){
    this->mask = mask;
}

void Mascaras::onMask(short int aux){
    this->mask |= aux;
}

void Mascaras::offMask(short int aux){
    this->mask &= aux;
}

short int Mascaras::getMask(){
    return this->mask;
}

int main(){
    Mascaras obj, obj1(0xFF);
    cout << hex << obj.getMask() << endl;
    cout << hex << obj1.getMask() << endl;
    obj.onMask(0x11);
    obj1.offMask(0x33);
    cout << hex << obj.getMask() << endl;
    cout << hex << obj1.getMask() << endl;
    cin.get();
    return 0;
}