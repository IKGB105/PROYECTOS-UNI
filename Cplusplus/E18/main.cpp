#include<iostream>
#include"ejemplostatic.cpp"
using namespace std;

int Ejemplo :: NumEjemplo = 0; //Seria la forma de inicializar un atrubuto de tipo static
                                  //fuera de la clase
int main()
{
    Ejemplo f1, f2, f3, f4;
    cout  << endl << "Total de instancias (Objetos creados de la clase) creados: " << Ejemplo :: getNumEjemplo(); 
    /*LOS METODOS STATIC NO REQUIEREN DE UNA INSTANCIA (OBJETO CREADO APARTIR DE UNA CLASE),
    PARA PODER LLAMARLOS SE UTILIZA EL NOMBRE DE LA CLASE :: NOMBRE DEL METODO STATIC*/
    Ejemplo :: pruebaA();

    cin.get();
    return 0;
}