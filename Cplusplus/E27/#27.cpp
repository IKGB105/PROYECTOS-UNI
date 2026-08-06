/*##############################################
| #27.cpp
| Proposito: Manejo de Archivos
| Fecha Nombre Revisiones
|-----------------------------------------------
| 08/05/2024 IKGB
##############################################*/

#include <iostream>
#include <string>
#include<fstream>
using namespace std;

int main()
{
    ifstream ifile("test1.txt");

    if(!ifile)
    {
        cout << "No pude abrir el archivo!!";
        exit(EXIT_FAILURE);
    }

    string linea;
    ifile >> linea;

    cout << "Ohhh leimos la linea del archivo jeje";
    cout << linea << endl;
    
    ifile.close();

    cin.get();
    return 0;
}
