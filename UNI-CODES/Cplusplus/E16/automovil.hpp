#ifndef AUTOMOVIL_HPP
#define AUTOMOVIL_HPP
    #include<iostream>
    using namespace std;
    class Automovil{
        //Atributos
        private:
            string color, modelo, marca, trans;
            int year;
            double precio;
        
        //metodos
        public: 
        // Constructor
            Automovil(string marca = "", string modelo = "", int year = 2023, string color = "", double precio = 0.0, string trans = "");

        //Metodos Set y Get
            void setColor(string);
            void setModelo(string);
            void setMarca(string);
            void setTrans(string);
            void SetYear(int);
            void SetPrecio(double);

            /*Una funcion inlne le sugiere al compilador incrustar el codigo desde donde fue llamado haciendo asi mas rapdio la
            compulacion, pero, esto solo es una sugerencia si el compilador cree que no es necesario no lo hara*/
            inline string getColor();
            inline string getModelo();
            inline string getMarca();
            inline string getTrans();
            inline int getYear();
            inline double getPrecio();
        
        //Metodos propios de la clase
            void imprimirAuto(); 
    };

#endif