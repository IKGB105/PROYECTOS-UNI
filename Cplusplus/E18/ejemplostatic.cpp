//Implementacion de mi clase
#include<iostream>
#include"ejemplostatic.hh"
using namespace std;

/*Una variable y/o constante de una clase es un dato comun
a todas las instancias que se hagan de esa clase, es decir,
este tipo de miembros no forman parte de la estancia */

/*La manera mas correcta de llamar miembros estaticos de una clase,
estando dentro o afuera de ella "main o  su implementacion" es utilizando 
el nombre de la clase y el operador de resolucion de alcance :: 
Ejemplo:
Ejemplo :: numEjemplo = 1; */
Ejemplo :: Ejemplo()
{
    Ejemplo :: NumEjemplo = Ejemplo :: NumEjemplo + 1; //Cada qie se crea una instancia se incrementa el contador
    //O tambien se puede poner como: ++Ejemplo :: numEjemplo; 
    
}

int Ejemplo :: getNumEjemplo()
{
    return Ejemplo :: NumEjemplo;
}
/*Hay una restriccion importante que saber, los metodos static 
no tienen derecho a utilizar atributos ni metodos de instancia 
solo tiene derecho acceso atributo y metodos que tambien sean static*/

void Ejemplo :: pruebaA() //Metodo static
{
    cout << endl<< "Soy un metodo static: ";
    cout << endl << getNumEjemplo(); //Esto esta bien, por que el metodo tambien es static
    NumEjemplo = 0;
    //num = 10; -> Esto es un error
    //pruebaB(); -> Esto tambien es un error, por que no son static
}

//Sin embargo, constructorescy metodos de instancia (Los que no son static) pueden usar todo de la clase
void Ejemplo :: pruebaB()
{
    cout << endl << getNumEjemplo(); //Este es static
    NumEjemplo = 0;
    num = 10;
}