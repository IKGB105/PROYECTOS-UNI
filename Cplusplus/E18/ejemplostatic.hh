//Interfaz de la clase
#ifndef EJEMPLOSTATIC_HH
#define EJEMPLOSTATIC_HH

class Ejemplo
{
    //Atributos
    static int NumEjemplo;
    int num;
    public:
        //Constructor 
        Ejemplo();
        //Metodo get de NumEjemplo
        static int getNumEjemplo();
        //Metodos propios de la clase
        static void pruebaA();
        void pruebaB();
};

#endif