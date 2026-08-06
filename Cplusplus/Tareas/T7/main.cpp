/*##############################################
| main.cpp
| Proposito
| Fecha Nombre Revisiones
|-----------------------------------------------
| 17/06/2024 IKGB
#############################################*/
#include<iostream>
#include"TEntero.cpp"
using namespace std;

int main()
{
    TEntero a(10), b(9);
    TEntero c = 2;
    TEntero d;

    c = c + a + b;
    cout << c.getNum() << endl; // 21
    
    d = c - a - c;
    cout << d.getNum() << endl; // -10
    
    d = a + c*b - b*c + b/c;
    cout << d.getNum() << endl; //10
    
    cin.get();
    return 0;
}