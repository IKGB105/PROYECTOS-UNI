/*##############################################
| T8.cpp
| Fecha Nombre Revisiones
|-----------------------------------------------
| 17/06/2024 IKGB
##############################################*/
#include<cstring>
#include"banco.cpp"
#include "cliente.cpp"

int main(){
    Banco banco;
    int op;
    while (op != 6){
        op = banco.menu();
        if(op == 1){
            banco.registrarCliente();
        }else  if (op == 2){
            banco.leerCliente();
        }else  if (op == 3){
            banco.mostrarCliente();
        }else  if (op == 4){
            banco.borrarCliente();
        }else  if (op == 5){
            banco.~Banco();
        }else  if (op == 6){
            cout << "Salida del codigo!!" << endl;
            break;
        }
        }
    cin.get();
    return 0;
}

