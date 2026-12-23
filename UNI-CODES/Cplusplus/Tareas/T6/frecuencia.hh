#ifndef FRECUENCIA_HPP
#define FRECUENCIA_HPP
#include <iostream>
using namespace std;

class FrecuenciasCardiacas
{
    private:
        string nombre;
        string apellido;
        int dia;
        int mes;
        int anio;
        int anioactual;
        int mesactual;
        int diaactual;
        int EDAD;
        int Maxima;
        int Esperada;
    
    public:
        FrecuenciasCardiacas(string nombre = "", string apellido = "", int dia = 0, int mes = 0, int anio = 0);

        int getDia();
        int getMes();
        int getAnio();
        int getDiaactual();
        int getMesactual();
        int getAnioactual();
        string getNombre();
        string getApellido();

        void setDia(int);
        void setMes(int);
        void setAnio(int);
        void setDiaactual(int);
        void setMesactual(int);
        void setAnioactual(int);
        void setNombre(string);
        void setApellido(string);

        int obtenerEdad(); // devuelva la edad de la persona (en años)
        void obtenerFrecuenciaCardiacaMaxima(); //que calcule y devuelva la frecuencia cardiaca máxima de esa persona,
        void obtenerFrecuenciaCardiacaEsperada(); //que calcule y devuelva la frecuencia cardiaca esperada de la persona. 
};

#endif
