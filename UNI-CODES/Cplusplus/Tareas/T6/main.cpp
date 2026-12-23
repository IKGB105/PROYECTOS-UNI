/*##############################################
| main.cpp
| Proposito
| Fecha Nombre Revisiones
|-----------------------------------------------
| 06/05/2024 IKGB
#############################################*/
#include<iostream>
#include"frecuencia.cpp"
using namespace std;

int main() {
    int anio, mes, dia;
    string nombre = "Emiliano", apellido = "Barrera";
    cout << "---------------- Calculadora de la frecuencia cardiaca esperada ----------------" << endl;
    cout << "Introduce tu fecha de nacimiento" << endl;
    cout << endl << "Año de nacimiento: ";
    cin >> anio;
    cout << endl << "Mes de nacimiento: ";
    cin >> mes;
    cout << endl << "Dia de nacimiento: ";
    cin >> dia;

    FrecuenciasCardiacas pers1(nombre, apellido, dia, mes ,anio);    
    int EDAD = pers1.obtenerEdad();

    cout << endl << "------------------------------ Datos del paciente ------------------------------" << endl;
    cout << "Nombre: " << pers1.getNombre() << endl;
    cout << endl << "Apellido: " << pers1.getApellido() << endl;
    cout << endl << "Edad: " << EDAD << endl;
    pers1.obtenerFrecuenciaCardiacaMaxima();
    pers1.obtenerFrecuenciaCardiacaEsperada();

    cin.get();
    return 0;
}