#include <iostream>
#include <fstream>
#include<string>
using namespace std;

class Polinomio
{
    private:
        int grado;
        int poli[40] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,};
        
    public:
        Polinomio(int grado = 0);
        ~Polinomio(){};
        int getGrado();
        void setGrado(int);

        Polinomio getPoli();
        void llenadoPoli(); // Este es el set poli pero pues con otro nombre
        void guardarArchie();
        void leerfromArchie();

        Polinomio& operator=(const Polinomio&); 
        Polinomio operator+(const Polinomio&); 
        Polinomio operator+=(const Polinomio&); 
        Polinomio operator-(const Polinomio&); 
        Polinomio operator-=(const Polinomio&); 
        Polinomio operator*(const Polinomio&); 
        Polinomio operator*=(const Polinomio&); 
        friend std::ostream& operator<<(std::ostream& out, const Polinomio& obj);
        friend std::istream& operator>>(std::istream& in, Polinomio& obj);
};

int main() {
    Polinomio a(5), b(4), c, d ,e, f, g;

    a.llenadoPoli();
    b.llenadoPoli();
    cout << a;
    cout << b;
    c = a + b;
    cout << "c = a + b = " << c <<endl;

    d = a - c;
    cout << "d = a - c = " << d << endl;

    d = a * b * c;
    cout << "d = a * b * c = " << d <<endl;

    e = a;
    cout << "e = a = " << e;
    
    f += b;
    cout << "f += b = "<< f;
    
    g -= c;
    cout << "g -= c = "<< g;

    g *= g;
    cout << "g *= g= "<< g;

    cin >> d;
    cout << d;

    a.guardarArchie();
    b.guardarArchie();
    d.guardarArchie();
    d.leerfromArchie();
    cin.get();
    return 0;
}

Polinomio::Polinomio(int grado){
    this->grado = grado;
    this->poli[40] = poli[40];
}

int Polinomio::getGrado(){
    return this->grado;
}

void Polinomio::setGrado(int grado){
    this->grado = grado;
}

Polinomio Polinomio::getPoli(){
    int tam = this->grado;
    Polinomio temp(tam);

    for(int i = 0; i < tam; i++){
        temp.poli[i] = this->poli[i];
    }
    temp.grado = tam;
    return temp;
}

void Polinomio::llenadoPoli(){
    cout << "De que orden es el polinomio que desea?: ";
    cin >> this->grado;
    int aux = this->grado;
    cout << "Inserte los valores del grado mas alto al mas chico con todo y signo: ";
    for( int i = 0; i <= aux; i++){
        cout << endl << "x^" << aux - i << ": ";
        fflush(stdin);
        cin >> this->poli[i];
    }
}


Polinomio& Polinomio::operator=(const Polinomio& valor2){
    int tam = valor2.grado;

    for(int i = 0; i < tam; i++){
        this->poli[i] = valor2.poli[i];
    }
    this->grado = tam;
    return *this;
}

Polinomio Polinomio::operator+(const Polinomio& valor2){
    int tam;
    int dif;
    int sel = 0;
    if(this->grado > valor2.grado){
        tam = this->grado;
        dif = this->grado - valor2.grado;
        sel = 1;
    } else if(this->grado < valor2.grado){
        tam = valor2.grado;
        dif = valor2.grado - this->grado;
        sel = 2;
    }else{
        tam = this->grado;
        dif = 0;
    }

    Polinomio temp(tam);

    for(int i = 0; i < dif; i++){
        if(sel ==1){
            temp.poli[i] = this->poli[i];
        }
        else if(sel ==2){
            temp.poli[i] = valor2.poli[i];
        }
    }

    for(int i = dif; i <= tam; i++){
        temp.poli[i] = this->poli[i] + valor2.poli[i];
    }
    temp.grado = tam;
    return temp;
}

Polinomio Polinomio::operator-(const Polinomio& valor2){
    int tam;
    int dif;
    int sel = 0;
    if(this->grado > valor2.grado){
        tam = this->grado;
        dif = this->grado - valor2.grado;
        sel = 1;
    } else if(this->grado < valor2.grado){
        tam = valor2.grado;
        dif = valor2.grado - this->grado;
        sel = 2;
    }else{
        tam = this->grado;
        dif = 0;
    }

    Polinomio temp(tam);

    for(int i = 0; i < dif; i++){
        if(sel ==1){
            temp.poli[i] = this->poli[i];
        }
        else if(sel ==2){
            temp.poli[i] = valor2.poli[i];
        }
    }

    for(int i = dif; i <= tam; i++){
        temp.poli[i] = this->poli[i] - valor2.poli[i];
    }
    temp.grado = tam;
    return temp;
}

Polinomio Polinomio::operator*(const Polinomio& valor2){
    int tam;
    int dif;
    int sel = 0;
    if(this->grado > valor2.grado){
        tam = this->grado;
        dif = this->grado - valor2.grado;
        sel = 1;
    } else if(this->grado < valor2.grado){
        tam = valor2.grado;
        dif = valor2.grado - this->grado;
        sel = 2;
    }else{
        tam = this->grado;
        dif = 0;
    }

    Polinomio temp(tam);

    for(int i = 0; i < dif; i++){
        if(sel ==1){
            temp.poli[i] = this->poli[i] * 0;
        }
        else if(sel ==2){
            temp.poli[i] = valor2.poli[i] * 0;
        }
    }

    for(int i = dif; i <= tam; i++){
        temp.poli[i] = this->poli[i] * valor2.poli[i];
    }
    temp.grado = tam;
    return temp;
}

Polinomio Polinomio::operator+=(const Polinomio& valor2){
    int tam;
    int dif;
    int sel = 0;
    if(this->grado > valor2.grado){
        tam = this->grado;
        dif = this->grado - valor2.grado;
        sel = 1;
    } else if(this->grado < valor2.grado){
        tam = valor2.grado;
        dif = valor2.grado - this->grado;
        sel = 2;
    }else{
        tam = this->grado;
        dif = 0;
    }

    for(int i = 0; i < dif; i++){
        if(sel ==1){
            this->poli[i] = this->poli[i];
        }
        else if(sel ==2){
            this->poli[i] = valor2.poli[i];
        }
    }

    for(int i = dif; i <= tam; i++){
        this->poli[i] = this->poli[i] + valor2.poli[i];
    }
    
    this->grado = tam;
    return *this;
}

Polinomio Polinomio::operator-=(const Polinomio& valor2){
    int tam;
    int dif;
    int sel = 0;
    if(this->grado > valor2.grado){
        tam = this->grado;
        dif = this->grado - valor2.grado;
        sel = 1;
    } else if(this->grado < valor2.grado){
        tam = valor2.grado;
        dif = valor2.grado - this->grado;
        sel = 2;
    }else{
        tam = this->grado;
        dif = 0;
    }

    for(int i = 0; i < dif; i++){
        if(sel ==1){
            this->poli[i] = this->poli[i];
        }
        else if(sel ==2){
            this->poli[i] = valor2.poli[i];
        }
    }

    for(int i = dif; i <= tam; i++){
        this->poli[i] = this->poli[i] - valor2.poli[i];
    }

    this->grado = tam;
    return *this;
}

Polinomio Polinomio::operator*=(const Polinomio& valor2){
    int tam;
    int dif;
    int sel = 0;
    if(this->grado > valor2.grado){
        tam = this->grado;
        dif = this->grado - valor2.grado;
        sel = 1;
    } else if(this->grado < valor2.grado){
        tam = valor2.grado;
        dif = valor2.grado - this->grado;
        sel = 2;
    }else{
        tam = this->grado;
        dif = 0;
    }

    for(int i = 0; i < dif; i++){
        if(sel ==1){
            this->poli[i] = this->poli[i] * 0;
        }
        else if(sel ==2){
            this->poli[i] = valor2.poli[i] * 0;
        }
    }

    for(int i = dif; i <= tam; i++){
        this->poli[i] = this->poli[i] * valor2.poli[i];
    }

    this->grado = tam;
    return *this;
}

ostream &operator<<(ostream& out, const Polinomio& valor2) {
    out << "El polinomio es: ( ";
    for(int i = 0; i <= valor2.grado; i++){
        if (valor2.poli[i] > 0){
            out << valor2.poli[i] << "x^" << valor2.grado - i << " + " ;
        }
        else if (valor2.poli[i] < 0){
            out << valor2.poli[i] << "x^" << valor2.grado - i << " - " ;
        }
    }
    
    out << ")" << endl;
    return out; 
}

istream &operator>>(istream&in, Polinomio &valor2) {
    cout << "De que orden es el polinomio que desea?: ";
    in >> valor2.grado;
    int aux = valor2.grado;
    cout << "Inserte los valores del grado mas alto al mas chico con todo y signo: ";
    for(int i = 0; i <= aux; i++){
        cout << endl << "x^" << aux - i << ": ";
        in >> valor2.poli[i];
    }
    cout << endl;
    return in;
}

void Polinomio::guardarArchie(){
    ofstream file("polinomios.dat", ios::in | ios::binary);
    if (!file) {
        cerr << "No existe el archivo" << endl;
        exit(1);
    }

    for(int i = 0; i <= this->grado; i++){
        if (this->poli[i] > 0){
            file << this->poli[i] << "x^" << this->grado - i << " + ";
        }
        else if (this->poli[i] < 0){
            file << this->poli[i] << "x^" << this->grado - i << " - ";
        }
    }
    file << endl;
    file.close();
}

void Polinomio::leerfromArchie(){
    fstream file("polinomios.dat", ios::in | ios::binary);
    if (!file) {
        cerr << "No existe el archivo" << endl;
        exit(1);
    }

    file.seekg(0, ios::end); // (0, ifle.end)
    long tam = file.tellg();
    file.seekg(0);

    char *buffer = new char[tam];
    file.read(buffer,tam);
    cout << buffer;

    delete []buffer;
    file.close();
}

void fflush(void)
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}
