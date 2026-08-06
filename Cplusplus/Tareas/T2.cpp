/*##############################################
| T2.cpp
| Proposito: Tarea de Resistencias
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 24/02/2024 IKGB
##############################################*/
#include<iostream>
#include<string>
#include <cmath>
using namespace std;

struct Codigo
{
    string franja1 = "", franja2 = "", franja3 = "", franja4 = "";
};

struct Resistor
{
    float valor = 0.0, watts = 0.0;
    Codigo colores;
};

void lecturaRes(int, Resistor *);
void imprCol(Resistor *, int);
int valCol(string, int);

int main()
{
    cout << "                    | Programa para organizar resistencias | " << endl; 
    cout << endl << "Nota: Los nombres de los colores para las tolerancias son plata, dorado y rojo" << endl;
    cout << endl << "Cuantas resistencias deseas capturar: " ;
    unsigned short num;
    cin >> num;
    Resistor *rest;
    rest = new Resistor[num];
    lecturaRes(num, rest);
    imprCol(rest, num);
    delete []rest;
    cin.get();
    return 0;
}

void lecturaRes(int num, Resistor *resVal )
{
    for (int i = 0; i < num; i++)
    {
        cout << endl << "Dame el precio de la resistencia del resistor #" << (i + 1) << ": ";
        cin >> resVal[i].valor;
        cin.ignore(); 

        cout << endl << "Dame los watts que soporta el resistor #" << (i + 1) << ": ";
        cin >> resVal[i].watts;
        cin.ignore(); 
        
        cout << endl << "Dame el color de la franja 1 del resistor #" << (i + 1) << ": "; // Nota, los nombres deben de ser exactamente los colores sin mayusculas para que funcione :)
        getline(cin, resVal[i].colores.franja1);
        fflush(stdin);

        cout << endl << "Dame el color de la franja 2 del resistor #" << (i + 1) << ": ";
        getline(cin, resVal[i].colores.franja2);
        fflush(stdin);

        cout << endl << "Dame el color de la franja 3 del resistor #" << (i + 1) << ": ";
        getline(cin, resVal[i].colores.franja3);
        fflush(stdin);

        cout << endl << "Dame el color de la franja 4 del resistor #" << (i + 1) << ": ";
        getline(cin, resVal[i].colores.franja4);
        fflush(stdin);
    }
}

void imprCol(Resistor *resVal, int num){
    int resEleg, valorRes;
    cout << endl << "¿Cual de las " <<  num  << " resistencias deseas imprimir? ";
    cin >> resEleg;
    resEleg = resEleg - 1;

    int valorRes1 = valCol(resVal[resEleg].colores.franja1, 1);
    int valorRes2 = valCol(resVal[resEleg].colores.franja2, 2);
    int valorRes3 = valCol(resVal[resEleg].colores.franja3, 3);
    double valorRes4 = valCol(resVal[resEleg].colores.franja4, 4);
    valorRes = ((valorRes1 + valorRes2) * valorRes3);

    if (resEleg >= 0){
        cout << endl << "-----------------------------------------------------------------------";
        cout << endl << "                    Colores y tolerancia de la resistencia";
        cout << endl << "_____________  ";
        cout << endl << "|  Color 1  |  " << resVal[resEleg].colores.franja1 ;
        cout << endl << "|  Color 2  |  " << resVal[resEleg].colores.franja2;
        cout << endl << "|  Color 3  |  " << resVal[resEleg].colores.franja3;
        cout << endl << "|  Tol   %  |  " << "  " << valorRes4 << "%";
        cout << endl << "¯¯¯¯¯¯¯¯¯¯¯¯¯  ";
        cout << endl << "                    Ohms y tolerancia de la resistencia" << endl;
        cout << endl << valorRes <<" Ohms con " << valorRes4 << "% " << "de tolerancia"<< endl; 
        cout << endl << "                    Precio y potencia de la resistencia" << endl;
        cout << endl << "El precio de la resistencia es: $" << resVal[resEleg].valor << " MXN";
        cout << endl << "La potencia de la resistencia es: " << resVal[resEleg].watts << " watts"<< endl;
        }
    else 
        cout << endl << "Usted selecciona una resistencia que no existe" << endl;
}

int valCol(string texto, int num){
    int sumaAscii = 0, valorRet;
    int vecMayu[12] = {538, 367, 410, 699, 817, 502, 412, 724, 405, 591, 601, 498};
    int vecMin[12] = {507, 399, 442, 731, 849, 534, 444, 756, 437, 623, 633, 530};

    for (char caracter : texto) {
        sumaAscii += static_cast<int>(caracter);
    }

    for (int i = 0; i < 12; i++) {
        if (vecMayu[i] == sumaAscii || vecMin[i] == sumaAscii) {
            valorRet = i;
            break;
        }
    }

    if (num == 1) {
        return valorRet * 10;

    } else if (num == 2) {
        return valorRet;

    } else if (num == 3) {
        return pow(10, valorRet);

    } else if (num == 4) {
        if (valorRet == 2) {
            return 2;

        } else if (valorRet == 10) {
            return 5;

        } else if (valorRet == 11) {
            return 10;
            
        } else {
            cout << endl << "Usted seleccionó un color inválido" << endl;
        }
    }
}

void fflush(void)
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}