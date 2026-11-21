
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Prototipo de la funcion
void guardarUsuario(string Usuario, string Clave);

int main() {

    string Usuario;
    string Clave;

    cout << "\nIntroduzca su Usuario: ";
    getline(cin, Usuario);

    cout << "Introduzca su Clave: ";
    getline(cin, Clave);

    guardarUsuario(Usuario, Clave);

    return 0;
}

// Funcion para guardar usuarios
void guardarUsuario(string Usuario, string Clave) {

    fstream archivo("USUARIO.txt", ios::app);

    archivo << Usuario << endl;
    archivo << Clave << endl << endl;

    archivo.close();
}
