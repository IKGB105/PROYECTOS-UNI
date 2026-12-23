#ifndef CADENAS_HH
#define CADENAS_HH
#include<iostream>
using namespace std;

class cadena{
    //atributos
    string cad;
    
    //metodos
    public:
        //Constructor
        cadena(string cad = "");

        //metodo get
        string getCad();
        
        //Sobrecarga
        cadena operator+(cadena &);
        cadena operator+=(cadena &);
        bool operator!=(cadena &);
};
#endif