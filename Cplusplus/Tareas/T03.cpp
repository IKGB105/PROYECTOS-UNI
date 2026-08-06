/*##############################################
| T3.cpp
| Proposito: Tarea de Resistencias
| Revisiones:
| Fecha Nombre Revisiones
|-----------------------------------------------
| 24/02/2024 IKGB
##############################################*/
#include<iostream>
#include<string>
using namespace std;

struct Farmacia
{
    int Clave = 0, Existencia = 0;
    string Nombre_Producto = "";
    float Precio_unitario = 0.0;
};

void venderProd(Farmacia *);
void reabastProd(Farmacia *);
int capturaylecturaProd(Farmacia *, int);
void imprProd(int, Farmacia *);

int main()
{
    Farmacia *INV;
    INV = new Farmacia[100];
    int cont = 0;

    while (true)
    {
        cout << endl << "--------------------------------------------------------------------------------" << endl;
        cout << endl << "                    | Base de datos de productos farmaceuticos | " << endl; 
        cout << endl << "| 0) Salir | 1) Vender Prod | 2) Agregar Prod | 3) Nuevos Prod | 4) Inventario | " << endl; 
        cout << endl << "¿Que desea hacer? (Introdusca el numero de la accion): " ;
        unsigned short val;
        cin >> val;

        switch (val)
        {
        case 1:
            venderProd(INV);
            break;
        
        case 2:
            reabastProd(INV);
            break;

        case 3:
            cont = capturaylecturaProd(INV, cont);
            break;
        
        case 4:
            imprProd(cont, INV);
            break;

        case 0:
            break;
        }

        if (val == 0){
            cout << endl << "--------------------------------------------------------------------------------" << endl;            break;
        }

        val = 5;
        cout << endl << "--------------------------------------------------------------------------------" << endl;        cin.ignore();
    }

    delete []INV;
    cin.get();
    return 0;
}

void venderProd(Farmacia *INV){
    cout << endl << "¿Que producto desea vender? Porfavor ingrese su clave: ";
    unsigned short clavevar;
    int aux, aux2;
    cin >> clavevar;
    cout << endl << "Este es el producto que desea vender: " << endl;
    cout << endl << "|  " << INV[clavevar].Clave << "  |  " << INV[clavevar].Nombre_Producto << "  |  " << INV[clavevar].Existencia << "  |  " << INV[clavevar].Precio_unitario << "  |  " << endl ;
    
    cout << endl << "¿Cuantos desea vender?: ";
    unsigned short cantvender;
    cin >> cantvender;
    
    aux = cantvender * INV[clavevar].Precio_unitario;
    INV[clavevar].Existencia -= cantvender; 
    aux2 = INV[clavevar].Existencia;

    if (aux2 < 0){
        cout << endl << "Ha intentado vender mas productos de los que tenemos, intente otra vez: " << endl;
        INV[clavevar].Existencia += cantvender; 
        cout << endl << "¿Cuantos desea vender?: ";
        unsigned short cantvender;
        cin >> cantvender;
    
        aux = cantvender * INV[clavevar].Precio_unitario;
        INV[clavevar].Existencia -= cantvender; 
    }
    cout << endl << "Su precio total es de: $" << aux << endl;

    cout << endl << "Total de productos en existencia: " << endl;
    cout << endl << "|  " << INV[clavevar].Existencia << endl ;
    cout << endl << "--------------------------------------------------------------------------------" << endl;}

void reabastProd(Farmacia *INV){
    cout << endl << "--------------------------------------------------------------------------------" << endl;    cout << endl << "¿Que producto quiere reabastecer? Porfavor Ingrese su clave: ";
    unsigned short clavevar;
    cin >> clavevar;

    cout << endl << "Este es el producto que desea reabastecer: " << endl;
    cout << endl << "|  " << INV[clavevar].Clave << "  |  " << INV[clavevar].Nombre_Producto << "  |  " << INV[clavevar].Existencia << "  |  " << INV[clavevar].Precio_unitario << "  |  " << endl ;
            
    cout << endl << "¿Cuantos elementos le desea agregar?: ";
    unsigned short resval;
    cin >> resval;
    INV[clavevar].Existencia += resval; 
    cout << endl << "Su producto ha sido reabastecido" << endl;
    cout << endl << "|  " << INV[clavevar].Clave << "  |  " << INV[clavevar].Nombre_Producto << "  |  " << INV[clavevar].Existencia << "  |  " << INV[clavevar].Precio_unitario << "  |  " << endl ;
    }

int capturaylecturaProd(Farmacia *INV, int cont )
{
    cout << endl << "Cuantos productos desea capturar: " ;
    unsigned short num;
    cin >> num;
    cout << endl << "Las claves empiezan del 0 y incrementan de 1 en 1" << endl;
    cout << "La clave actual mas grande es: " << cont << endl;
    for (int i = cont; i < num; i++)
    {
        cout << endl << "--------------------------------------------------------------------------------" << endl;        cout << endl << "Dame la clave del producto #" << (cont) << ": ";
        cin >> INV[i].Clave;
        cin.ignore(); 

        if (cont > INV[i].Clave)
        {
            cout << "Error usted a seleccionado una clave ya usada, seleccione otra; ";
            cout << endl << "Dame la clave del producto #" << (cont) << ": ";
            cin >> INV[i].Clave;
            cin.ignore(); 
        }
        
        cout << endl << "Dame el nombre del producto #" << (cont) << ": ";
        getline(cin, INV[i].Nombre_Producto); 
        fflush(stdin);

        cout << endl << "Dame la cantidad en existencia del producto #" << (cont) << ": ";
        cin >> INV[i].Existencia;
        cin.ignore(); 

        cout << endl << "Dame el precio de el producto #" << (cont) << ": ";
        cin >> INV[i].Precio_unitario;
        cin.ignore(); 
        cont += 1;
    }
    return cont;
}

void imprProd(int cont, Farmacia *INV){
    cout << endl << "--------------------------------------------------------------------------------" << endl;    cout << endl << "Vamos a imprimir los productos" << endl;
    cout << endl << "|    Clave     | " << "|     Nombre     | " << "|     Existencia     | " << "|     Precio     | " << endl;
    for(int i = 0; i < cont; i++){
        cout << endl << "|    " << INV[i].Clave << "     |     " << INV[i].Nombre_Producto << "    |     " << INV[i].Existencia << "      |     " << INV[i].Precio_unitario << "     |" << endl ;
            }
}

void fflush(void)
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}