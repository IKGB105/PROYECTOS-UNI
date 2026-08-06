#ifndef CAMIGAS_HH
#define CAMIGAS_HH
#include<iostream>
using namespace std;

class Perro{
    private:
        string nombre;
        int edad;

    public:
        friend class Gato;
        Perro(string nombre = "", int edad = 0);
};

class Gato{
    private:
        string nombre;
        int edad;
        Perro *amigoPerro = nullptr;

    public:
        //Constructor
        Gato(string nombre = "", int edad = 0);

        //Destructor Gato
        ~Gato(){}
        //Metodos propios de la calse
        void setAmigoPerro(Perro *);
        void amigos();
        //friend void Imp();
};

#endif