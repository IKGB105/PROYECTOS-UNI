/*##############################################
| E23 -- main.cpp
| Proposito: Sobrecarga de operadores +, !=, +=
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 29/04/2024 IKGB
##############################################*/

#include<iostream>
#include"cadenas.cpp"
using namespace std;

int main(){
    cadena cad1("IE ");
    cadena cad2("UAA ");
    cadena cad3("AGS ");
    cadena suma;
    suma = cad1 + cad2; //cad1.operator+(cad2)
    cout << suma.getCad(); //debe verse ie uaa
    cadena cad4("UAA");
    
    if (cad4 != cad2)
        cout << "\nCadenas iguales";
    else
        cout<<"\nCadenas diferentes";
    
    cadena c1("Hola ");
    cadena c2("alumnos ");

    c1+=c2; // c1.operator+=(c2)
    cout << endl <<c1.getCad(); //debe verse Hola alumnos
    cadena cad5;
    cad5 = cad1 + cad2 + cad3; // cad1.operator+( cad2.operator+(cad3) )
    cout<< endl <<cad5.getCad(); //debe verse isc uaa ags

    cin.get();
    return 0;
}