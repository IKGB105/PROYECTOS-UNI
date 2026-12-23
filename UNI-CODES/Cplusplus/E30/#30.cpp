/*##############################################
| #30.cpp
| Proposito: Manejo de archivos binarios y su metodo de apertura
| Fecha Nombre Revisiones
|-----------------------------------------------
| 13/05/2024 IKGB
##############################################*/

#include<iostream>
#include<string>
#include<fstream>
using namespace std;

int main() {
    fstream file("componentes.txt", ios::in | ios::binary);
    ofstream ofile("componentes2.txt", ios::binary); 

    if (!(file && ofile)) {
        cerr << "No existe el archivo" << endl;
        exit(1);
    }
    file.seekg(0, ios::end); // (0, ifle.end)
    long tam = file.tellg();
    file.seekg(0);

    char *buffer = new char[tam];
    file.read(buffer,tam);
    ofile.write(buffer,tam);

    delete []buffer;
    file.close();
    ofile.close();

    cin.get();
    return 0;
}