/*##############################################
| GarciaB.cpp
| Proposito: Examen 1er Parcial
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 13/03/2024 IKGB
##############################################*/
#include<iostream>
#include<string>
using namespace std;

struct Estructura_Material{
    string Tipo = "";
    int Cantidad = 0;
};

struct Prestamo 
{
    int Id = 0;
    string Nombre_Alumno = "";
    Estructura_Material material;
};


int capturaylecturaPres(Prestamo *, int);
void OrdenamientoPres(Prestamo *, int);
void ImprimirPres(Prestamo *, int);


int main()
{
    Prestamo *PRES;
    PRES = new Prestamo[100];
    int cont = 0;

    while (true)
    {
        cout << endl << "--------------------------------------------------------------------------------" << endl;
        cout << endl << "                    | Base de datos de prestamos del laboratorio | " << endl; 
        cout << endl << "| 0) Salir | 1) Introducir Pres | 2)  Ordenar Pres | 3) Imprimir Pres | " << endl; 
        cout << endl << "¿Que desea hacer? (Introdusca el numero de la accion): " ;
        unsigned short val;
        cin >> val;
        cin.ignore(); 

        switch (val)
        {
        case 0:
            break;

        case 1:
            cont = capturaylecturaPres(PRES, cont);
            cin.ignore(); 
            break;
        
        case 2:
            OrdenamientoPres(PRES, cont);
            cout << endl << "Este es su arreglo ordenado: " << endl;
            ImprimirPres(PRES, cont);
            break;

        case 3:
            ImprimirPres(PRES, cont);
            break;
        }
        
        if (val == 0){
            cout << endl << "--------------------------------------------------------------------------------" << endl;            
            break;
        }

        val = 5;
        cout << endl << "--------------------------------------------------------------------------------" << endl;        
        cin.ignore();
    }

    delete []PRES;
    cin.get();
    return 0;
}

int capturaylecturaPres(Prestamo *PRES, int cont )
{
    cout << endl << "Introdusca el nombre de quien pide el material: " ;
    getline(cin, PRES[cont].Nombre_Alumno); 
    fflush(stdin);

    cout << endl << "Introdusca la ID: " ;
    cin >> PRES[cont].Id;
    cin.ignore(); 

    cout << endl << "¿Que material desea?: " ;
    cout << endl << "|  Resistor  |  Capacitor |  Inductor  |" << endl ;
    cout << endl << "Ponga el nombre del material quiere pedir prestado: " ;
    getline(cin, PRES[cont].material.Tipo);
    fflush(stdin);

    cout << endl << "Introdusca la cantidad de " << PRES[cont].material.Tipo <<"/es que desea: ";
    cin >> PRES[cont].material.Cantidad;
    cin.ignore(); 

    cont += 1;
    return cont;
    }

void OrdenamientoPres(Prestamo *PRES, int cont){
    for (int i = 0; i < cont - 1; i++) {
            for (int j = 0; j < cont - i - 1; j++) {
                if (PRES[j].material.Cantidad > PRES[j+1].material.Cantidad) {
                    string auxNombre = PRES[j + 1].Nombre_Alumno;
                    int auxID = PRES[j + 1].Id;
                    string auxTipo = PRES[j+1].material.Tipo;
                    int auxCant = PRES[j+1].material.Cantidad;

                    PRES[j + 1].Nombre_Alumno = PRES[j].Nombre_Alumno ;
                    PRES[j + 1].Id = PRES[j].Id;
                    PRES[j+1].material.Tipo = PRES[j].material.Tipo;
                    PRES[j+1].material.Cantidad = PRES[j].material.Cantidad;

                    PRES[j].Nombre_Alumno = auxNombre;
                    PRES[j].Id = auxID;
                    PRES[j].material.Tipo = auxTipo;
                    PRES[j].material.Cantidad = auxCant;
                }
        }
    }
}

void ImprimirPres(Prestamo *PRES, int cont){
    cout << endl << "Alumnos Ordenados por cantidad de materiales: " << endl;
        for (int i = 0; i < cont; i++) {
            cout << endl << "|  " << PRES[i].Nombre_Alumno << "  |  " << PRES[i].Id << "  |  " << PRES[i].material.Tipo << "  |  " << PRES[i].material.Cantidad << "  |  ";
        }
}

void fflush(void)
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}
