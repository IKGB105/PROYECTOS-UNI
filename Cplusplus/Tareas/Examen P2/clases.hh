#ifndef CLASES_HH
#define CLASES_HH
#include<iostream>
using namespace std;

class Jugador
{
    private:
        string nombre;
        int costo;
        int edad;
    
    public:
        Jugador(string nombre = "", int costo = 0, int edad = 0);

        string getNombre();
        int getCosto();
        int getEdad();

        void setNombre(string);
        void setCosto(int);
        void setEdad(int);

        void llenar();
};

class Equipo
{
    private:
        string nombreEquipo;
        string sede;
        int numJugadores;
        Jugador *claseJugador = nullptr;      
    
    public:
        Equipo(string nombreEquipo = "", string sede = "", int numJugadores = 0, Jugador *claseJugador = nullptr);

        ~Equipo(){}
        string getNombreEquipo();
        string getSede();
        int getnumJugadores();

        void setNombreEquipo(string);
        void setSede(string);
        void setnumJugadores(int);
        
        friend void imprimir(Equipo&);
};
#endif