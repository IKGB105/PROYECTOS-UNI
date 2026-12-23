/*##############################################
| #4.cpp
| Proposito: Funciones
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 13/02/2024 IKGB
##############################################*/

#include<iostream>
#include<string>
using namespace std;

struct Alumno{
    int matricula = 0;
    string nombre = "", carrera = "", direccion = ""; //nombre*, carrera*, direccion* 
    float promedio = 0.0;
};

void llenado(int, Alumno*);

int main(){
    cout << "Cuantos alumnos quieres capturar: ";
    int num;
    cin >> num;
    Alumno arrayAl[num];
    llenado(num, arrayAl);
    cin.get();
    return 0;
}

void llenado(int n, Alumno *arrayAl){
    for(int i = 0; i < n; i++){
        cout << endl << "Ingerese la matricula del alumno: ";
        fflush(stdin);
        cin >> arrayAl[i].matricula;
        
        cout << endl << "Ingerese el nombre del alumno: ";
        fflush(stdin);
        cin >> arrayAl[i].nombre;
        
        cout << endl << "Ingerese la carrera del alumno: ";
        fflush(stdin);
        cin >> arrayAl[i].carrera;

        cout << endl << "Ingerese el promedio del alumno: ";
        fflush(stdin);
        cin >> arrayAl[i].promedio;

        cout << endl << "Ingerese la direccion del alumno: ";
        cin >> arrayAl[i].direccion;
    }
}

void fflush(void)
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}