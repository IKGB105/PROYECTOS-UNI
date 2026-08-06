#include "banco.hh"
#include "cliente.hh"

Banco::Banco(){
    base_de_Datos.open("Banco.dat", ios::binary | ios::in | ios::out);
    if (!base_de_Datos)
    {
        cerr << "No existe el archivo!" << endl;
        cout << "Deseas crear la estructura?" << endl;
        cout << "(1) Si\t(0) No: ";
        int ans;
        cin >> ans;
        if (ans == 0)
            exit(EXIT_FAILURE);
        else if (ans == 1)
        {
            creaEstructura();
            base_de_Datos.open("Banco.dat", ios::binary | ios::in | ios::out);
        }
        else
        {
            cout << "Operacion invalida";
            exit(EXIT_FAILURE);
        }
    }
}

Banco::~Banco(){
    base_de_Datos.close();
}

void Banco::creaEstructura(){
    base_de_Datos.open("Banco.dat", ios::binary | ios::out);
    Cliente obj(0, "", 0.0);
    for (int i = 0; i < 10; i++)
        base_de_Datos.write(reinterpret_cast<const char*>(&obj), sizeof(Cliente)); 
    cout << "Se creo correctamente el archivo" << endl;
    base_de_Datos.close();
}

int Banco::menu(){
    int opc;
    cout << endl << "Menu del banco!!";
    cout << endl << "1.\tRegistrar Cliente";
    cout << endl << "2.\tLeer un Cliente";
    cout << endl << "3.\tMostrar Clientes";
    cout << endl << "4.\tBorrar Cliente";
    cout << endl << "5.\tResetear el archivo";
    cout << endl << "6.\tSalir";
    cout << endl << "Elige una opcion: ";
    cin >> opc;
    return opc;
}

void Banco::registrarCliente(){
    Cliente registro(0, "", 0.0);
    cout << endl << "Registro de datos....";
    int cuenta = capturarCuenta();
    base_de_Datos.seekg((cuenta - 1) * sizeof(Cliente), ios::beg);
    base_de_Datos.read(reinterpret_cast<char*>(&registro), sizeof(Cliente));
    if (registro.getNumCuenta() != 0)
    {
        cout << "La cuenta ya está ocupada." << endl;
        return;
    }

    char nombre[40];
    float monto;
    cout << "Ingresa el nombre del Cliente: ";
    cin.ignore();
    cin.getline(nombre, sizeof(nombre));
    cout << "Ingresa el monto del Cliente: ";
    cin >> monto;

    registro.setCliente(cuenta, nombre, monto);
    base_de_Datos.seekp((cuenta - 1) * sizeof(Cliente), ios::beg);
    base_de_Datos.write(reinterpret_cast<const char*>(&registro), sizeof(Cliente));
    cout << "El archivo fue guardado exitosamente!!" << endl;
}

int Banco::capturarCuenta(){
    int cuenta;
    do {
        cout << "Ingresa un numero de cuenta: ";
        cin >> cuenta;
        if (cuenta < 1 || cuenta > 10)
            cerr << "Error, las cuentas validas estan entre 1 y 10!!" << endl;
    } while (cuenta < 1 || cuenta > 10);
    cin.ignore();
    return cuenta;
}

void Banco::leerCliente(){
    Cliente registro(0, "", 0.0);
    cout << "Consulta de cuenta: ";
    int cuenta = capturarCuenta();
    base_de_Datos.seekg((cuenta - 1) * sizeof(Cliente), ios::beg);
    base_de_Datos.read(reinterpret_cast<char*>(&registro), sizeof(Cliente));
    if (strlen(registro.getNomCliente()) == 0)
    {
        cout << "Registro en blanco!!" << endl;
    }
    else
    {
        cout << "Datos del Cliente..." << endl;
        registro.imprimir();
    }
}

void Banco::mostrarCliente(){
    Cliente registro(0, "", 0.0);
    cout << "Leyendo SECUENCIALMENTE el archivo binario!!" << endl;
    base_de_Datos.clear();
    base_de_Datos.seekg(0);
    while (base_de_Datos.read(reinterpret_cast<char*>(&registro), sizeof(Cliente)))
    {
        if (registro.getNumCuenta() != 0)
        {
            registro.imprimir();
        }
    }
    base_de_Datos.clear();
    base_de_Datos.seekg(0);
}

void Banco::borrarCliente(){
    Cliente blanco(0, "", 0.0);
    cout << "Borrar cuenta: ";
    int cuenta = capturarCuenta();
    base_de_Datos.seekp((cuenta - 1) * sizeof(Cliente), ios::beg);
    base_de_Datos.write(reinterpret_cast<const char*>(&blanco), sizeof(Cliente));
    cout << "Cuenta borrada exitosamente!" << endl;
}
