/*##############################################
| #28.cpp
| Proposito: Manejo de Archivos
| Fecha Nombre Revisiones
|-----------------------------------------------
| 09/05/2024 IKGB
##############################################*/
#include<iostream>
#include<string>
#include<fstream>
using namespace std;

int main() {
    long pos;
    ofstream ofile("test.txt");
    if (ofile.is_open()) {
        ofile << "65535" << endl;
        cin.get();

        pos = ofile.tellp();
        cout << "Ahora estamos en " << pos <<endl;
        ofile.seekp(pos - 2);
        ofile << "Holis!!" << endl;
        cin.get();

        cout << "Terminamos....";
        ofile.close();
    } else {
        cerr << "No se pudo abrir el archivo" << endl;
    }
    
    cin.get();
    return 0;
}