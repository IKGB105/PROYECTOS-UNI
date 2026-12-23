#include<iostream>
#include"clases.hh"
using namespace std;

Jugador::Jugador(string nombre, int costo, int edad){
    this->nombre = nombre;
    this->costo = costo;
    this->edad = edad;
}

string Jugador::getNombre(){
    return this->nombre;
}
    
int Jugador::getCosto(){
    return this->costo;
}

int Jugador::getEdad(){
    return this->edad;
}

void Jugador::setNombre(string){
    this-> nombre = nombre;
}

void Jugador::setCosto(int){
    this-> costo = costo;
}

void Jugador::setEdad(int){
    this-> edad = edad;
}

void Jugador::llenar(){
    cout << endl << "Introdusca el nombre del jugador: " << endl;
    getline(cin,this->nombre);
    cout << endl << "Introdusca el costo del jugador: " << endl;
    cin >>this->costo;
    cout << endl << "Introdusca la edad del jugador: " << endl;
    cin >>this->edad;
}

Equipo::Equipo(string nombreEquipo, string sede, int numJugadores, Jugador *claseJugador){
    this->nombreEquipo = nombreEquipo;
    this->sede= sede;
    this->numJugadores = numJugadores;
    this-> claseJugador = claseJugador;
}

string Equipo::getNombreEquipo(){
    return this->nombreEquipo;
}

string Equipo::getSede(){
    return this->sede;
}

int Equipo::getnumJugadores(){
    return this->numJugadores;
}

void Equipo::setNombreEquipo(string){
    this-> nombreEquipo = nombreEquipo;
}

void Equipo::setSede(string){
    this-> sede = sede;
}

void Equipo::setnumJugadores(int){
    this-> numJugadores = numJugadores;
}

/*void imprimir(Equipo &equipo) {
    cout << "Equipo: " << equipo.getNombreEquipo() << endl;
    cout << "Sede: " << equipo.getSede() << endl;
    for (int i = 0; i < equipo.getnumJugadores(); i++) {
        cout << "Jugador: " << jugador.getNombre() << endl;
        cout << "Costo: " << jugador.getCosto() << endl;
        cout << "Edad: " << jugador.getEdad() << endl;
    }
}
*/

void imprimir(Equipo &equipo) {
    cout << "Equipo: " << equipo.getNombreEquipo() << endl;
    cout << "Sede: " << equipo.getSede() << endl;
    for (int i = 0; i < equipo.getnumJugadores(); i++) {
        Jugador& jugador = equipo.claseJugador[i];
        cout << "Jugador: " << jugador.getNombre() << endl;
        cout << "Costo: " << jugador.getCosto() << endl;
        cout << "Edad: " << jugador.getEdad() << endl;
    }
}

