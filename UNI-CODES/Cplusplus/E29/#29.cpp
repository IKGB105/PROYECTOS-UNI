/*##############################################
| #29.cpp
| Proposito:Manejo de archivos uso de seekg y tellg
| Fecha Nombre Revisiones
|-----------------------------------------------
| 13/05/2024 IKGB
##############################################*/
#include<iostream>
#include<string>
#include<fstream>
using namespace std;

int main() {
    ofstream ofile("test.txt"); 
    if (!ofile) {
        cerr << "No existe el archivo" << endl;
        exit(1);
    }
    ofile << "6553Holis!!" << endl;
    ofile.seekp(2, ios::end);
    int longi = ofile.tellp();
    cout << "Este archivo tiene: " << longi << " bytes!!" << endl;
    ofile.close();

    cin.get();
    return 0;
}