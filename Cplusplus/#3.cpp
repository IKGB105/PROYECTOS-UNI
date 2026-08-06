/*##############################################
| #3.cpp
| Proposito: Realizar una conversion de bases de decimal a binario
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 12/02/2024 IKGB
##############################################*/

    #include<iostream>
    #include<string>
    #include<string.h>
    // Esta linea me sirve apra ya no colocar el std en cada funcion de iostream (ciono cout, etc..)
    using namespace std;

    struct Alumno
    {
        int matricula;
        string nombre = "", carrera = "", direccion = ""; //nombre*, carrera*, direccion* 
        float promedio;
    }; // Acabamos de generar un nuevo dato de tipo Alumno


    int main(){
        Alumno a1 = {3422, "Alumno1", "Ing. en Electronica", "Lagos de Moreno", 7.9}, a2, a3;
        //Alumno segAlec[40];
        string nom = "", car = "", dir = "";
        int mat;
        float pro;

        cout << endl << "Ingerese la matricula del alumno 2: ";
        cin >> a2.matricula;
        cout << endl << "Ingerese el nombre del alumno 2: ";
        getline(cin,a2.nombre);
        cout << endl << "Ingerese la carrera del alumno 2: ";
        getline(cin, a2.carrera);
        cout << endl << "Ingerese el promedio del alumno 2: ";
        cin >> a2.promedio;
        cout << endl << "Ingerese la direccion del alumno 2: ";
        getline(cin, a2.direccion);
        

        cout << endl << "Id:" << "\t" << "Nombre" << "\t" << "Carrera:" << "\t" << "Direccion" << endl; 
        cout << endl << a1.matricula << "\t" << a1.nombre << "\t" << a1.carrera << "\t" << a1.promedio << "\t" << a1.direccion;

        a3.matricula = mat;
        
        cout << endl << "Ingerese la matricula del alumno 3: ";
        fflush(stdin);
        cin >> mat;
        a3.matricula = mat;
        fflush(stdin);

        cout << endl << "Ingerese el nombre del alumno 3: ";
        fflush(stdin);
        getline(cin, nom);
        a3.nombre = nom;

        cout << endl << "Ingerese la carrera del alumno 3: ";
        fflush(stdin);
        getline(cin, car);
        a3.carrera = car;

        cout << endl << "Ingerese el promedio del alumno 3: ";
        fflush(stdin);
        cin >> pro;
        a3.promedio = pro;

        cout << endl << "Ingerese la direccion del alumno 3: ";
        fflush(stdin);
        getline(cin,dir);
        a3.direccion = dir;

        cin.get();
        
        return 0;
    }

void fflush(void)
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}