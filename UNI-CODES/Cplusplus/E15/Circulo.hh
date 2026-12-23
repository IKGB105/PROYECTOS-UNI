#ifndef Circulo_HH
#define Circulo_HH

//INTERFAZ

class Circulo{

    //Atributos
    private:
        float radio;

    //Metodos (Interfaz)
    public:
        Circulo(float radio = 0.0);
        
        //Circulo();  EL constructor por Default 

        float getRadio(); // Metodo get
        void setRadio(float); // Metodo set 

        //Metodos propios de la clase
        float calcularArea();
        float calcularCircunferencia();
};
#endif