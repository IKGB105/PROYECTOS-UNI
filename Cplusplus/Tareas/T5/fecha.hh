#ifndef FECHA_HPP
#define FECHA_HPP
#include <iostream>
using namespace std;

class Fecha
{
    private:
        int dia;
        int mes;
        int anio;
    
    public:
        Fecha(int dia = 1, int mes = 1, int anio = 1);
        int getDia();
        int getMes();
        int getAnio();

        void setDia(int);
        void setMes(int);
        void setAnio(int);

        void mostrarFecha();
};

#endif
