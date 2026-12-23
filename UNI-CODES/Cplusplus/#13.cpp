/*##############################################
| #13.cpp
| Proposito: 
| Fecha Nombre
| 7/03/2024 IKGB
##############################################*/

#include <iostream>
using namespace std;

class Caja 
{
    private:
        double largo, ancho, alto;
    public:
        //--Constructors
        Caja(double largo=0.0 ,double ancho=0.0,double alto=0.0);
        
        //Destructor
        ~Caja();
        double volumencaja();
};

Caja::Caja(double largo, double ancho, double alto){
    cout<<"Holis soy el constructor\n";
    this->largo = largo;
    this->ancho = ancho;
    this->alto = alto;
}
Caja::~Caja(){
     cout<<"Qiuboles mano q show bimbollo\n";
}
double Caja::volumencaja(){
    return largo*ancho*alto;
}
int main() {
    Caja obj;
    {
        Caja obj1(15.56,23.76,1.15);
        cout<< obj1.volumencaja()<<endl;    
    }
    cout<< obj.volumencaja();

    cin.get();
    return 0;
}