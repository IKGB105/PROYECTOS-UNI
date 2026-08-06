/*##############################################
| #25.cpp
| Proposito: Manejo de Archivos
| Fecha Nombre Revisiones
|-----------------------------------------------
| 06/05/2024 IKGB
##############################################*/
#include<iostream>
#include<fstream>
using namespace std;

int main() {
    ofstream outfile("example.txt"); // Create and open a new file
    if (outfile.is_open()) {
        outfile << "Hello, World!\n"; // Write something to the file
        outfile.close(); // Close the file
    } else {
        cerr << "No se pudo abrir el archivo" << endl;
    }
    return 0;
}
