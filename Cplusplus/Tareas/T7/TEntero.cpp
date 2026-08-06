#include<iostream>
#include"TEntero.hh"
using namespace std;

TEntero::TEntero(int num){
    this->num = num;
}

int TEntero::getNum(){
    return this-> num;
}

TEntero& TEntero::operator=(const TEntero& valor2){
    this->num = valor2.num;
    return *this;
}

TEntero TEntero::operator+(const TEntero& valor2){
    TEntero temp;
    temp.num = this->num + valor2.num;
    return temp;
}

TEntero TEntero::operator-(const TEntero& valor2){
    TEntero temp;
    temp.num = this->num - valor2.num;
    return temp;}

TEntero TEntero::operator*(const TEntero& valor2){
    TEntero temp;
    temp.num = this->num * valor2.num;
    return temp;}

TEntero TEntero::operator/(const TEntero& valor2){
    TEntero temp;
    temp.num = this->num / valor2.num;
    return temp;
}