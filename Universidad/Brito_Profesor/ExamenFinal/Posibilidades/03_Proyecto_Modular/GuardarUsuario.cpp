#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Prototipo de la funcion
void guardarUsuario(string Usuario, string Clave, string Perfil);

int main() {

    string Usuario;
    string Clave;
    string Perfil;
    int opcion;

    cout << "\nIntroduzca su Usuario: ";
    getline(cin, Usuario);

    cout << "Introduzca su Clave: ";
    getline(cin, Clave);

    cout << "\nSeleccione el perfil del usuario:" << endl;
    cout << "1. Dueno" << endl;
    cout << "2. Vendedor" << endl;
    cout << "Opcion: ";
    cin >> opcion;

    while (opcion < 1 || opcion > 2) {
        cout << "Opcion invalida. Introduzca 1 o 2: ";
        cin >> opcion;
    }

    if (opcion == 1) {
        Perfil = "Dueno";
    } else {
        Perfil = "Vendedor";
    }

    guardarUsuario(Usuario, Clave, Perfil);

    return 0;
}

// Funcion para guardar usuarios con su perfil
void guardarUsuario(string Usuario, string Clave, string Perfil) {

    fstream archivo("usuarios.txt", ios::app);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo usuarios.txt" << endl;
        return;
    }

    archivo << Usuario << endl;
    archivo << Clave << endl;
    archivo << Perfil << endl << endl;

    archivo.close();

    cout << "\nUsuario y perfil guardados en usuarios.txt" << endl;
}
