#ifndef FLUJO_HH
#define FLUJO_HH
#include<iostream>
using namespace std;

class Coordenada{

    int x,y;
    public:
        Coordenada(int x = 0, int y = 0);

        //Sobrecarga de cout y cin
        friend ostream &operator<<(ostream&, const Coordenada &);
        friend istream &operator>>(istream&, Coordenada &);
};

#endif