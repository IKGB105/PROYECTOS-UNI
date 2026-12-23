#include<iostream>
#include"camigas.cpp"
using namespace std;

int main(){

    Perro perrito1("Odie", 5), perrito2("Reyna", 700);
    Gato gatito1("Garfield", 7), gatito2("Miuaricio",  22);
    
    gatito1.setAmigoPerro(&perrito1);
    gatito1.amigos();
    gatito2.amigos();

    gatito2.setAmigoPerro(&perrito2);
    gatito2.amigos();
    cin.get();
    return 0;
}