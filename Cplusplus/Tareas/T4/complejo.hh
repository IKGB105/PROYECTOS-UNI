#ifndef COMPLEJO_HPP
#define COMPLEJO_HPP
#include <iostream>
using namespace std;

class complejo
{
    private:
        double real;
        double imaginario;
    
    public:
        complejo(double real = 0.0, double imaginario = 0.0);
        double getReal();
        double getImaginario();
        void setReal(double);
        void setImaginario(double);

        void toString();
        bool equals(complejo*);

        complejo* sumar(complejo*);
        complejo* restar(complejo*);
        complejo* multiplicar(complejo*);
        complejo* dividir(complejo*);
        complejo* multiplicar(double);
};

#endif
