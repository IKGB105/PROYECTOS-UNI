#ifndef OBRERO_HH
#define OBRERO_HH
#include"empleado.hh"

class Obrero: public Empleado
{
    //Atributos
    protected:
        float hrsExtra;
        float pagoHrsExtra;
    //Metodos
    public:
        Obrero(float hrsExtra = 0.0, float pagoHrsExtra = 0.0);

        float getHrsExtra();
        float getPagoHrExtra();

        void setHrsExtra(float);
        void setPagoHrExtra(float);

        //metodos propios de la clase
        void probandoHerencia();
        string metodoObreroPublic();
    private: 
        string metodoObreroPrivate();
    protected:
        string metodoObreroProtected();

};

#endif