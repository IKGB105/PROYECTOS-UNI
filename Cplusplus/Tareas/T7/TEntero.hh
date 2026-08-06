#ifndef TENTERO_HPP
#define TENTERO_HPP
#include <iostream>
using namespace std;

class TEntero
{
    private:
        int num;
        
    public:
        TEntero(int num = 0);
        int getNum();
        // Nota: La unica manera para que funcione es que se declare TEntero& como constante ya que de cualquier otra manera el codigo marca error
        TEntero& operator=(const TEntero&); 
        TEntero operator+(const TEntero&); 
        TEntero operator-(const TEntero&); 
        TEntero operator*(const TEntero&); 
        TEntero operator/(const TEntero&); 
};
#endif