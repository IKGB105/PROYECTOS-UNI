/*##############################################
| #26.cpp
| Proposito: Manejo de Archivos
| Fecha Nombre Revisiones
|-----------------------------------------------
| 08/05/2024 IKGB
##############################################*/

#include <iostream>
#include <string>
#include<fstream>
#include <stdlib.h>
using namespace std;

int main()
{
    ofstream ofile;
    ofile.open("test1.txt");
    
    if(!ofile)
    {
        cout << "No pude abrir el archivo!!";
        exit(EXIT_FAILURE);
    }

    ofile << "Hola alumnos de 2.A de electronica me gusta la pucha sudada!!!!";
    ofile .close();
    cout << "La escritura del archivo se ejecuto de manera correcta!";

    cin.get();
    return 0;
}